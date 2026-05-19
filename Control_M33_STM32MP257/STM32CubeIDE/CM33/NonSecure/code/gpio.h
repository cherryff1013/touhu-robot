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
#ifndef __GPIO_H__
#define __GPIO_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

#define KEY_NUMBER 1 // 按键数目
#define KEY_PINS \
  {              \
      C31, C27, C26, C4} // 按键对应引脚

#define PRESS_THRESHOLD 10     // 按键消抖阈值
#define HOLD_THRESHOLD 1000     // 按键长按阈值
#define INTERVAL_THRESHOLD 150 // 按键连按阈值

  //========================按键结构体参数========================//
  typedef struct
  {
    uint8_t value, last_value;         // 按键当前值 / 上一次值
    uint32_t hold_time, interval_time; // 按键长按时间 / 按键连按时间
    uint32_t click_count;              // 按键连按次数

    enum
    {
      RELEASE,   // 按键释放
      DITHER,    // 按键抖动
      PRE_CLICK, // 预双击键
      IN_CLICK,  // 已双击键
      PRESS,     // 按键按下
      HOLD,      // 按键长按
      MULTI,     // 按键连按
    } state;     // 按键状态

    bool is_press; // 按键是否按下
    bool is_hold;  // 按键是否长按
    bool is_multi; // 按键是否连按
  } key_struct;
  //========================按键结构体参数========================//

  //========================按键基础函数========================//
  void key_handler(void);
  void key_action(void);
  void key_list_init(uint8_t pit_timer);
  //========================按键基础函数========================//

  void MX_GPIO_Init(void);
  void MX_GPIO_DeInit(void);
  void turn_off_led(void);
  void turn_on_led(void);
#ifdef __cplusplus
}
#endif
#endif /*__ GPIO_H__ */
