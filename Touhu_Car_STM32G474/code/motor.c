#include "motor.h"
#include "stm32g4xx_hal.h"
#include "tim.h"
#include "pid.h"
#include "encoder.h"

int distance = 7250;
int speed_left_top = 50, speed_right_top = 50,
    speed_left_bottom = 50, speed_right_bottom = 50;

// int speed_left_top = 0, speed_right_top = 0,
//     speed_left_bottom = 0, speed_right_bottom = 0;
int dir_right_left = 1; // 1:右，-1:左

void move_right_left(void)
{
    if (encoder_total_left_top > distance)
    {
        dir_right_left = -1;
    }
    else if (encoder_total_left_top < -distance)
    {
        dir_right_left = 1;
    }
    if (dir_right_left == 1)
    {
        speed_left_top = 50;
        speed_right_top = -50;
        speed_left_bottom = -50;
        speed_right_bottom = 50;
    }
    else
    {
        speed_left_top = -50;
        speed_right_top = 50;
        speed_left_bottom = 50;
        speed_right_bottom = -50;
    }
}

int dir_top_bottom = 1; // 1:前进，-1:后退

void move_top_bottom(void)
{
    if (encoder_total_left_top > distance)
    {
        dir_top_bottom = -1;
    }
    else if (encoder_total_left_top < -distance)
    {
        dir_top_bottom = 1;
    }
    if (dir_top_bottom == 1)
    {
        speed_left_top = 50;
        speed_right_top = 50;
        speed_left_bottom = 50;
        speed_right_bottom = 50;
    }
    else
    {
        speed_left_top = -50;
        speed_right_top = -50;
        speed_left_bottom = -50;
        speed_right_bottom = -50;
    }
}

void move_stop(void)
{
    dir_top_bottom = 1; // 重置方向
    dir_right_left = 1; // 重置方向
    encoder_total_left_top = 0;
    encoder_total_right_top = 0;
    encoder_total_left_bottom = 0;
    encoder_total_right_bottom = 0;
    speed_left_top = 0;
    speed_right_top = 0;
    speed_left_bottom = 0;
    speed_right_bottom = 0;
}

void motor_pid(void)
{
    Incremental_PID_Calc(&left_top_pid, speed_left_top, encoder_left_top);
    Incremental_PID_Calc(&right_top_pid, speed_right_top, encoder_right_top);
    Incremental_PID_Calc(&left_bottom_pid, speed_left_bottom, encoder_left_bottom);
    Incremental_PID_Calc(&right_bottom_pid, speed_right_bottom, encoder_right_bottom);

    motor_set_pwm(left_top_pid.output, right_top_pid.output, left_bottom_pid.output, right_bottom_pid.output);
}

void motor_set_pwm(float pwm_left_top, float pwm_right_top, float pwm_left_bottom, float pwm_right_bottom)
{
    if (pwm_right_top >= 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_SET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_1, pwm_right_top);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_10, GPIO_PIN_RESET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_1, -pwm_right_top);
    }

    if (pwm_left_top >= 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_SET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_2, pwm_left_top);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_11, GPIO_PIN_RESET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_2, -pwm_left_top);
    }

    if (pwm_left_bottom >= 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_SET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_3, pwm_left_bottom);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_12, GPIO_PIN_RESET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_3, -pwm_left_bottom);
    }

    if (pwm_right_bottom >= 0)
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_SET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_4, pwm_right_bottom);
    }
    else
    {
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_13, GPIO_PIN_RESET);
        __HAL_TIM_SetCompare(&htim8, TIM_CHANNEL_4, -pwm_right_bottom);
    }
}
