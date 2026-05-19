#ifndef __PID_H
#define __PID_H

#include "main.h"

typedef struct
{
    float kp, ki, kd;                      // ����ϵ��
    float error, lastError, lastlastError; // ���ϴ������ϴ����
    float integral, maxIntegral;           // ���֡������޷�
    float output, maxOutput;               // ���������޷�
} PID;

typedef enum
{
    TOUHU_IDLE = 0,
    TOUHU_START,
    TOUHU_TAKE_ARROW,
    TOUHU_TURN,
    TOUHU_PUSH,
    TOUHU_CLIP_ARROW_1,
    TOUHU_ARROW_GIVER_PULL,
    TOUHU_SLIP_ARROW,
    TOUHU_CLIP_ARROW_2,
    TOUHU_READY_TO_AIM,
    TOUHU_AIM,
    TOUHU_AIM_STOP,
    TOUHU_THROW,
    TOUHU_BACK,
} touhu_state_t;

extern touhu_state_t touhu_auto_state;
extern touhu_state_t touhu_pk_state;
extern touhu_state_t take_arrow_state; // Ͷ��״̬
extern touhu_state_t only_touhu_state; // Ͷ��״̬

extern PID chassis_pid;  // ����PID������
extern uint8_t is_touhu; // �Ƿ�Ͷ��
extern uint8_t is_auto;  // ����ģʽ���߶���ģʽ
extern uint8_t is_move;  // �Ƿ��ƶ�
extern uint8_t is_add_robot;
extern uint8_t touhu_count; // Ͷ��������

void Incremental_PID_Init(PID *pid, float p, float i, float d, float maxOutput);
void Incremental_PID_Calc(PID *pid, float set_value, float get_value);

void Positional_PID_Init(PID *pid, float p, float i, float d, float maxI, float maxOutput);
void Positional_PID_Calc(PID *pid, float set_value, float get_value);

void touhu_auto_state_machine(void);
void touhu_pk_state_machine(void);
void take_arrow_state_machine(void);
void only_touhu_state_machine(void);

void touhu_start(void);
void touhu_take_arrow(void);
void touhu_arrow_giver_turn(void);
void touhu_arrow_giver_push(void);
void touhu_clip_arrow(void);
void touhu_arrow_giver_pull(void);
void touhu_slip_arrow(void);
void touhu_ready_to_aim(void);
void touhu_aim(void);
void touhu_throw_arrow(void);

void chassis_servo_control(void);
void chassis_pid_control(void);
void chassis_move_to_take_arrow(void);
void chassis_back_to_middle(void);
void move_touhu(void);
#endif
