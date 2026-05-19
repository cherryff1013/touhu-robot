#include "arrow_giver.h"
#include "pwm.h"
#include "usart.h"
#include <string.h>

#define N2STR_IMPL(x) #x
#define N2STR(x) N2STR_IMPL(x)

extern UART_HandleTypeDef hlpuart1;
// extern TIM_HandleTypeDef htim8;

static UART_HandleTypeDef *p_huart = &hlpuart1;
// static TIM_HandleTypeDef *p_htim = &htim8;

static volatile uint32_t tick = 0;
static const uint32_t tick_step = 10; // 10ms tick step

static arrow_giver_state_t arrow_giver_state = UNINIT;

/******************************************************************/

#define STOP_STR_0 "#111PDST!"
#define STOP_STR_1 "#222PDST!"
static void stop_servo_turn()
{
    char *ctrlstr = STOP_STR_0;
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 9, HAL_MAX_DELAY);
}

static void stop_servo_push()
{
    char *ctrlstr = STOP_STR_1;
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 9, HAL_MAX_DELAY);
}

/******************************************************************/
#define CLAW_PUSH_STATE1_POS 2000
#define CLAW_PUSH_STATE1_TIM 0400
#define CLAW_PUSH_STATE1_TIM_2 0350
#define CLAW_PUSH_STATE1_TIM_3 0300
static void claw_push_state1()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

static void claw_push_state1_2()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM_2) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

static void claw_push_state1_3()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM_3) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

/******************************************************************/
#define CLAW_PUSH_STATE2_POS 0750
#define CLAW_PUSH_STATE2_TIM 1000
#define CLAW_PUSH_STATE2_TIM_2 0900
#define CLAW_PUSH_STATE2_TIM_3 0800

static void claw_push_state2()
{
    // static const char *ctrlstr = "#222P0600T1000!";
    static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

static void claw_push_state2_2()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM_2) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

static void claw_push_state2_3()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM_3) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

/******************************************************************/
#define CLAW_PULL_POS 2300
#define CLAW_PULL_TIM 1000
#define CLAW_PULL_TIM_2 0900
#define CLAW_PULL_TIM_3 0800

static void claw_pull()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

static void claw_pull_2()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM_2) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

static void claw_pull_3()
{
    static const char *ctrlstr = "#222P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM_3) "!";
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_turn();
}

/******************************************************************/

static void claw_open()
{
    // const uint16_t open_ccr = 170; //
    PWM_Output_ByName("QUIVER_SERVO", 6.4f);
}

static void claw_close()
{
    // const uint16_t close_ccr = 150; // 中位
    // PWM_Output_ByName("QUIVER_SERVO", 7.5f);
    PWM_Output_ByName("QUIVER_SERVO", 5.4f);
}

static void claw_clip()
{
    // const uint16_t close_ccr = 143;
    PWM_Output_ByName("QUIVER_SERVO", 4.8f);
}

/******************************************************************/

#define TURN_TABLE_ID "111"
#define TURN_TABLE_SPEED "T1000"

static void turntable_turn(uint16_t arrow_index)
{
    static const char *ctrlstr_init = "#" TURN_TABLE_ID
                                      "P0730"
                                      "T4000"
                                      "!";
    static const char *ctrlstr0 = "#" TURN_TABLE_ID
                                  "P0730"
                                  "T0500"
                                  "!";
    static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED "!";
    static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED "!";
    static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED "!";
    static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED "!";
    const char *ctrlstr;

    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state == INITING)
    {
        HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
        stop_servo_push();
        return;
    }
    switch (arrow_index)
    {
    case 0:
        ctrlstr = ctrlstr0;
        break;
    case 1:
        ctrlstr = ctrlstr1;
        break;
    case 2:
        ctrlstr = ctrlstr2;
        break;
    case 3:
        ctrlstr = ctrlstr3;
        break;
    case 4:
        ctrlstr = ctrlstr4;
        break;
    default:
        return;
    }
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_push();
}

#define TURN_TABLE_SPEED_2 "T0900"
static void turntable_turn_2(uint16_t arrow_index)
{
    static const char *ctrlstr_init = "#" TURN_TABLE_ID
                                      "P0730"
                                      "T4000"
                                      "!";
    static const char *ctrlstr0 = "#" TURN_TABLE_ID
                                  "P0730"
                                  "T0400"
                                  "!";
    static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED_2 "!";
    static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED_2 "!";
    static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED_2 "!";
    static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED_2 "!";
    const char *ctrlstr;

    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state == INITING)
    {
        HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
        return;
    }
    switch (arrow_index)
    {
    case 0:
        ctrlstr = ctrlstr0;
        break;
    case 1:
        ctrlstr = ctrlstr1;
        break;
    case 2:
        ctrlstr = ctrlstr2;
        break;
    case 3:
        ctrlstr = ctrlstr3;
        break;
    case 4:
        ctrlstr = ctrlstr4;
        break;
    default:
        return;
    }
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_push();
}

#define TURN_TABLE_SPEED_3 "T0800"
static void turntable_turn_3(uint16_t arrow_index)
{
    static const char *ctrlstr_init = "#" TURN_TABLE_ID
                                      "P0730"
                                      "T4000"
                                      "!";
    static const char *ctrlstr0 = "#" TURN_TABLE_ID
                                  "P0730"
                                  "T0300"
                                  "!";
    static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED_3 "!";
    static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED_3 "!";
    static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED_3 "!";
    static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED_3 "!";
    const char *ctrlstr;

    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state == INITING)
    {
        HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
        return;
    }
    switch (arrow_index)
    {
    case 0:
        ctrlstr = ctrlstr0;
        break;
    case 1:
        ctrlstr = ctrlstr1;
        break;
    case 2:
        ctrlstr = ctrlstr2;
        break;
    case 3:
        ctrlstr = ctrlstr3;
        break;
    case 4:
        ctrlstr = ctrlstr4;
        break;
    default:
        return;
    }
    HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
    stop_servo_push();
}
/******************************************************************/

static bool tick_wait(uint32_t *p_tick, uint32_t waittime)
{
    return (*p_tick + waittime) <= tick;
}

static bool arrow_giver_push_impl()
{
    static enum {
        stage_push_idle = 0,
        stage_push_open,
        stage_push_state1,
        stage_push_state1_2, // 防止第一次传输失误
        stage_push_state1_3,
        stage_push_close,
        stage_push_state2,
        stage_push_state2_2,
        stage_push_state2_3,
    } stage = stage_push_idle;
    static uint32_t last_stage_tick;
    switch (stage)
    {
    case stage_push_idle:
        claw_open();
        stage = stage_push_open;
        last_stage_tick = tick;
        return false;
    case stage_push_open:
        if (!tick_wait(&last_stage_tick, 200))
            return false;

        claw_push_state1();
        stage = stage_push_state1;
        last_stage_tick = tick;
        return false;
    case stage_push_state1:
        if (!tick_wait(&last_stage_tick, 50))
            return false;

        claw_push_state1_2();
        stage = stage_push_state1_2;
        last_stage_tick = tick;
        return false;
    case stage_push_state1_2:
        if (!tick_wait(&last_stage_tick, 50))
            return false;

        claw_push_state1_3();
        stage = stage_push_state1_3;
        last_stage_tick = tick;
        return false;
    case stage_push_state1_3:
        if (!tick_wait(&last_stage_tick, 600))
            return false;

        claw_clip();
        stage = stage_push_close;
        last_stage_tick = tick;
        return false;
    case stage_push_close:
        if (!tick_wait(&last_stage_tick, 300))
            return false;

        claw_push_state2();
        stage = stage_push_state2;
        last_stage_tick = tick;
        return false;
    case stage_push_state2:
        if (!tick_wait(&last_stage_tick, 100))
            return false;

        claw_push_state2_2();
        stage = stage_push_state2_2;
        last_stage_tick = tick;
        return false;
    case stage_push_state2_2:
        if (!tick_wait(&last_stage_tick, 100))
            return false;

        claw_push_state2_3();
        stage = stage_push_state2_3;
        last_stage_tick = tick;
        return false;
    case stage_push_state2_3:
        if (!tick_wait(&last_stage_tick, 1300))
            return false;

        stage = stage_push_idle;
        last_stage_tick = tick;
        return true;
    default:
        return false;
    }
    return false;
}

