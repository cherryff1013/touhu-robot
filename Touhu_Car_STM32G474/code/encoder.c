#include "encoder.h"
#include "stm32g4xx_hal.h"
#include "tim.h"

int encoder_left_top = 0, encoder_right_top = 0,
    encoder_left_bottom = 0, encoder_right_bottom = 0;
int encoder_total_left_top = 0, encoder_total_right_top = 0,
    encoder_total_left_bottom = 0, encoder_total_right_bottom = 0;

void encoder_get_clear(void)
{
    encoder_left_top = (int)(__HAL_TIM_GET_COUNTER(&htim2)); // 左前
    TIM2->CNT = 0;
    encoder_total_left_top += encoder_left_top;
    encoder_right_top = (short)(__HAL_TIM_GET_COUNTER(&htim3)); // 右前
    TIM3->CNT = 0;
    encoder_total_right_top += encoder_right_top;
    encoder_left_bottom = (short)(__HAL_TIM_GET_COUNTER(&htim4)); // 左后
    TIM4->CNT = 0;
    encoder_total_left_bottom += encoder_left_bottom;
    encoder_right_bottom = (int)(__HAL_TIM_GET_COUNTER(&htim5)); // 右后
    TIM5->CNT = 0;
    encoder_total_right_bottom += encoder_right_bottom;
}
