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
#ifndef __FOC_CRC_H__
#define __FOC_CRC_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

    uint16_t usMBCRC16(uint8_t *pucFrame, uint16_t usLen);
    void write_one_register(uint16_t reg_address, uint16_t value);
    void write_two_register(uint16_t start_address, uint32_t value);

    // 无刷电机
    typedef struct
    {
        int max_speed; // 最大速度
        int speed; // 速度
        uint16_t heart_value; // 心跳值
        uint8_t set_pos_0_yes; // 是否设置了位置0
        uint8_t back_to_start;
        // int flag_set_position_0;
        // int flag_set_speed;
        // int flag_set_absolute_position;
        // int position;
        // int flag_set_handbrake;
        // int start_pos;
        // int end_pos;
        // int flag_start;
        // int flag_end;
    } motor_t;

    typedef struct
    {
        bool heart_beat; // 心跳
    } flag_t;

    extern motor_t motor;
    extern flag_t flag;

    void process_send_tasks(void);
    void sent_heart_beat(void);
    void set_speed(int speed);
    void set_now_position_0(void);
    void set_motor_start_position(int position);
    void set_motor_end_position(int position);
    void touhu(void);
#ifdef __cplusplus
}
#endif
#endif /*__FOC_CRC_H__ */
