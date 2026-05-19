#include "pid.h"
#include "interrupt.h"
#include "pwm.h"
#include "FOC_CRC.h"
#include "arrow_giver.h"
#include "usart.h"

touhu_state_t touhu_auto_state = TOUHU_IDLE; // Ͷ��״̬
touhu_state_t touhu_pk_state = TOUHU_IDLE;   // Ͷ��״̬
touhu_state_t take_arrow_state = TOUHU_IDLE; // Ͷ��״̬
touhu_state_t only_touhu_state = TOUHU_IDLE; // Ͷ��״̬

PID chassis_pid = {0};   // ����PID������
uint8_t is_touhu = 0;    // �Ƿ�Ͷ��
uint8_t touhu_count = 0; // Ͷ��������
uint8_t is_auto = 0;     // ����ģʽ���߶���ģʽ
uint8_t is_add_robot = 1;
uint8_t is_move = 0;

volatile uint32_t touhu_tick = 0;
static const uint32_t touhu_tick_step = 10;

static bool tick_wait(uint32_t *p_tick, uint32_t waittime)
{
    return (*p_tick + waittime) <= touhu_tick;
}

void take_arrow_state_machine(void)
{
    static uint32_t last_stage_tick;

    // touhu_tick += touhu_tick_step;

    switch (take_arrow_state)
    {
    case TOUHU_IDLE:
        return;
    case TOUHU_START:
        // touhu_start();
        is_touhu = 0; // ����Ϊ��Ͷ��״̬
        take_arrow_state = TOUHU_TAKE_ARROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_TAKE_ARROW:
        if (!tick_wait(&last_stage_tick, 100))
            return;

        touhu_take_arrow();

        take_arrow_state = TOUHU_TURN;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_TURN:
        if (!tick_wait(&last_stage_tick, 1000))
            return;
        touhu_arrow_giver_turn();

        take_arrow_state = TOUHU_PUSH;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_PUSH:
        if (!tick_wait(&last_stage_tick, 2000))
            return;
        touhu_arrow_giver_push();

        take_arrow_state = TOUHU_CLIP_ARROW_1;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_CLIP_ARROW_1:
        if (!tick_wait(&last_stage_tick, 3000))
            return;

        touhu_clip_arrow();

        take_arrow_state = TOUHU_ARROW_GIVER_PULL;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_ARROW_GIVER_PULL:
        if (!tick_wait(&last_stage_tick, 800))
            return;

        touhu_arrow_giver_pull();

        take_arrow_state = TOUHU_SLIP_ARROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_SLIP_ARROW:
        if (!tick_wait(&last_stage_tick, 1000))
            return;

        touhu_slip_arrow();

        take_arrow_state = TOUHU_CLIP_ARROW_2;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_CLIP_ARROW_2:
        if (!tick_wait(&last_stage_tick, 500))
            return;

        touhu_clip_arrow();

        take_arrow_state = TOUHU_READY_TO_AIM;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_READY_TO_AIM:
        if (!tick_wait(&last_stage_tick, 500))
            return;

        touhu_ready_to_aim();

        take_arrow_state = TOUHU_IDLE;
        last_stage_tick = touhu_tick;
        return;
    default:
        return;
    }
}

void only_touhu_state_machine(void)
{
    static uint32_t last_stage_tick;

    // touhu_tick += touhu_tick_step;

    switch (only_touhu_state)
    {
    case TOUHU_IDLE:
        return;
    case TOUHU_START:
        // touhu_start();
        is_add_robot = 1; // ����Ϊ������Ͷ��
        touhu_ready_to_aim();
        only_touhu_state = TOUHU_AIM;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_AIM:
        if (!tick_wait(&last_stage_tick, 300))
            return;

        touhu_aim();

        only_touhu_state = TOUHU_THROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_THROW:
        if (!tick_wait(&last_stage_tick, 2000))
            return;

        touhu_throw_arrow();

        only_touhu_state = TOUHU_BACK; // Ͷ����ɣ��ص���ʼ״̬
        last_stage_tick = touhu_tick;
    case TOUHU_BACK:
        if (!tick_wait(&last_stage_tick, 2500))
            return;

        set_motor_start_position(-1000);
        chassis_back_to_middle();
        // if (is_move == 1) // ������ƶ�״̬
        // {
        //     move_touhu(); // �ƶ�Ͷ��װ��
        // }
        is_add_robot = 1;

    	send_add_point=1;

        only_touhu_state = TOUHU_IDLE; // �ص���ʼ״̬
        last_stage_tick = touhu_tick;
        return;
    default:
        return;
    }
}