static bool arrow_giver_pull_impl()
{
    static enum {
        stage_pull_idle = 0,
        stage_pull_open,
        stage_pull_pull,
        stage_pull_pull_2,
        stage_pull_pull_3,
        stage_pull_close,
    } stage = stage_pull_idle;
    static uint32_t last_stage_tick;
    switch (stage)
    {
    case stage_pull_idle:
        claw_open();
        stage = stage_pull_open;
        last_stage_tick = tick;
        return false;
    case stage_pull_open:
        if (!tick_wait(&last_stage_tick, 300))
            return false;

        claw_pull();
        stage = stage_pull_pull;
        last_stage_tick = tick;
        return false;
    case stage_pull_pull:
        if (!tick_wait(&last_stage_tick, 100))
            return false;

        claw_pull_2();
        stage = stage_pull_pull_2;
        last_stage_tick = tick;
        return false;
    case stage_pull_pull_2:
        if (!tick_wait(&last_stage_tick, 100))
            return false;

        claw_pull_3();
        stage = stage_pull_pull_3;
        last_stage_tick = tick;
        return false;
    case stage_pull_pull_3:
        if (!tick_wait(&last_stage_tick, 1100))
            return false;

        claw_close();
        stage = stage_pull_close;
        last_stage_tick = tick;
        return false;
    case stage_pull_close:
        if (!tick_wait(&last_stage_tick, 300))
            return false;

        stage = stage_pull_idle;
        last_stage_tick = tick;
        return true;
    default:
        return false;
    }
    return false;
}

static uint16_t cur_giver_turn_idx = 0;

static bool arrow_giver_turn_impl(uint16_t arrow_index)
{
    static enum {
        stage_turn_idle = 0,
        stage_turn_setturn,
        stage_turn_turn,
        stage_turn_turn_2,
        stage_turn_turn_3,
    } stage = stage_turn_idle;

    static uint32_t last_stage_tick;

    switch (stage)
    {
    case stage_turn_idle:
        if (cur_giver_turn_idx == arrow_index)
        {
            return true;
        }
        stage = stage_turn_setturn;
        last_stage_tick = tick;
        return false;
    case stage_turn_setturn:
        turntable_turn(arrow_index);
        stage = stage_turn_turn;
        last_stage_tick = tick;
        return false;
    case stage_turn_turn:
        if (!tick_wait(&last_stage_tick, 100))
            return false;

        turntable_turn_2(arrow_index);
        stage = stage_turn_turn_2;
        last_stage_tick = tick;
        return false;
    case stage_turn_turn_2:
        if (!tick_wait(&last_stage_tick, 100))
            return false;

        turntable_turn_3(arrow_index);
        stage = stage_turn_turn_3;
        last_stage_tick = tick;
        return false;
    case stage_turn_turn_3:
        if (!tick_wait(&last_stage_tick, 1000))
            return false;

        stage = stage_turn_idle;
        last_stage_tick = tick;
        return true;
    default:
        return false;
    }
    return false;
}

bool arrow_giver_init_impl()
{
    if (arrow_giver_state != INITING)
    {
        return false;
    }
    static enum { stage_init_idle = 0,
                  stage_init_pull,
                  stage_init_turn,
                  stage_init_inited } stage = stage_init_idle;
    static uint32_t last_stage_tick;
    switch (stage)
    {
    case stage_init_idle:

        claw_close();
        claw_pull();
        stage = stage_init_pull;
        last_stage_tick = tick;
        return false;
    case stage_init_pull:
        if (!tick_wait(&last_stage_tick, 1800))
            return false;
        turntable_turn(1);
        stage = stage_init_turn;
        last_stage_tick = tick;
        return false;
    case stage_init_turn:
        if (!tick_wait(&last_stage_tick, 4200))
            return false;
        stage = stage_init_inited;
        last_stage_tick = tick;
        return true;
    default:
        return false;
    }
}

void arrow_giver_push()
{
    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state != IDLE)
        return;
    if (cur_giver_turn_idx == 0)
    {
        return;
    }
    arrow_giver_push_impl();
    arrow_giver_state = PUSH;
    return;
}

void arrow_giver_pull()
{
    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state == IDLE)
    {
        return;
    }

    if (arrow_giver_state != PUSH_COMPLETE)
        return;
    arrow_giver_pull_impl();
    arrow_giver_state = PULL;
    return;
}

void arrow_giver_turn_clockwise()
{
    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state != IDLE)
    {
        return;
    }
    if (cur_giver_turn_idx == 0)
    {
        return;
    }
    arrow_giver_turn_impl(cur_giver_turn_idx - 1);
    cur_giver_turn_idx -= 1;
    arrow_giver_state = TURN;
    return;
}

void arrow_giver_turn_counterclockwise()
{
    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    if (arrow_giver_state != IDLE)
    {
        return;
    }
    if (cur_giver_turn_idx == 4)
    {
        return;
    }
    arrow_giver_turn_impl(cur_giver_turn_idx + 1);
    cur_giver_turn_idx += 1;
    arrow_giver_state = TURN;
    return;
}

static char who_is_checking = 'n'; // n:none/p:push/t:turn

char arrow_giver_check_push_rx_buffer[64];
volatile char *push_rx_buffer_top = &arrow_giver_check_push_rx_buffer[0];

int arrow_giver_check_push_impl()
{
    static enum { stage_check_push_idle = 0,
                  stage_check_push_send,
                  stage_check_push_wait,
                  stage_check_push_judge } stage = stage_check_push_idle;
    static uint32_t last_stage_tick;
    static int call_cnt = 0;
    static char *last_top = NULL;

    static const char *ctrlstr = "#222PRAD!";

    switch (stage)
    {
    case stage_check_push_idle:
        who_is_checking = 'p';
        call_cnt = 1;
        stage = stage_check_push_send;
        return 1;
    case stage_check_push_send:
        call_cnt++;
        push_rx_buffer_top = &arrow_giver_check_push_rx_buffer[0];
        last_top = NULL;

        HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 9, HAL_MAX_DELAY);
        stage = stage_check_push_wait;
        return 1;
    case stage_check_push_wait:
        call_cnt++;
        if (last_top != push_rx_buffer_top && push_rx_buffer_top != &arrow_giver_check_push_rx_buffer[0])
        {
            last_top = push_rx_buffer_top;
            return 1;
        }
        else if (last_top == push_rx_buffer_top)
        {
            stage = stage_check_push_judge;
            return 1;
        }
        else
        {
            if (call_cnt < 10)
            {
                return 1;
            }
            else
            {
                stage = stage_check_push_idle;
                who_is_checking = 'n';
                return -1;
            }
        }
    case stage_check_push_judge:
        push_rx_buffer_top++; // 防止后来的更改覆盖/0
        *last_top = '\0';
        char *check_str = NULL;
        if (arrow_giver_state == IDLE)
        {
            check_str = "#222P" N2STR(CLAW_PULL_POS) "!";
        }
        else if (arrow_giver_state == PUSH_COMPLETE)
        {
            check_str = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "!";
        }

        if (strcmp(arrow_giver_check_push_rx_buffer, check_str) == 0)
        {
            stage = stage_check_push_idle;
            who_is_checking = 'n';
            return 0;
        }
        else
        {
            stage = stage_check_push_idle;
            who_is_checking = 'n';
            return -1;
        }
    default:
        who_is_checking = 'n';
        return -1;
    }
}

// ret: 0 正常 1 正在检查 -1 检查出错或超时

int arrow_giver_check_push()
{
    if (arrow_giver_state == IDLE)
    {
        return arrow_giver_check_push();
    }
    if (arrow_giver_state == PUSH_COMPLETE)
    {
        return arrow_giver_check_push();
    }
    return -1;
}

