/**
 ******************************************************************************
 * @file    main.h
 * @author  MCD Application Team
 * @brief   Header for main.c file
 ******************************************************************************
 * @attention
 *
 * Copyright (c) 2021 STMicroelectronics.
 * All rights reserved.
 *
 * This software is licensed under terms that can be found in the LICENSE file
 * in the root directory of this software component.
 * If no LICENSE file comes with this software, it is provided AS-IS.
 *
 ******************************************************************************
 */

/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __MAIN_H
#define __MAIN_H

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include <stdio.h>
#include "stm32mp2xx_hal.h"
#include "stm32mp257f_eval.h"
#include "openamp.h"
#include "openamp_log.h"
#include "res_mgr.h"
#include <stdint.h>
#include <stdbool.h>

  /* Exported variables --------------------------------------------------------*/
  /* Exported functions ------------------------------------------------------- */
  /* Private defines -----------------------------------------------------------*/
/* Exported types ------------------------------------------------------------*/
/* Exported constants --------------------------------------------------------*/
#define DEFAULT_IRQ_PRIO 1U
/* Exported macro ------------------------------------------------------------*/
#if defined(NO_PRINTF)
#define loc_printf(...)
#else
#define loc_printf(mess, ...) printf(mess, ##__VA_ARGS__)
#endif
  /* ########################## Assert Selection ############################## */
  /**
   * @brief Uncomment the line below to expanse the "assert_param" macro in the
   *        HAL drivers code
   */
  /* #define USE_FULL_ASSERT    1U */

  /* USER CODE BEGIN Private defines */

#define MAX_BUFFER_SIZE RPMSG_BUFFER_SIZE
  extern __IO FlagStatus VirtUart0TxMsg;
  extern __IO FlagStatus VirtUart0RxMsg;
  extern uint8_t VirtUart0ChannelBuffTx[MAX_BUFFER_SIZE];
  extern uint8_t VirtUart0ChannelBuffRx[MAX_BUFFER_SIZE];
  extern uint16_t VirtUart0ChannelTxSize;
  extern uint16_t VirtUart0ChannelRxSize;
  void Error_Handler(void);

  /* USER CODE END Private defines */

#ifdef __cplusplus
}
#endif

#endif /* __MAIN_H */
