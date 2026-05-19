/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    gpio.h
 * @brief   This file contains all the function prototypes for
 *          the gpio.c file
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2025 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */
/* USER CODE END Header */
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __INTERRUPT_H__
#define __INTERRUPT_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

    typedef struct
    {
        float chassis_duty;       // 底盘占空比
        float chassis_speed;      // 底盘速度
        int error;                // 误差
        int error_threshold;      // 积分误差阈值
        int hu_x;                 // 投壶装置的x轴位置
        int hu_y;                 // 投壶装置y轴位置
        float hu_distance;        // 投壶装置的距离
        float release_angle;      // 释放角度
        float release_duty;       // 释放占空比
        float clip_duty;          // 夹紧占空比
        float slip_duty;          // 滑动占空比
        uint8_t ready_to_release; // 是否准备释放
    } servo_t;

    void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart);
    void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim);
    void release_judge();

    extern servo_t servo; // 舵机结构体

#ifdef __cplusplus
}
#endif
#endif /*__INTERRUPT_H__ */