char arrow_giver_check_turn_rx_buffer[64];
volatile char *turn_rx_buffer_top = &arrow_giver_check_turn_rx_buffer[0];

int arrow_giver_check_turn_impl()
{
    static enum { stage_check_turn_idle = 0,
                  stage_check_turn_send,
                  stage_check_turn_wait,
                  stage_check_turn_judge } stage = stage_check_turn_idle;
    static uint32_t last_stage_tick;
    static int call_cnt = 0;
    static char *last_top = NULL;

    static const char *ctrlstr = "#111PRAD!";

    switch (stage)
    {
    case stage_check_turn_idle:
        who_is_checking = 't';
        call_cnt = 1;
        stage = stage_check_turn_send;
        return 1;
    case stage_check_turn_send:
        call_cnt++;
        turn_rx_buffer_top = &arrow_giver_check_turn_rx_buffer[0];
        last_top = NULL;

        HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 9, HAL_MAX_DELAY);
        stage = stage_check_turn_wait;
        return 1;
    case stage_check_turn_wait:
        call_cnt++;
        if (last_top != turn_rx_buffer_top && turn_rx_buffer_top != &arrow_giver_check_push_rx_buffer[0])
        {
            last_top = turn_rx_buffer_top;
            return 1;
        }
        else if (last_top == turn_rx_buffer_top)
        {
            stage = stage_check_turn_judge;
            return 1;
        }
        else
        {
            if (call_cnt < 10)
            {
                return 1;
            }
            else
            {
                who_is_checking = 'n';
                stage = stage_check_turn_idle;
                return -1;
            }
        }
    case stage_check_turn_judge:
        turn_rx_buffer_top++; // 防止后来的更改覆盖/0
        *last_top = '\0';
        char *check_str = NULL;
        if (cur_giver_turn_idx == 0)
        {
            check_str = "#111P" N2STR(0730) "!";
        }
        else if (cur_giver_turn_idx == 1)
        {
            check_str = "#111P" N2STR(0750) "!";
        }
        else if (cur_giver_turn_idx == 2)
        {
            check_str = "#111P" N2STR(1250) "!";
        }
        else if (cur_giver_turn_idx == 3)
        {
            check_str = "#111P" N2STR(1750) "!";
        }
        else if (cur_giver_turn_idx == 4)
        {
            check_str = "#111P" N2STR(2250) "!";
        }
        else
        {
            who_is_checking = 'n';
            return -1;
        }

        if (strcmp(arrow_giver_check_turn_rx_buffer, check_str) == 0)
        {
            stage = stage_check_turn_idle;
            who_is_checking = 'n';
            return 0;
        }
        else
        {
            stage = stage_check_turn_idle;
            who_is_checking = 'n';
            return -1;
        }
    default:
        who_is_checking = 'n';
        return -1;
    }
}

int arrow_giver_check_turn()
{
    if (arrow_giver_state == IDLE)
    {
        return arrow_giver_check_turn_impl();
    }
    return -1;
}

void arrow_giver_update_tick()
{
    if (arrow_giver_state == UNINIT)
    {
        return;
    }
    tick += tick_step;

    switch (arrow_giver_state)
    {
    case INITING:
        if (arrow_giver_init_impl())
        {
            arrow_giver_state = IDLE;
        }
        return;
    case IDLE:
        return;
    case PUSH:
        if (arrow_giver_push_impl())
        {
            arrow_giver_state = PUSH_COMPLETE;
        }
        return;
    case PUSH_COMPLETE:
        return;
    case PULL:
        if (arrow_giver_pull_impl())
        {
            arrow_giver_state = IDLE;
        }
        return;
    case TURN:
        if (arrow_giver_turn_impl(cur_giver_turn_idx))
        {
            arrow_giver_state = IDLE;
        }
        return;
    default:
        return;
    }
}

volatile int arrow_giver_recv_cnt = 0;

void arrow_giver_check_receive(char ch)
{
    arrow_giver_recv_cnt++;
    if (who_is_checking == 'p')
    {
        *push_rx_buffer_top = ch;
        push_rx_buffer_top++;
    }
    else if (who_is_checking == 't')
    {
        *turn_rx_buffer_top = ch;
        turn_rx_buffer_top++;
    }
    else
    {
        ;
    }
}

arrow_giver_state_t arrow_giver_get_state()
{
    return arrow_giver_state;
}

void arrow_giver_init()
{
    arrow_giver_state = INITING;
    tick = 0;
    cur_giver_turn_idx = 0;
}

// #include "arrow_giver.h"
// #include "pwm.h"
// #include "usart.h"

// #define N2STR_IMPL(x) #x
// #define N2STR(x) N2STR_IMPL(x)

// extern UART_HandleTypeDef hlpuart1;
// // extern TIM_HandleTypeDef htim8;

// static UART_HandleTypeDef *p_huart = &hlpuart1;
// // static TIM_HandleTypeDef *p_htim = &htim8;

// static volatile uint32_t tick = 0;
// static const uint32_t tick_step = 10; // 10ms tick step

// static arrow_giver_state_t arrow_giver_state = UNINIT;

// /******************************************************************/

// #define STOP_STR_0 "#111PDST!"
// #define STOP_STR_1 "#222PDST!"
// static void stop_servo_turn()
// {
//     char *ctrlstr = STOP_STR_0;
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 9, HAL_MAX_DELAY);
// }

// static void stop_servo_push()
// {
//     char *ctrlstr = STOP_STR_1;
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 9, HAL_MAX_DELAY);
// }

// /******************************************************************/
// #define CLAW_PUSH_STATE1_POS 2000
// #define CLAW_PUSH_STATE1_TIM 0400
// #define CLAW_PUSH_STATE1_TIM_2 0350
// #define CLAW_PUSH_STATE1_TIM_3 0300
// static void claw_push_state1()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// static void claw_push_state1_2()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM_2) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// static void claw_push_state1_3()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM_3) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// /******************************************************************/
// #define CLAW_PUSH_STATE2_POS 800
// #define CLAW_PUSH_STATE2_TIM 1000
// #define CLAW_PUSH_STATE2_TIM_2 0900
// #define CLAW_PUSH_STATE2_TIM_3 0800

// static void claw_push_state2()
// {
//     // static const char *ctrlstr = "#222P0600T1000!";
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// static void claw_push_state2_2()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM_2) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// static void claw_push_state2_3()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM_3) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// /******************************************************************/
// #define CLAW_PULL_POS 2300
// #define CLAW_PULL_TIM 1000
// #define CLAW_PULL_TIM_2 0900
// #define CLAW_PULL_TIM_3 0800

// static void claw_pull()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// static void claw_pull_2()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM_2) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// static void claw_pull_3()
// {
//     static const char *ctrlstr = "#222P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM_3) "!";
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_turn();
// }

// /******************************************************************/

// static void claw_open()
// {
//     // const uint16_t open_ccr = 170; //
//     PWM_Output_ByName("QUIVER_SERVO", 6.4f);
// }

// static void claw_close()
// {
//     // const uint16_t close_ccr = 150; // 中位
//     // PWM_Output_ByName("QUIVER_SERVO", 7.5f);
//     PWM_Output_ByName("QUIVER_SERVO", 5.4f);
// }

// static void claw_clip()
// {
//     // const uint16_t close_ccr = 143;
//     PWM_Output_ByName("QUIVER_SERVO", 4.8f);
// }

// /******************************************************************/

// #define TURN_TABLE_ID "111"
// #define TURN_TABLE_SPEED "T1000"

// static void turntable_turn(uint16_t arrow_index)
// {
//     static const char *ctrlstr_init = "#" TURN_TABLE_ID
//                                       "P0730"
//                                       "T4000"
//                                       "!";
//     static const char *ctrlstr0 = "#" TURN_TABLE_ID
//                                   "P0730"
//                                   "T0500"
//                                   "!";
//     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED "!";
//     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED "!";
//     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED "!";
//     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED "!";
//     const char *ctrlstr;

