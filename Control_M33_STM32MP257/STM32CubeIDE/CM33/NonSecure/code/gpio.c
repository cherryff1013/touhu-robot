/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file    gpio.c
 * @brief   This file provides code for the configuration
 *          of all used GPIO pins.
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

/* Includes ------------------------------------------------------------------*/
#include "gpio.h"
#include "pid.h"

static key_struct key_list[KEY_NUMBER];				  // 按键列表
// static gpio_pin_enum key_pins[KEY_NUMBER] = KEY_PINS; // 按键对应引脚
static uint8_t timer = 0;								  // 按键扫描间隔

/**
 * @brief 按键状态检测
 *
 */
void key_handler(void)
{
	// 遍历按键列表
	for (uint8_t i = 0; i < KEY_NUMBER; i++)
	{
		key_list[i].last_value = key_list[i].value; // 存储当前按键状态

		// 更新按键状态
		key_list[i].value = !HAL_GPIO_ReadPin(GPIOZ, (uint16_t)(GPIO_PIN_2)); // 获取当前按键状态（翻转，因为低电平表示按下）

		// 按键松开时，长按计时清零
		if (!key_list[i].value && key_list[i].state != DITHER && key_list[i].state != HOLD)
		{
			key_list[i].hold_time = 0;
		}

		// 按键持续按下时，长按计时累加
		if (key_list[i].value && key_list[i].last_value)
		{
			key_list[i].hold_time += timer;
		}

		// 当按键处于 PRE_CLICK 或 IN_CLICK 状态时，间隔计时累加
		if (key_list[i].state == PRE_CLICK || key_list[i].state == IN_CLICK)
		{
			key_list[i].interval_time += timer;
		}
		else
		{
			key_list[i].interval_time = 0;
		}

		// 按键状态机
		switch (key_list[i].state)
		{
		case RELEASE:
			// 按键触发未被处理时拒绝新一次的输入
			if (key_list[i].is_press || key_list[i].is_hold || key_list[i].is_multi)
			{
				break;
			}

			// 如果此时按钮仍处于按下状态，则进入 DITHER 状态
			if (key_list[i].value)
			{
				key_list[i].state = DITHER;
			}

			break;
		case DITHER:
			// 如果按键持续时间超过阈值，进入 HOLD 状态
			if (key_list[i].hold_time > HOLD_THRESHOLD)
			{
				key_list[i].state = HOLD;
			}

			// 如果按键释放且按下时间大于 PRESS_THRESHOLD 且小于 HOLD_THRESHOLD，则进入 PRE_CLICK 状态并增加点击次数
			if (!key_list[i].value)
			{
				if (key_list[i].hold_time > PRESS_THRESHOLD && key_list[i].hold_time < HOLD_THRESHOLD)
				{
					key_list[i].state = PRE_CLICK;
					key_list[i].click_count++;
				}
				else
				{
					key_list[i].state = RELEASE;
				}
			}

			break;
		case PRE_CLICK:
			// 如果按键间隔时间小于阈值且按键按下时间大于 PRESS_THRESHOLD，则进入 MULTI 状态并增加点击次数
			if (key_list[i].interval_time < INTERVAL_THRESHOLD)
			{
				if (key_list[i].hold_time > PRESS_THRESHOLD)
				{
					key_list[i].state = MULTI;
					key_list[i].click_count++;
				}
				break;
			}

			// 否则，进入 PRESS 状态
			key_list[i].state = PRESS;
			break;
		case IN_CLICK:
			// 如果按键间隔时间小于阈值且按键按下时间大于 PRESS_THRESHOLD，则进入 MULTI 状态并增加点击次数
			if (key_list[i].interval_time < INTERVAL_THRESHOLD)
			{
				if (key_list[i].hold_time > PRESS_THRESHOLD)
				{
					key_list[i].state = MULTI;
					key_list[i].click_count++;
				}
			}
			else
			{
				// 如果按键间隔时间超过阈值，设置 is_multi 为真，并返回 RELEASE 状态
				key_list[i].is_multi = TRUE;
				key_list[i].state = RELEASE;
			}

			break;
		case PRESS:
			// 设置 is_press 为真
			key_list[i].is_press = TRUE;

			// 如果按键释放，进入 RELEASE 状态
			if (!key_list[i].value)
			{
				key_list[i].state = RELEASE;
			}

			break;
		case HOLD:
			// 当按键释放时，设置 is_hold 为真，并返回 RELEASE 状态
			if (!key_list[i].value)
			{
				key_list[i].is_hold = TRUE;
				key_list[i].state = RELEASE;
			}

			break;
		case MULTI:
			// 如果按键释放，进入 IN_CLICK 状态
			if (!key_list[i].value)
			{
				key_list[i].state = IN_CLICK;
			}

			break;
		}
	}
}