void touhu_pk_state_machine(void)
{
    static uint32_t last_stage_tick;

    // touhu_tick += touhu_tick_step;

    switch (touhu_pk_state)
    {
    case TOUHU_IDLE:
        return;
    case TOUHU_START:
        // touhu_start();
        is_add_robot = 1; // ����Ϊ������Ͷ��
        is_touhu = 0;     // ����Ϊ��Ͷ��״̬
        touhu_pk_state = TOUHU_TAKE_ARROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_TAKE_ARROW:
        if (!tick_wait(&last_stage_tick, 100))
            return;

        touhu_take_arrow();

        touhu_pk_state = TOUHU_TURN;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_TURN:
        if (!tick_wait(&last_stage_tick, 1000))
            return;
        touhu_arrow_giver_turn();

        touhu_pk_state = TOUHU_PUSH;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_PUSH:
        if (!tick_wait(&last_stage_tick, 2000))
            return;
        touhu_arrow_giver_push();

        touhu_pk_state = TOUHU_CLIP_ARROW_1;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_CLIP_ARROW_1:
        if (!tick_wait(&last_stage_tick, 3000))
            return;

        touhu_clip_arrow();

        touhu_pk_state = TOUHU_ARROW_GIVER_PULL;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_ARROW_GIVER_PULL:
        if (!tick_wait(&last_stage_tick, 800))
            return;

        touhu_arrow_giver_pull();

        touhu_pk_state = TOUHU_SLIP_ARROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_SLIP_ARROW:
        if (!tick_wait(&last_stage_tick, 1000))
            return;

        touhu_slip_arrow();

        touhu_pk_state = TOUHU_CLIP_ARROW_2;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_CLIP_ARROW_2:
        if (!tick_wait(&last_stage_tick, 500))
            return;

        touhu_clip_arrow();

        touhu_pk_state = TOUHU_READY_TO_AIM;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_READY_TO_AIM:
        if (!tick_wait(&last_stage_tick, 500))
            return;

        touhu_ready_to_aim();

        touhu_pk_state = TOUHU_AIM;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_AIM:
        if (!tick_wait(&last_stage_tick, 800))
            return;

        touhu_aim();

        touhu_pk_state = TOUHU_THROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_THROW:
        if (!tick_wait(&last_stage_tick, 2000))
            return;

        touhu_throw_arrow();

        touhu_pk_state = TOUHU_BACK; // Ͷ����ɣ��ص���ʼ״̬
        last_stage_tick = touhu_tick;
    case TOUHU_BACK:
        if (!tick_wait(&last_stage_tick, 2500))
            return;

        set_motor_start_position(-1000);
        chassis_back_to_middle();
        if (is_move == 1) // ������ƶ�״̬
        {
            move_touhu(); // �ƶ�Ͷ��װ��
        }
        is_add_robot = 1;
    	send_add_point=1;

        touhu_pk_state = TOUHU_IDLE; // �ص���ʼ״̬
        last_stage_tick = touhu_tick;
        return;
    default:
        return;
    }
}

void touhu_auto_state_machine(void)
{
    static uint32_t last_stage_tick;

    touhu_tick += touhu_tick_step;

    switch (touhu_auto_state)
    {
    case TOUHU_IDLE:
        touhu_count = 0;
        return;
    case TOUHU_START:
        touhu_count++;
        if (touhu_count >= 5) // ���Ͷ����������4�Σ�����״̬
        {
            touhu_auto_state = TOUHU_IDLE;
            return;
        }
        touhu_start();
        touhu_auto_state = TOUHU_TAKE_ARROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_TAKE_ARROW:
        if (!tick_wait(&last_stage_tick, 100))
            return;

        touhu_take_arrow();

        touhu_auto_state = TOUHU_TURN;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_TURN:
        if (!tick_wait(&last_stage_tick, 1000))
            return;
        touhu_arrow_giver_turn();

        touhu_auto_state = TOUHU_PUSH;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_PUSH:
        if (!tick_wait(&last_stage_tick, 2000))
            return;
        touhu_arrow_giver_push();

        touhu_auto_state = TOUHU_CLIP_ARROW_1;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_CLIP_ARROW_1:
        if (!tick_wait(&last_stage_tick, 3000))
            return;

        touhu_clip_arrow();

        touhu_auto_state = TOUHU_ARROW_GIVER_PULL;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_ARROW_GIVER_PULL:
        if (!tick_wait(&last_stage_tick, 800))
            return;

        touhu_arrow_giver_pull();

        touhu_auto_state = TOUHU_SLIP_ARROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_SLIP_ARROW:
        if (!tick_wait(&last_stage_tick, 1000))
            return;

        touhu_slip_arrow();

        touhu_auto_state = TOUHU_CLIP_ARROW_2;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_CLIP_ARROW_2:
        if (!tick_wait(&last_stage_tick, 500))
            return;

        touhu_clip_arrow();

        touhu_auto_state = TOUHU_READY_TO_AIM;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_READY_TO_AIM:
        if (!tick_wait(&last_stage_tick, 500))
            return;

        touhu_ready_to_aim();

        touhu_auto_state = TOUHU_AIM;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_AIM:
        if (!tick_wait(&last_stage_tick, 800))
            return;

        touhu_aim();
        is_add_robot = 1;

        touhu_auto_state = TOUHU_AIM_STOP;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_AIM_STOP:
        if (!tick_wait(&last_stage_tick, 100))
            return;

        is_touhu = 1;
        is_add_robot = 1;

        touhu_auto_state = TOUHU_THROW;
        last_stage_tick = touhu_tick;
        return;
    case TOUHU_THROW:
        if (!tick_wait(&last_stage_tick, 2000))
            return;

        touhu_throw_arrow();

        touhu_auto_state = TOUHU_BACK; // Ͷ����ɣ��ص���ʼ״̬
        last_stage_tick = touhu_tick;
    case TOUHU_BACK:
        if (!tick_wait(&last_stage_tick, 1000))
            return;

        set_motor_start_position(-1000);
        chassis_back_to_middle();
    	send_add_point=1;

        touhu_auto_state = TOUHU_START; // �ص���ʼ״̬
        last_stage_tick = touhu_tick;
        return;
    default:
        return;
    }
}