//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state == INITING)
//     {
//         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
//         stop_servo_push();
//         return;
//     }
//     switch (arrow_index)
//     {
//     case 0:
//         ctrlstr = ctrlstr0;
//         break;
//     case 1:
//         ctrlstr = ctrlstr1;
//         break;
//     case 2:
//         ctrlstr = ctrlstr2;
//         break;
//     case 3:
//         ctrlstr = ctrlstr3;
//         break;
//     case 4:
//         ctrlstr = ctrlstr4;
//         break;
//     default:
//         return;
//     }
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_push();
// }

// #define TURN_TABLE_SPEED_2 "T0900"
// static void turntable_turn_2(uint16_t arrow_index)
// {
//     static const char *ctrlstr_init = "#" TURN_TABLE_ID
//                                       "P0730"
//                                       "T4000"
//                                       "!";
//     static const char *ctrlstr0 = "#" TURN_TABLE_ID
//                                   "P0730"
//                                   "T0400"
//                                   "!";
//     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED_2 "!";
//     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED_2 "!";
//     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED_2 "!";
//     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED_2 "!";
//     const char *ctrlstr;

//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state == INITING)
//     {
//         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
//         return;
//     }
//     switch (arrow_index)
//     {
//     case 0:
//         ctrlstr = ctrlstr0;
//         break;
//     case 1:
//         ctrlstr = ctrlstr1;
//         break;
//     case 2:
//         ctrlstr = ctrlstr2;
//         break;
//     case 3:
//         ctrlstr = ctrlstr3;
//         break;
//     case 4:
//         ctrlstr = ctrlstr4;
//         break;
//     default:
//         return;
//     }
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_push();
// }

// #define TURN_TABLE_SPEED_3 "T0800"
// static void turntable_turn_3(uint16_t arrow_index)
// {
//     static const char *ctrlstr_init = "#" TURN_TABLE_ID
//                                       "P0730"
//                                       "T4000"
//                                       "!";
//     static const char *ctrlstr0 = "#" TURN_TABLE_ID
//                                   "P0730"
//                                   "T0300"
//                                   "!";
//     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED_3 "!";
//     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED_3 "!";
//     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED_3 "!";
//     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED_3 "!";
//     const char *ctrlstr;

//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state == INITING)
//     {
//         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
//         return;
//     }
//     switch (arrow_index)
//     {
//     case 0:
//         ctrlstr = ctrlstr0;
//         break;
//     case 1:
//         ctrlstr = ctrlstr1;
//         break;
//     case 2:
//         ctrlstr = ctrlstr2;
//         break;
//     case 3:
//         ctrlstr = ctrlstr3;
//         break;
//     case 4:
//         ctrlstr = ctrlstr4;
//         break;
//     default:
//         return;
//     }
//     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
//     stop_servo_push();
// }
// /******************************************************************/

// static bool tick_wait(uint32_t *p_tick, uint32_t waittime)
// {
//     return (*p_tick + waittime) <= tick;
// }

// static bool arrow_giver_push_impl()
// {
//     static enum {
//         stage_push_idle = 0,
//         stage_push_open,
//         stage_push_state1,
//         stage_push_state1_2, // 防止第一次传输失误
//         stage_push_state1_3,
//         stage_push_close,
//         stage_push_state2,
//         stage_push_state2_2,
//         stage_push_state2_3,
//     } stage = stage_push_idle;
//     static uint32_t last_stage_tick;
//     switch (stage)
//     {
//     case stage_push_idle:
//         claw_open();
//         stage = stage_push_open;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_open:
//         if (!tick_wait(&last_stage_tick, 200))
//             return false;

//         claw_push_state1();
//         stage = stage_push_state1;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_state1:
//         if (!tick_wait(&last_stage_tick, 50))
//             return false;

//         claw_push_state1_2();
//         stage = stage_push_state1_2;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_state1_2:
//         if (!tick_wait(&last_stage_tick, 50))
//             return false;

//         claw_push_state1_3();
//         stage = stage_push_state1_3;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_state1_3:
//         if (!tick_wait(&last_stage_tick, 600))
//             return false;

//         claw_clip();
//         stage = stage_push_close;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_close:
//         if (!tick_wait(&last_stage_tick, 300))
//             return false;

//         claw_push_state2();
//         stage = stage_push_state2;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_state2:
//         if (!tick_wait(&last_stage_tick, 100))
//             return false;

//         claw_push_state2_2();
//         stage = stage_push_state2_2;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_state2_2:
//         if (!tick_wait(&last_stage_tick, 100))
//             return false;

//         claw_push_state2_3();
//         stage = stage_push_state2_3;
//         last_stage_tick = tick;
//         return false;
//     case stage_push_state2_3:
//         if (!tick_wait(&last_stage_tick, 1300))
//             return false;

//         stage = stage_push_idle;
//         last_stage_tick = tick;
//         return true;
//     default:
//         return false;
//     }
//     return false;
// }

// static bool arrow_giver_pull_impl()
// {
//     static enum {
//         stage_pull_idle = 0,
//         stage_pull_open,
//         stage_pull_pull,
//         stage_pull_pull_2,
//         stage_pull_pull_3,
//         stage_pull_close,
//     } stage = stage_pull_idle;
//     static uint32_t last_stage_tick;
//     switch (stage)
//     {
//     case stage_pull_idle:
//         claw_open();
//         stage = stage_pull_open;
//         last_stage_tick = tick;
//         return false;
//     case stage_pull_open:
//         if (!tick_wait(&last_stage_tick, 300))
//             return false;

//         claw_pull();
//         stage = stage_pull_pull;
//         last_stage_tick = tick;
//         return false;
//     case stage_pull_pull:
//         if (!tick_wait(&last_stage_tick, 100))
//             return false;

//         claw_pull_2();
//         stage = stage_pull_pull_2;
//         last_stage_tick = tick;
//         return false;
//     case stage_pull_pull_2:
//         if (!tick_wait(&last_stage_tick, 100))
//             return false;

//         claw_pull_3();
//         stage = stage_pull_pull_3;
//         last_stage_tick = tick;
//         return false;
//     case stage_pull_pull_3:
//         if (!tick_wait(&last_stage_tick, 1100))
//             return false;

//         claw_close();
//         stage = stage_pull_close;
//         last_stage_tick = tick;
//         return false;
//     case stage_pull_close:
//         if (!tick_wait(&last_stage_tick, 300))
//             return false;

//         stage = stage_pull_idle;
//         last_stage_tick = tick;
//         return true;
//     default:
//         return false;
//     }
//     return false;
// }

// static uint16_t cur_giver_turn_idx = 0;

// static bool arrow_giver_turn_impl(uint16_t arrow_index)
// {
//     static enum {
//         stage_turn_idle = 0,
//         stage_turn_setturn,
//         stage_turn_turn,
//         stage_turn_turn_2,
//         stage_turn_turn_3,
//     } stage = stage_turn_idle;

//     static uint32_t last_stage_tick;

//     switch (stage)
//     {
//     case stage_turn_idle:
//         if (cur_giver_turn_idx == arrow_index)
//         {
//             return true;
//         }
//         stage = stage_turn_setturn;
//         last_stage_tick = tick;
//         return false;
//     case stage_turn_setturn:
//         turntable_turn(arrow_index);
//         stage = stage_turn_turn;
//         last_stage_tick = tick;
//         return false;
//     case stage_turn_turn:
//         if (!tick_wait(&last_stage_tick, 100))
//             return false;

//         turntable_turn_2(arrow_index);
//         stage = stage_turn_turn_2;
//         last_stage_tick = tick;
//         return false;
//     case stage_turn_turn_2:
//         if (!tick_wait(&last_stage_tick, 100))
//             return false;

//         turntable_turn_3(arrow_index);
//         stage = stage_turn_turn_3;
//         last_stage_tick = tick;
//         return false;
//     case stage_turn_turn_3:
//         if (!tick_wait(&last_stage_tick, 1000))
//             return false;

//         stage = stage_turn_idle;
//         last_stage_tick = tick;
//         return true;
//     default:
//         return false;
//     }
//     return false;
// }