/**
 * @brief 按键执行动作
 *        使用时根据需要自行修改
 *
 */
void key_action(void)
{
	for (uint8_t i = 0; i < KEY_NUMBER; i++)
	{
		if (key_list[i].is_press) // 按键短按对应动作
		{
			switch (i)
			{
			case 0:
				is_auto = 0;
				is_add_robot = 1;			  // 机器投
				touhu_pk_state = TOUHU_START; // 设置投壶状态为开始
				break;
			case 1:
				break;
			case 2:
				break;
			case 3:
				break;
			default:
				break;
			}
			// 清除按键状态
			key_list[i].is_press = FALSE;
		}

		if (key_list[i].is_hold) // 按键长按对应动作
		{
			switch (i)
			{
			case 0:
				break;
			case 1:
				break;
			case 2:
				break;
			case 3:
				break;
			default:
				break;
			}
			// 清除按键状态
			key_list[i].is_hold = FALSE;
		}

		if (key_list[i].is_multi) // 按键双击对应动作
		{
			switch (i)
			{
			case 0:
				break;
			case 1:
				break;
			case 2:
				break;
			case 3:
				break;
			default:
				break;
			}
			// 清除按键状态
			key_list[i].is_multi = FALSE;
			key_list[i].click_count = 0;
		}
	}
}

/**
 * @brief 按键列表初始化
 *
 * @param pit_timer 按键扫描对应的 PIT 定时器周期
 */
void key_list_init(uint8_t pit_timer)
{
	timer = pit_timer;

	for (uint8_t i = 0; i < KEY_NUMBER; i++)
	{
		// 初始化按键结构体
		key_list[i].value = 0;
		key_list[i].last_value = 0;
		key_list[i].hold_time = 0;
		key_list[i].interval_time = 0;
		key_list[i].click_count = 0;
		key_list[i].state = RELEASE;
		key_list[i].is_press = FALSE;
		key_list[i].is_hold = FALSE;
		key_list[i].is_multi = FALSE;

		// // 初始化按键对应的 GPIO
		// gpio_init(key_pins[i], GPI, 0, GPI_PULL_UP);
	}
}