void touhu_start(void)
{
    if (is_move == 1) // ������ƶ�״̬
    {
        move_touhu(); // �ƶ�Ͷ��װ��
    }
    // set_motor_start_position(-1000);
    // chassis_back_to_middle(); // �ص��м�λ��
    is_touhu = 0; // ����Ϊ��Ͷ��״̬
}

void touhu_take_arrow(void) // ����ȡ������
{
    set_motor_start_position(-1000);
    chassis_move_to_take_arrow();
    PWM_Output_ByName("PF13", servo.release_duty); // צ���ſ�
}

void touhu_arrow_giver_turn(void)
{
    arrow_giver_turn_counterclockwise(); // Ͷ��װ����ʱ��ת��
    arrow_giver_turn_counterclockwise(); // Ͷ��װ����ʱ��ת��
    arrow_giver_turn_counterclockwise(); // Ͷ��װ����ʱ��ת��
}

void touhu_arrow_giver_push(void)
{
    arrow_giver_push(); // Ͷ��װ���Ƽ�
    arrow_giver_push(); // Ͷ��װ���Ƽ�
    arrow_giver_push(); // Ͷ��װ���Ƽ�
}

void touhu_clip_arrow(void)
{
    PWM_Output_ByName("PF13", servo.clip_duty); // צ�Ӽн�
}

void touhu_arrow_giver_pull(void)
{
    arrow_giver_pull(); // Ͷ��װ������
    arrow_giver_pull(); // Ͷ��װ������
    arrow_giver_pull(); // Ͷ��װ������
}

void touhu_slip_arrow(void)
{
    PWM_Output_ByName("PF13", servo.slip_duty); // ���û���ռ�ձ�
}

void touhu_ready_to_aim(void)
{
    chassis_back_to_middle(); // �ص��м�λ��
}

void touhu_aim(void)
{
    is_touhu = 1;
}

void touhu_throw_arrow(void)
{
    is_touhu = 0;               // ����Ϊ��Ͷ��״̬
    servo.ready_to_release = 1; // ����Ϊ1����ʾ׼���ͷ�
    set_motor_end_position(1000);
}

void chassis_servo_control(void)
{
    if (is_touhu == 1) // ���Ͷ��
    {
        chassis_pid_control(); // ����PID����
    }
}