// bool arrow_giver_init_impl()
// {
//     if (arrow_giver_state != INITING)
//     {
//         return false;
//     }
//     static enum { stage_init_idle = 0,
//                   stage_init_pull,
//                   stage_init_turn,
//                   stage_init_inited } stage = stage_init_idle;
//     static uint32_t last_stage_tick;
//     switch (stage)
//     {
//     case stage_init_idle:

//         claw_close();
//         claw_pull();
//         stage = stage_init_pull;
//         last_stage_tick = tick;
//         return false;
//     case stage_init_pull:
//         if (!tick_wait(&last_stage_tick, 1800))
//             return false;
//         turntable_turn(1);
//         stage = stage_init_turn;
//         last_stage_tick = tick;
//         return false;
//     case stage_init_turn:
//         if (!tick_wait(&last_stage_tick, 4200))
//             return false;
//         stage = stage_init_inited;
//         last_stage_tick = tick;
//         return true;
//     default:
//         return false;
//     }
// }

// void arrow_giver_push()
// {
//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state != IDLE)
//         return;
//     if (cur_giver_turn_idx == 0)
//     {
//         return;
//     }
//     arrow_giver_push_impl();
//     arrow_giver_state = PUSH;
//     return;
// }

// void arrow_giver_pull()
// {
//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state == IDLE)
//     {
//         return;
//     }

//     if (arrow_giver_state != PUSH_COMPLETE)
//         return;
//     arrow_giver_pull_impl();
//     arrow_giver_state = PULL;
//     return;
// }

// void arrow_giver_turn_clockwise()
// {
//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state != IDLE)
//     {
//         return;
//     }
//     if (cur_giver_turn_idx == 0)
//     {
//         return;
//     }
//     arrow_giver_turn_impl(cur_giver_turn_idx - 1);
//     cur_giver_turn_idx -= 1;
//     arrow_giver_state = TURN;
//     return;
// }

// void arrow_giver_turn_counterclockwise()
// {
//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     if (arrow_giver_state != IDLE)
//     {
//         return;
//     }
//     if (cur_giver_turn_idx == 4)
//     {
//         return;
//     }
//     arrow_giver_turn_impl(cur_giver_turn_idx + 1);
//     cur_giver_turn_idx += 1;
//     arrow_giver_state = TURN;
//     return;
// }

// // int arrow_giver_check_push_impl()
// // {
// //     static enum { stage_check_push_idle = 0,
// //                   stage_check_push_send,
// //                   stage_check_push_wait,
// //                   stage_check_push_judge } stage = stage_init_idle;
// //     static uint32_t last_stage_tick;
// //     switch (stage)
// //     {
// //     case stage_check_push_idle:

// //         claw_close();
// //         claw_pull();
// //         stage = stage_init_pull;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_check_push_send:
// //         if (!tick_wait(&last_stage_tick, 1800))
// //             return false;
// //         turntable_turn(1);
// //         stage = stage_init_turn;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_check_push_wait:
// //         if (!tick_wait(&last_stage_tick, 4200))
// //             return false;
// //         stage = stage_init_inited;
// //         last_stage_tick = tick;
// //         return true;
// //     case stage_check_push_judge:
// //         return;
// //     default:
// //         return -1;
// //     }
// // }

// // ret: 0 正常 1 正在检查 -1 检查出错或超时

// // int arrow_giver_check_push() {
// //     if (arrow_giver_state == UNINIT) {
// //         return -1;
// //     }
// //     if (arrow_giver_state == IDLE) {
// //         return xx;
// //     }
// //     if (arrow_giver_state == PUSH_COMPLETE) {
// //         return xx;
// //     }
// //     if (arrow_giver_state == CHECKING_PUSH) {
// //         return;
// //     }
// //     if (arrow_giver_state == CHECKING_TURN) {
// //         return;
// //     }
// // }

// // int arrow_giver_check_turn() {
// //     ;
// // }

// void arrow_giver_update_tick()
// {
//     if (arrow_giver_state == UNINIT)
//     {
//         return;
//     }
//     tick += tick_step;

//     switch (arrow_giver_state)
//     {
//     case INITING:
//         if (arrow_giver_init_impl())
//         {
//             arrow_giver_state = IDLE;
//         }
//         return;
//     case IDLE:
//         return;
//     case PUSH:
//         if (arrow_giver_push_impl())
//         {
//             arrow_giver_state = PUSH_COMPLETE;
//         }
//         return;
//     case PUSH_COMPLETE:
//         return;
//     case PULL:
//         if (arrow_giver_pull_impl())
//         {
//             arrow_giver_state = IDLE;
//         }
//         return;
//     case TURN:
//         if (arrow_giver_turn_impl(cur_giver_turn_idx))
//         {
//             arrow_giver_state = IDLE;
//         }
//         return;
//     default:
//         return;
//     }
// }

// arrow_giver_state_t arrow_giver_get_state()
// {
//     return arrow_giver_state;
// }

// void arrow_giver_init()
// {
//     arrow_giver_state = INITING;
//     tick = 0;
//     cur_giver_turn_idx = 0;
// }

// // #include "arrow_giver.h"
// // #include "pwm.h"
// // #include "usart.h"

// // #define N2STR_IMPL(x) #x
// // #define N2STR(x) N2STR_IMPL(x)

// // extern UART_HandleTypeDef hlpuart1;
// // // extern TIM_HandleTypeDef htim8;

// // static UART_HandleTypeDef *p_huart = &hlpuart1;
// // // static TIM_HandleTypeDef *p_htim = &htim8;

// // static volatile uint32_t tick = 0;
// // static const uint32_t tick_step = 10; // 10ms tick step

// // static arrow_giver_state_t arrow_giver_state = UNINIT;

// // /******************************************************************/
// // #define CLAW_PUSH_STATE1_POS 2000
// // #define CLAW_PUSH_STATE1_TIM 0400
// // #define CLAW_PUSH_STATE1_TIM_2 0350
// // #define CLAW_PUSH_STATE1_TIM_3 0300
// // static void claw_push_state1()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // static void claw_push_state1_2()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM_2) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // static void claw_push_state1_3()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PUSH_STATE1_POS) "T" N2STR(CLAW_PUSH_STATE1_TIM_3) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // /******************************************************************/
// // #define CLAW_PUSH_STATE2_POS 0600
// // #define CLAW_PUSH_STATE2_TIM 1000
// // #define CLAW_PUSH_STATE2_TIM_2 0900
// // #define CLAW_PUSH_STATE2_TIM_3 0800

// // static void claw_push_state2()
// // {
// //     // static const char *ctrlstr = "#001P0600T1000!";
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // static void claw_push_state2_2()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM_2) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // static void claw_push_state2_3()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PUSH_STATE2_POS) "T" N2STR(CLAW_PUSH_STATE2_TIM_3) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // /******************************************************************/
// // #define CLAW_PULL_POS 2300
// // #define CLAW_PULL_TIM 1000
// // #define CLAW_PULL_TIM_2 0900
// // #define CLAW_PULL_TIM_3 0800

// // static void claw_pull()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // static void claw_pull_2()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM_2) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // static void claw_pull_3()
// // {
// //     static const char *ctrlstr = "#001P" N2STR(CLAW_PULL_POS) "T" N2STR(CLAW_PULL_TIM_3) "!";
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // /******************************************************************/

// // static void claw_open()
// // {
// //     // const uint16_t open_ccr = 170; //
// //     PWM_Output_ByName("QUIVER_SERVO", 6.4f);
// // }

// // static void claw_close()
// // {
// //     // const uint16_t close_ccr = 150; // 中位
// //     // PWM_Output_ByName("QUIVER_SERVO", 7.5f);
// //     PWM_Output_ByName("QUIVER_SERVO", 5.4f);
// // }

// // static void claw_clip()
// // {
// //     // const uint16_t close_ccr = 143;
// //     PWM_Output_ByName("QUIVER_SERVO", 4.8f);
// // }

// // /******************************************************************/