void MX_GPIO_Init(void)
{
	GPIO_InitTypeDef GPIO_InitStruct;

	if (!(ATK_GPIO_IS_CLK_ENABLED()))
	{
		if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, ATK_GPIO_RIF_RCC_RESOURCE))
		{
			ATK_GPIO_CLK_ENABLE();
		}
	}
	if (!IS_DEVELOPER_BOOT_MODE())
	{
		if ((ResMgr_Request(ATK_GPIO_RIF_RES_TYP_GPIO, ATK_GPIO_RIF_RES_NUM_GPIO) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
	}
	// LED
	GPIO_InitStruct.Pin = ATK_PIN;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_VERY_HIGH;
	HAL_GPIO_Init(ATK_GPIO_PORT, &GPIO_InitStruct);
	HAL_GPIO_WritePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN, GPIO_PIN_RESET);

	if (!(__HAL_RCC_GPIOB_IS_CLK_ENABLED()))
	{
		if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(91)))
		{
			__HAL_RCC_GPIOB_CLK_ENABLE();
		}
	}
	if (!IS_DEVELOPER_BOOT_MODE())
	{
		if ((ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(1)) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
		if ((ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(2)) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
	}

	// IIC
	GPIO_InitStruct.Pin = GPIO_PIN_1 | GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_HIGH;
	HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
	// HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_1 | GPIO_PIN_2), GPIO_PIN_RESET);
	// HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_1), GPIO_PIN_SET);
	// HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_2), GPIO_PIN_RESET);
	if (!(__HAL_RCC_GPIOZ_IS_CLK_ENABLED()))
	{
		if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(101)))
		{
			__HAL_RCC_GPIOZ_CLK_ENABLE();
		}
	}
	if (!IS_DEVELOPER_BOOT_MODE())
	{
		if ((ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOZ, RESMGR_GPIO_PIN(2)) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
	}

	// button
	/*Configure GPIO pin : PZ2 */
	GPIO_InitStruct.Pin = GPIO_PIN_2;
	GPIO_InitStruct.Mode = GPIO_MODE_INPUT;
	GPIO_InitStruct.Pull = GPIO_PULLUP;
	HAL_GPIO_Init(GPIOZ, &GPIO_InitStruct);
}

void MX_GPIO_DeInit(void)
{
	GPIO_InitTypeDef gpio_init_structure;
	gpio_init_structure.Pin = GPIO_PIN_1 | GPIO_PIN_2;
	HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_1), GPIO_PIN_SET);
	HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_2), GPIO_PIN_RESET);
	HAL_GPIO_DeInit(GPIOB, gpio_init_structure.Pin);

	gpio_init_structure.Pin = GPIO_PIN_2;
	HAL_GPIO_DeInit(GPIOZ, gpio_init_structure.Pin);

	gpio_init_structure.Pin = ATK_PIN;
	HAL_GPIO_WritePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN, GPIO_PIN_RESET);
	HAL_GPIO_DeInit(ATK_GPIO_PORT, gpio_init_structure.Pin);

	if (!IS_DEVELOPER_BOOT_MODE())
	{
		if ((ResMgr_Release(ATK_GPIO_RIF_RES_TYP_GPIO, ATK_GPIO_RIF_RES_NUM_GPIO) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
		if ((ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(1)) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
		if ((ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(2)) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
		if ((ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOZ, RESMGR_GPIO_PIN(2)) != RESMGR_STATUS_ACCESS_OK))
		{
			/* DISPLAY ERROR */
		}
	}
}

typedef enum
{
	OFF = 0,
	ON = 1,
} LED_Flag;

LED_Flag switchState;

void turn_on_led(void)
{
	char *result = "\r\nOpen LED";

	HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_1 | GPIO_PIN_2), GPIO_PIN_RESET);

	/* copy received msg in a variable to sent it back to master processor in main infinite loop*/
	VirtUart0ChannelRxSize = strlen(result) < MAX_BUFFER_SIZE ? strlen(result) : MAX_BUFFER_SIZE - 1;
	memcpy(VirtUart0ChannelBuffRx, result, VirtUart0ChannelRxSize);
	VirtUart0RxMsg = SET;

	switchState = ON;
}

void turn_off_led(void)
{
	char *result = "\r\nClose LED";
	HAL_GPIO_WritePin(GPIOB, (uint16_t)(GPIO_PIN_1 | GPIO_PIN_2), GPIO_PIN_SET);
	/* copy received msg in a variable to sent it back to master processor in main infinite loop*/
	VirtUart0ChannelRxSize = strlen(result) < MAX_BUFFER_SIZE ? strlen(result) : MAX_BUFFER_SIZE - 1;
	memcpy(VirtUart0ChannelBuffRx, result, VirtUart0ChannelRxSize);
	VirtUart0RxMsg = SET;

	switchState = OFF;
}