void chassis_pid_control(void)
{
    servo.error = servo.hu_x - 290;                    // �������
    Positional_PID_Calc(&chassis_pid, 0, servo.error); // �������PID
    servo.chassis_duty += chassis_pid.output;          // ���µ���ռ�ձ�
    if (servo.chassis_duty <= 3.5 * 100)
    {
        servo.chassis_duty = 3.5 * 100;
    }
    else if (servo.chassis_duty >= 10 * 100)
    {
        servo.chassis_duty = 10 * 100;
    }
    PWM_Output_ByName("CHASSIS_SERVO1", servo.chassis_duty / 100); // ��������̶��1
    PWM_Output_ByName("CHASSIS_SERVO2", servo.chassis_duty / 100); // ��������̶��2
}
void chassis_move_to_take_arrow(void)
{
    servo.chassis_duty = 12.5f * 100;                              // ���õ��̶��ռ�ձ�Ϊ12.4%
    PWM_Output_ByName("CHASSIS_SERVO1", servo.chassis_duty / 100); // ��������̶��1
    PWM_Output_ByName("CHASSIS_SERVO2", servo.chassis_duty / 100); // ��������̶��2
}
void chassis_back_to_middle(void)
{
    servo.chassis_duty = 7.0f * 100;                               // ���õ��̶��ռ�ձ�Ϊ7.4%
    PWM_Output_ByName("CHASSIS_SERVO1", servo.chassis_duty / 100); // ��������̶��1
    PWM_Output_ByName("CHASSIS_SERVO2", servo.chassis_duty / 100); // ��������̶��2
    return;                                                        // ֱ�ӷ���
}
void move_touhu(void)
{
    HAL_UART_Transmit(&huart4, (uint8_t *)"MOVE\n", strlen("MOVE\n"), 50);
    HAL_UART_Transmit(&huart4, (uint8_t *)"MOVE\n", strlen("MOVE\n"), 50);
    HAL_UART_Transmit(&huart4, (uint8_t *)"MOVE\n", strlen("MOVE\n"), 50);
    HAL_UART_Transmit(&huart4, (uint8_t *)"MOVE\n", strlen("MOVE\n"), 50);
    HAL_UART_Transmit(&huart4, (uint8_t *)"MOVE\n", strlen("MOVE\n"), 50);
}
/**************************************************************************
�������ܣ�����ʽPID�����ĳ�ʼ��
��ڲ�����pidָ�롢��ʼ���趨��p��i��dֵ������޷�ֵ
����  ֵ����
**************************************************************************/
void Incremental_PID_Init(PID *pid, float p, float i, float d, float maxOutput)
{
    pid->kp = p;
    pid->ki = i;
    pid->kd = d;
    pid->maxOutput = maxOutput;
}

/**************************************************************************
�������ܣ�����PI������
��ڲ�����pidָ�롢Ŀ��ֵ������ֵ
����  ֵ����
��������ʽ��ɢPID��ʽ
pwm+=Kp[e��k��-e(k-1)]+Ki*e(k)+Kd[e(k)-2e(k-1)+e(k-2)]
e(k)��������ƫ��
e(k-1)������һ�ε�ƫ��  �Դ�����
pwm�����������
�����ǵ��ٶȿ��Ʊջ�ϵͳ���棬ֻʹ��PI����
pwm+=Kp[e��k��-e(k-1)]+Ki*e(k)
**************************************************************************/
void Incremental_PID_Calc(PID *pid, float set_value, float get_value)
{
    pid->error = set_value - get_value; // ����ƫ��
    pid->output += pid->kp * (pid->error - pid->lastError) + pid->ki * pid->error +
                   pid->kd * (pid->error - 2 * pid->lastError + pid->lastlastError); // ����ʽPI������
    pid->lastlastError = pid->lastError;                                             // �������ϴ����
    pid->lastError = pid->error;                                                     // ������һ��ƫ��

    if (pid->output > pid->maxOutput)
        pid->output = pid->maxOutput;
    else if (pid->output < -pid->maxOutput)
        pid->output = -pid->maxOutput; // ����޷�
}

/**************************************************************************
�������ܣ�λ��ʽPID�����ĳ�ʼ��
��ڲ�����pidָ�롢��ʼ���趨��p��i��dֵ�������޷�ֵ������޷�ֵ
����  ֵ����
**************************************************************************/
void Positional_PID_Init(PID *pid, float p, float i, float d, float maxI, float maxOutput)
{
    pid->kp = p;
    pid->ki = i;
    pid->kd = d;
    pid->maxIntegral = maxI;
    pid->maxOutput = maxOutput;
}

// ����һ��pid����
// ����Ϊ(pid�ṹ��,Ŀ��ֵ,����ֵ)������������pid�ṹ���output��Ա��
void Positional_PID_Calc(PID *pid, float set_value, float get_value)
{
    float dout, pout;
    // ��������
    pid->lastError = pid->error;        // ����error������
    pid->error = set_value - get_value; // ������error

    // ����΢��
    dout = (pid->error - pid->lastError) * pid->kd;
    // �������
    pout = pid->error * pid->kp;
    // �������
    pid->integral += pid->error * pid->ki;

    // �����޷�
    if (pid->integral > pid->maxIntegral)
        pid->integral = pid->maxIntegral;
    else if (pid->integral < -pid->maxIntegral)
        pid->integral = -pid->maxIntegral;

    if (pid->integral * servo.error < 0)
    {
        pid->integral = 0;
    }

    if (servo.error < servo.error_threshold)
    {
        pid->integral = 0;
    }
    else if (servo.error_threshold > -servo.error_threshold)
    {
        pid->integral = 0;
    }

    // �������
    pid->output = pout + dout + pid->integral;
    // ����޷�
    if (pid->output > pid->maxOutput)
        pid->output = pid->maxOutput;
    else if (pid->output < -pid->maxOutput)
        pid->output = -pid->maxOutput;
}