// // #define TURN_TABLE_ID "000"
// // #define TURN_TABLE_SPEED "T1000"

// // static void turntable_turn(uint16_t arrow_index)
// // {
// //     static const char *ctrlstr_init = "#" TURN_TABLE_ID
// //                                       "P0730"
// //                                       "T4000"
// //                                       "!";
// //     static const char *ctrlstr0 = "#" TURN_TABLE_ID
// //                                   "P0730"
// //                                   "T0500"
// //                                   "!";
// //     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED "!";
// //     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED "!";
// //     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED "!";
// //     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED "!";
// //     const char *ctrlstr;

// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state == INITING)
// //     {
// //         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
// //         return;
// //     }
// //     switch (arrow_index)
// //     {
// //     case 0:
// //         ctrlstr = ctrlstr0;
// //         break;
// //     case 1:
// //         ctrlstr = ctrlstr1;
// //         break;
// //     case 2:
// //         ctrlstr = ctrlstr2;
// //         break;
// //     case 3:
// //         ctrlstr = ctrlstr3;
// //         break;
// //     case 4:
// //         ctrlstr = ctrlstr4;
// //         break;
// //     default:
// //         return;
// //     }
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // #define TURN_TABLE_SPEED_2 "T0900"
// // static void turntable_turn_2(uint16_t arrow_index)
// // {
// //     static const char *ctrlstr_init = "#" TURN_TABLE_ID
// //                                       "P0730"
// //                                       "T4000"
// //                                       "!";
// //     static const char *ctrlstr0 = "#" TURN_TABLE_ID
// //                                   "P0730"
// //                                   "T0400"
// //                                   "!";
// //     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED_2 "!";
// //     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED_2 "!";
// //     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED_2 "!";
// //     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED_2 "!";
// //     const char *ctrlstr;

// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state == INITING)
// //     {
// //         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
// //         return;
// //     }
// //     switch (arrow_index)
// //     {
// //     case 0:
// //         ctrlstr = ctrlstr0;
// //         break;
// //     case 1:
// //         ctrlstr = ctrlstr1;
// //         break;
// //     case 2:
// //         ctrlstr = ctrlstr2;
// //         break;
// //     case 3:
// //         ctrlstr = ctrlstr3;
// //         break;
// //     case 4:
// //         ctrlstr = ctrlstr4;
// //         break;
// //     default:
// //         return;
// //     }
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // #define TURN_TABLE_SPEED_3 "T0800"
// // static void turntable_turn_3(uint16_t arrow_index)
// // {
// //     static const char *ctrlstr_init = "#" TURN_TABLE_ID
// //                                       "P0730"
// //                                       "T4000"
// //                                       "!";
// //     static const char *ctrlstr0 = "#" TURN_TABLE_ID
// //                                   "P0730"
// //                                   "T0300"
// //                                   "!";
// //     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED_3 "!";
// //     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED_3 "!";
// //     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED_3 "!";
// //     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED_3 "!";
// //     const char *ctrlstr;

// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state == INITING)
// //     {
// //         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
// //         return;
// //     }
// //     switch (arrow_index)
// //     {
// //     case 0:
// //         ctrlstr = ctrlstr0;
// //         break;
// //     case 1:
// //         ctrlstr = ctrlstr1;
// //         break;
// //     case 2:
// //         ctrlstr = ctrlstr2;
// //         break;
// //     case 3:
// //         ctrlstr = ctrlstr3;
// //         break;
// //     case 4:
// //         ctrlstr = ctrlstr4;
// //         break;
// //     default:
// //         return;
// //     }
// //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // }

// // /******************************************************************/

// // static bool tick_wait(uint32_t *p_tick, uint32_t waittime)
// // {
// //     return (*p_tick + waittime) <= tick;
// // }

// // static bool arrow_giver_push_impl()
// // {
// //     static enum {
// //         stage_push_idle = 0,
// //         stage_push_open,
// //         stage_push_state1,
// //         stage_push_state1_2, // 防止第一次传输失误
// //         stage_push_state1_3,
// //         stage_push_close,
// //         stage_push_state2,
// //         stage_push_state2_2,
// //         stage_push_state2_3,
// //     } stage = stage_push_idle;
// //     static uint32_t last_stage_tick;
// //     switch (stage)
// //     {
// //     case stage_push_idle:
// //         claw_open();
// //         stage = stage_push_open;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_open:
// //         if (!tick_wait(&last_stage_tick, 200))
// //             return false;

// //         claw_push_state1();
// //         stage = stage_push_state1;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_state1:
// //         if (!tick_wait(&last_stage_tick, 50))
// //             return false;

// //         claw_push_state1_2();
// //         stage = stage_push_state1_2;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_state1_2:
// //         if (!tick_wait(&last_stage_tick, 50))
// //             return false;

// //         claw_push_state1_3();
// //         stage = stage_push_state1_3;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_state1_3:
// //         if (!tick_wait(&last_stage_tick, 600))
// //             return false;

// //         claw_clip();
// //         stage = stage_push_close;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_close:
// //         if (!tick_wait(&last_stage_tick, 300))
// //             return false;

// //         claw_push_state2();
// //         stage = stage_push_state2;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_state2:
// //         if (!tick_wait(&last_stage_tick, 100))
// //             return false;

// //         claw_push_state2_2();
// //         stage = stage_push_state2_2;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_state2_2:
// //         if (!tick_wait(&last_stage_tick, 100))
// //             return false;

// //         claw_push_state2_3();
// //         stage = stage_push_state2_3;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_push_state2_3:
// //         if (!tick_wait(&last_stage_tick, 1300))
// //             return false;

// //         stage = stage_push_idle;
// //         last_stage_tick = tick;
// //         return true;
// //     default:
// //         return false;
// //     }
// //     return false;
// // }

// // static bool arrow_giver_pull_impl()
// // {
// //     static enum {
// //         stage_pull_idle = 0,
// //         stage_pull_open,
// //         stage_pull_pull,
// //         stage_pull_pull_2,
// //         stage_pull_pull_3,
// //         stage_pull_close,
// //     } stage = stage_pull_idle;
// //     static uint32_t last_stage_tick;
// //     switch (stage)
// //     {
// //     case stage_pull_idle:
// //         claw_open();
// //         stage = stage_pull_open;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_pull_open:
// //         if (!tick_wait(&last_stage_tick, 300))
// //             return false;

// //         claw_pull();
// //         stage = stage_pull_pull;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_pull_pull:
// //         if (!tick_wait(&last_stage_tick, 100))
// //             return false;

// //         claw_pull_2();
// //         stage = stage_pull_pull_2;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_pull_pull_2:
// //         if (!tick_wait(&last_stage_tick, 100))
// //             return false;

// //         claw_pull_3();
// //         stage = stage_pull_pull_3;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_pull_pull_3:
// //         if (!tick_wait(&last_stage_tick, 1100))
// //             return false;

// //         claw_close();
// //         stage = stage_pull_close;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_pull_close:
// //         if (!tick_wait(&last_stage_tick, 300))
// //             return false;

// //         stage = stage_pull_idle;
// //         last_stage_tick = tick;
// //         return true;
// //     default:
// //         return false;
// //     }
// //     return false;
// // }

// // static uint16_t cur_giver_turn_idx = 0;

// // static bool arrow_giver_turn_impl(uint16_t arrow_index)
// // {
// //     static enum {
// //         stage_turn_idle = 0,
// //         stage_turn_setturn,
// //         stage_turn_turn,
// //         stage_turn_turn_2,
// //         stage_turn_turn_3,
// //     } stage = stage_turn_idle;

// //     static uint32_t last_stage_tick;

// //     switch (stage)
// //     {
// //     case stage_turn_idle:
// //         if (cur_giver_turn_idx == arrow_index)
// //         {
// //             return true;
// //         }
// //         stage = stage_turn_setturn;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_turn_setturn:
// //         turntable_turn(arrow_index);
// //         stage = stage_turn_turn;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_turn_turn:
// //         if (!tick_wait(&last_stage_tick, 100))
// //             return false;

// //         turntable_turn_2(arrow_index);
// //         stage = stage_turn_turn_2;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_turn_turn_2:
// //         if (!tick_wait(&last_stage_tick, 100))
// //             return false;

// //         turntable_turn_3(arrow_index);
// //         stage = stage_turn_turn_3;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_turn_turn_3:
// //         if (!tick_wait(&last_stage_tick, 1000))
// //             return false;

// //         stage = stage_turn_idle;
// //         last_stage_tick = tick;
// //         return true;
// //     default:
// //         return false;
// //     }
// //     return false;
// // }

// // bool arrow_giver_init_impl()
// // {
// //     if (arrow_giver_state != INITING)
// //     {
// //         return false;
// //     }
// //     static enum { stage_init_idle = 0,
// //                   stage_init_pull,
// //                   stage_init_turn,
// //                   stage_init_inited } stage = stage_init_idle;
// //     static uint32_t last_stage_tick;
// //     switch (stage)
// //     {
// //     case stage_init_idle:

// //         claw_close();
// //         claw_pull();
// //         stage = stage_init_pull;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_init_pull:
// //         if (!tick_wait(&last_stage_tick, 1800))
// //             return false;
// //         turntable_turn(1);
// //         stage = stage_init_turn;
// //         last_stage_tick = tick;
// //         return false;
// //     case stage_init_turn:
// //         if (!tick_wait(&last_stage_tick, 4200))
// //             return false;
// //         stage = stage_init_inited;
// //         last_stage_tick = tick;
// //         return true;
// //     default:
// //         return false;
// //     }
// // }

// // void arrow_giver_push()
// // {
// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state != IDLE)
// //         return;
// //     if (cur_giver_turn_idx == 0)
// //     {
// //         return;
// //     }
// //     arrow_giver_push_impl();
// //     arrow_giver_state = PUSH;
// //     return;
// // }

// // void arrow_giver_pull()
// // {
// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state == IDLE)
// //     {
// //         return;
// //     }

// //     if (arrow_giver_state != PUSH_COMPLETE)
// //         return;
// //     arrow_giver_pull_impl();
// //     arrow_giver_state = PULL;
// //     return;
// // }

// // void arrow_giver_turn_clockwise()
// // {
// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state != IDLE)
// //     {
// //         return;
// //     }
// //     if (cur_giver_turn_idx == 0)
// //     {
// //         return;
// //     }
// //     arrow_giver_turn_impl(cur_giver_turn_idx - 1);
// //     cur_giver_turn_idx -= 1;
// //     arrow_giver_state = TURN;
// //     return;
// // }

// // void arrow_giver_turn_counterclockwise()
// // {
// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     if (arrow_giver_state != IDLE)
// //     {
// //         return;
// //     }
// //     if (cur_giver_turn_idx == 4)
// //     {
// //         return;
// //     }
// //     arrow_giver_turn_impl(cur_giver_turn_idx + 1);
// //     cur_giver_turn_idx += 1;
// //     arrow_giver_state = TURN;
// //     return;
// // }

// // void arrow_giver_update_tick()
// // {
// //     if (arrow_giver_state == UNINIT)
// //     {
// //         return;
// //     }
// //     tick += tick_step;

// //     switch (arrow_giver_state)
// //     {
// //     case INITING:
// //         if (arrow_giver_init_impl())
// //         {
// //             arrow_giver_state = IDLE;
// //         }
// //         return;
// //     case IDLE:
// //         return;
// //     case PUSH:
// //         if (arrow_giver_push_impl())
// //         {
// //             arrow_giver_state = PUSH_COMPLETE;
// //         }
// //         return;
// //     case PUSH_COMPLETE:
// //         return;
// //     case PULL:
// //         if (arrow_giver_pull_impl())
// //         {
// //             arrow_giver_state = IDLE;
// //         }
// //         return;
// //     case TURN:
// //         if (arrow_giver_turn_impl(cur_giver_turn_idx))
// //         {
// //             arrow_giver_state = IDLE;
// //         }
// //         return;
// //     default:
// //         return;
// //     }
// // }

// // arrow_giver_state_t arrow_giver_get_state()
// // {
// //     return arrow_giver_state;
// // }

// // void arrow_giver_init()
// // {
// //     arrow_giver_state = INITING;
// //     tick = 0;
// //     cur_giver_turn_idx = 0;
// // }

// // ////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

// // // #include "arrow_giver.h"
// // // #include "usart.h"
// // // #include "pwm.h"

// // // #define TURN_TABLE_ID "000"
// // // #define TURN_TABLE_SPEED "T1000"

// // // extern UART_HandleTypeDef hlpuart1;
// // // // extern TIM_HandleTypeDef htim8;

// // // static UART_HandleTypeDef *p_huart = &hlpuart1;
// // // // static TIM_HandleTypeDef *p_htim = &htim8;

// // // static volatile uint32_t tick = 0;
// // // static const uint32_t tick_step = 10; // 10ms tick step

// // // static arrow_giver_state_t arrow_giver_state = UNINIT;

// // // static void claw_push_state1()
// // // {
// // //     static const char *ctrlstr = "#001P2000T0400!";
// // //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // // }

// // // static void claw_push_state2()
// // // {
// // //     static const char *ctrlstr = "#001P0600T1000!";
// // //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // // }

// // // static void claw_pull()
// // // {
// // //     static const char *ctrlstr = "#001P2300T1000!";
// // //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // // }

// // // static void claw_open()
// // // {
// // //     // const uint16_t open_ccr = 170; //
// // //     PWM_Output_ByName("QUIVER_SERVO", 6.4f);
// // // }

// // // static void claw_close()
// // // {
// // //     // const uint16_t close_ccr = 150; // 中位
// // //     // PWM_Output_ByName("QUIVER_SERVO", 7.5f);
// // //     PWM_Output_ByName("QUIVER_SERVO", 5.4f);
// // // }

// // // static void claw_clip()
// // // {
// // //     // const uint16_t close_ccr = 143;
// // //     PWM_Output_ByName("QUIVER_SERVO", 4.8f);
// // // }

// // // static void turntable_turn(uint16_t arrow_index)
// // // {
// // //     static const char *ctrlstr_init = "#" TURN_TABLE_ID "P0730"
// // //                                       "T4000"
// // //                                       "!";
// // //     static const char *ctrlstr0 = "#" TURN_TABLE_ID "P0730"
// // //                                   "T0500"
// // //                                   "!";
// // //     static const char *ctrlstr1 = "#" TURN_TABLE_ID "P0750" TURN_TABLE_SPEED "!";
// // //     static const char *ctrlstr2 = "#" TURN_TABLE_ID "P1250" TURN_TABLE_SPEED "!";
// // //     static const char *ctrlstr3 = "#" TURN_TABLE_ID "P1750" TURN_TABLE_SPEED "!";
// // //     static const char *ctrlstr4 = "#" TURN_TABLE_ID "P2250" TURN_TABLE_SPEED "!";
// // //     const char *ctrlstr;

// // //     if (arrow_giver_state == UNINIT)
// // //     {
// // //         return;
// // //     }
// // //     if (arrow_giver_state == INITING)
// // //     {
// // //         HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr_init, 15, HAL_MAX_DELAY);
// // //         return;
// // //     }
// // //     switch (arrow_index)
// // //     {
// // //     case 0:
// // //         ctrlstr = ctrlstr0;
// // //         break;
// // //     case 1:
// // //         ctrlstr = ctrlstr1;
// // //         break;
// // //     case 2:
// // //         ctrlstr = ctrlstr2;
// // //         break;
// // //     case 3:
// // //         ctrlstr = ctrlstr3;
// // //         break;
// // //     case 4:
// // //         ctrlstr = ctrlstr4;
// // //         break;
// // //     default:
// // //         return;
// // //     }
// // //     HAL_UART_Transmit(p_huart, (uint8_t *)ctrlstr, 15, HAL_MAX_DELAY);
// // // }

// // // static bool tick_wait(uint32_t *p_tick, uint32_t waittime)
// // // {
// // //     return (*p_tick + waittime) <= tick;
// // // }

// // // static bool arrow_giver_push_impl()
// // // {
// // //     static enum {
// // //         stage_push_idle = 0,
// // //         stage_push_open,
// // //         stage_push_state1,
// // //         stage_push_close,
// // //         stage_push_state2
// // //     } stage = stage_push_idle;
// // //     static uint32_t last_stage_tick;
// // //     switch (stage)
// // //     {
// // //     case stage_push_idle:
// // //         claw_open();
// // //         stage = stage_push_open;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_push_open:
// // //         if (!tick_wait(&last_stage_tick, 200))
// // //             return false;

// // //         claw_push_state1();
// // //         stage = stage_push_state1;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_push_state1:
// // //         if (!tick_wait(&last_stage_tick, 400))
// // //             return false;

// // //         claw_clip();
// // //         stage = stage_push_close;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_push_close:
// // //         if (!tick_wait(&last_stage_tick, 300))
// // //             return false;

// // //         claw_push_state2();
// // //         stage = stage_push_state2;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_push_state2:
// // //         if (!tick_wait(&last_stage_tick, 1500))
// // //             return false;

// // //         stage = stage_push_idle;
// // //         last_stage_tick = tick;
// // //         return true;
// // //     default:
// // //         return false;
// // //     }
// // //     return false;
// // // }

// // // static bool arrow_giver_pull_impl()
// // // {
// // //     static enum {
// // //         stage_pull_idle = 0,
// // //         stage_pull_open,
// // //         stage_pull_pull,
// // //         stage_pull_close,
// // //     } stage = stage_pull_idle;
// // //     static uint32_t last_stage_tick;
// // //     switch (stage)
// // //     {
// // //     case stage_pull_idle:
// // //         claw_open();
// // //         stage = stage_pull_open;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_pull_open:
// // //         if (!tick_wait(&last_stage_tick, 300))
// // //             return false;

// // //         claw_pull();
// // //         stage = stage_pull_pull;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_pull_pull:
// // //         if (!tick_wait(&last_stage_tick, 1300))
// // //             return false;

// // //         claw_close();
// // //         stage = stage_pull_close;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_pull_close:
// // //         if (!tick_wait(&last_stage_tick, 300))
// // //             return false;

// // //         stage = stage_pull_idle;
// // //         last_stage_tick = tick;
// // //         return true;
// // //     default:
// // //         return false;
// // //     }
// // //     return false;
// // // }

// // // static uint16_t cur_giver_turn_idx = 0;

// // // static bool arrow_giver_turn_impl(uint16_t arrow_index)
// // // {
// // //     static enum { stage_turn_idle = 0,
// // //                   stage_turn_setturn,
// // //                   stage_turn_turn } stage = stage_turn_idle;

// // //     static uint32_t last_stage_tick;

// // //     switch (stage)
// // //     {
// // //     case stage_turn_idle:
// // //         if (cur_giver_turn_idx == arrow_index)
// // //         {
// // //             return true;
// // //         }
// // //         stage = stage_turn_setturn;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_turn_setturn:
// // //         turntable_turn(arrow_index);
// // //         stage = stage_turn_turn;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_turn_turn:
// // //         if (!tick_wait(&last_stage_tick, 1200))
// // //             return false;

// // //         stage = stage_turn_idle;
// // //         last_stage_tick = tick;
// // //         return true;
// // //     default:
// // //         return false;
// // //     }
// // //     return false;
// // // }

// // // bool arrow_giver_init_impl()
// // // {
// // //     if (arrow_giver_state != INITING)
// // //     {
// // //         return false;
// // //     }
// // //     static enum { stage_init_idle = 0,
// // //                   stage_init_pull,
// // //                   stage_init_turn,
// // //                   stage_init_inited } stage = stage_init_idle;
// // //     static uint32_t last_stage_tick;
// // //     switch (stage)
// // //     {
// // //     case stage_init_idle:

// // //         claw_close();
// // //         claw_pull();
// // //         stage = stage_init_pull;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_init_pull:
// // //         if (!tick_wait(&last_stage_tick, 1800))
// // //             return false;
// // //         turntable_turn(1);
// // //         stage = stage_init_turn;
// // //         last_stage_tick = tick;
// // //         return false;
// // //     case stage_init_turn:
// // //         if (!tick_wait(&last_stage_tick, 4200))
// // //             return false;
// // //         stage = stage_init_inited;
// // //         last_stage_tick = tick;
// // //         return true;
// // //     default:
// // //         return false;
// // //     }
// // // }

// // // void arrow_giver_push()
// // // {
// // //     if (arrow_giver_state == UNINIT)
// // //     {
// // //         return;
// // //     }
// // //     if (arrow_giver_state != IDLE)
// // //         return;
// // //     if(cur_giver_turn_idx == 0)
// // //     {
// // //         return;
// // //     }
// // //     arrow_giver_push_impl();
// // //     arrow_giver_state = PUSH;
// // //     return;
// // // }

// // // void arrow_giver_pull()
// // // {
// // //     if (arrow_giver_state == UNINIT)
// // //     {
// // //         return;
// // //     }
// // //     if (arrow_giver_state == IDLE)
// // //     {
// // //         return;
// // //     }

// // //     if (arrow_giver_state != PUSH_COMPLETE)
// // //         return;
// // //     arrow_giver_pull_impl();
// // //     arrow_giver_state = PULL;
// // //     return;
// // // }

// // // void arrow_giver_turn_clockwise()
// // // {
// // //     if (arrow_giver_state == UNINIT)
// // //     {
// // //         return;
// // //     }
// // //     if (arrow_giver_state != IDLE)
// // //     {
// // //         return;
// // //     }
// // //     if (cur_giver_turn_idx == 0)
// // //     {
// // //         return;
// // //     }
// // //     arrow_giver_turn_impl(cur_giver_turn_idx - 1);
// // //     cur_giver_turn_idx -= 1;
// // //     arrow_giver_state = TURN;
// // //     return;
// // // }

// // // void arrow_giver_turn_counterclockwise()
// // // {
// // //     if (arrow_giver_state == UNINIT)
// // //     {
// // //         return;
// // //     }
// // //     if (arrow_giver_state != IDLE)
// // //     {
// // //         return;
// // //     }
// // //     if (cur_giver_turn_idx == 4)
// // //     {
// // //         return;
// // //     }
// // //     arrow_giver_turn_impl(cur_giver_turn_idx + 1);
// // //     cur_giver_turn_idx += 1;
// // //     arrow_giver_state = TURN;
// // //     return;
// // // }

// // // void arrow_giver_update_tick()
// // // {
// // //     if (arrow_giver_state == UNINIT)
// // //     {
// // //         return;
// // //     }
// // //     tick += tick_step;

// // //     switch (arrow_giver_state)
// // //     {
// // //     case INITING:
// // //         if (arrow_giver_init_impl())
// // //         {
// // //             arrow_giver_state = IDLE;
// // //         }
// // //         return;
// // //     case IDLE:
// // //         return;
// // //     case PUSH:
// // //         if (arrow_giver_push_impl())
// // //         {
// // //             arrow_giver_state = PUSH_COMPLETE;
// // //         }
// // //         return;
// // //     case PUSH_COMPLETE:
// // //         return;
// // //     case PULL:
// // //         if (arrow_giver_pull_impl())
// // //         {
// // //             arrow_giver_state = IDLE;
// // //         }
// // //         return;
// // //     case TURN:
// // //         if (arrow_giver_turn_impl(cur_giver_turn_idx))
// // //         {
// // //             arrow_giver_state = IDLE;
// // //         }
// // //         return;
// // //     default:
// // //         return;
// // //     }
// // // }

// // // arrow_giver_state_t arrow_giver_get_state()
// // // {
// // //     return arrow_giver_state;
// // // }

// // // void arrow_giver_init()
// // // {
// // //     arrow_giver_state = INITING;
// // //     tick = 0;
// // //     cur_giver_turn_idx = 0;
// // // }
