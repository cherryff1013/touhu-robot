#include "usart.h"
#include "main.h"
#include <ctype.h>
#include <string.h>
#include "pid.h"
#include "system.h"

UART_HandleTypeDef hlpuart1;
UART_HandleTypeDef huart1;
UART_HandleTypeDef huart4;

uint8_t rx_data_servo = 0;
char rx_buffer_servo[30] = {0};
uint8_t rx_pointer_servo = 0;
char data_servo[30];

void uart_rx_proc_servo(void)
{
  if (strlen((char *)rx_buffer_servo) == 0)
    return;

  // char *command = NULL;

  char *equal_sign = strchr(rx_buffer_servo, '=');
  if (equal_sign)
  {
    *equal_sign = '\0';
    // command = trim(rx_buffer);
  }
  else
  {
    // command = trim(rx_buffer);
  }

  memset(rx_buffer_servo, 0, sizeof(rx_buffer_servo));
}

uint8_t rx_data = 0;
char rx_buffer[30] = {0};
uint8_t rx_pointer = 0;
char data[30];
uint8_t send_flag = 0;
uint8_t send_add_point=0;

void uart_rx_proc(void)
{
  if (strlen((char *)rx_buffer) == 0)
    return;

  // char *command = NULL;

  char *equal_sign = strchr(rx_buffer, '=');
  if (equal_sign)
  {
    *equal_sign = '\0';
    // command = trim(rx_buffer);
  }
  else
  {
    // command = trim(rx_buffer);
  }


  send_add_point = 1;
  memset(rx_buffer, 0, sizeof(rx_buffer));
}

// void uart_rx_proc(void)
// {
//   if (rx_pointer != 0)
//   {
//     uint8_t temp = rx_pointer;
//     HAL_Delay(1);
//     if (temp == rx_pointer)
//     {
//       //      // 给 rx_buffer 添加字符串终止符（防止未终止导致 strcmp 错误）
//       //      rx_buffer[rx_pointer] = '\0';

//       //      // 去除结尾的 '\n' 或 '\r'
//       //      size_t len = strlen((char *)rx_buffer);
//       //      if (len > 0 && (rx_buffer[len - 1] == '\n' || rx_buffer[len - 1] == '\r'))
//       //      {
//       //        rx_buffer[len - 1] = '\0';
//       //        len--;
//       //      }
//       //      if (len > 0 && (rx_buffer[len - 1] == '\r')) // 兼容 "\r\n"
//       //      {
//       //        rx_buffer[len - 1] = '\0';
//       //      }

//       // 比较命令
//       // if (strcmp((char *)rx_buffer, "MOVE") == 0)
//       // {
//       // 	move_flag = 1;
//       // }
//       add_point();
//       // 清空
//       rx_pointer = 0;
//       memset(rx_buffer, 0, sizeof(rx_buffer));
//     }
//   }
// }

void add_point(void)
{
	if(send_add_point==0)
	{
		return;
	}
  if (is_add_robot == 1)
  {
    robot_add_point();
    is_add_robot = 0;
  }
  else if (is_add_robot == 0)
  {
    people_add_point();
    // is_add_robot = 1;
  }
  send_add_point = 0;
}

void robot_add_point(void)
{
  HAL_UART_Transmit(&huart4, (uint8_t *)"ADD_ROBOT\n", strlen("ADD_ROBOT\n"), 50);
  VIRT_UART_Transmit(&huart0, (uint8_t *)"ADD_ROBOT\n", strlen("ADD_ROBOT\n"));
}

void people_add_point(void)
{
  HAL_UART_Transmit(&huart4, (uint8_t *)"ADD_PEOPLE\n", strlen("ADD_PEOPLE\n"), 50);
  VIRT_UART_Transmit(&huart0, (uint8_t *)"ADD_PEOPLE\n", strlen("ADD_PEOPLE\n"));
}

// 去除字符串前后空白字符
char *trim(char *str)
{
  if (str == NULL)
    return NULL;

  // 去前空格
  while (isspace((unsigned char)*str))
    str++;

  // 如果全是空格
  if (*str == '\0')
    return str;

  // 去后空格
  char *end = str + strlen(str) - 1;
  while (end > str && isspace((unsigned char)*end))
    end--;
  *(end + 1) = '\0';

  return str;
}

void MX_USART1_UART_Init(void)
{
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_USART1_ID))
  {
    Error_Handler();
  }
  /* Acquire GPIOG14 using Resource manager */
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(14)))
  {
    Error_Handler();
  }
  /* Acquire GPIOG15 using Resource manager */
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(15)))
  {
    Error_Handler();
  }
  if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(96)))
  {
    __HAL_RCC_GPIOG_CLK_ENABLE();
  }
  /* USER CODE END USART1_Init 1 */
  huart1.Instance = USART1;
  huart1.Init.BaudRate = 115200;
  huart1.Init.WordLength = UART_WORDLENGTH_8B;
  huart1.Init.StopBits = UART_STOPBITS_1;
  huart1.Init.Parity = UART_PARITY_NONE;
  huart1.Init.Mode = UART_MODE_TX_RX;
  huart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart1.Init.OverSampling = UART_OVERSAMPLING_16; //
  huart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_AUTOBAUDRATE_INIT;
  huart1.AdvancedInit.AutoBaudRateEnable = UART_ADVFEATURE_AUTOBAUDRATE_ENABLE;
  huart1.AdvancedInit.AutoBaudRateMode = UART_ADVFEATURE_AUTOBAUDRATE_ONSTARTBIT;
  if (HAL_UART_Init(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart1) != HAL_OK)
  {
    Error_Handler();
  }
}

void MX_UART4_Init(void)
{
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_UART4_ID))
  {
    Error_Handler();
  }
  if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(96)))
  {
    __HAL_RCC_GPIOB_CLK_ENABLE();
  }
  /* Acquire GPIOB6 using Resource manager */
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(6)))
  {
    Error_Handler();
  }
  /* Acquire GPIOB7 using Resource manager */
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(7)))
  {
    Error_Handler();
  }

  huart4.Instance = UART4;
  huart4.Init.BaudRate = 115200;
  huart4.Init.WordLength = UART_WORDLENGTH_8B;
  huart4.Init.StopBits = UART_STOPBITS_1;
  huart4.Init.Parity = UART_PARITY_NONE;
  huart4.Init.Mode = UART_MODE_TX_RX;
  huart4.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart4.Init.OverSampling = UART_OVERSAMPLING_16;
  huart4.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart4.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart4.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart4, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart4, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart4) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN UART4_Init 2 */

  /* USER CODE END UART4_Init 2 */
}

void MX_USART1_UART_DeInit(void)
{
  /* Deinitialize the TIM peripheral */
  HAL_UART_DeInit(&huart1);
  /* Release GPIOG1 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(14));
  /* Release GPIOG2 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(15));
  /* Release TIM5 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_USART1_ID);
  ResMgr_Release(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(96));
}

void MX_UART4_DeInit(void)
{
  /* Deinitialize the TIM peripheral */
  HAL_UART_DeInit(&huart4);
  /* Release GPIOB6 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(6));
  /* Release GPIOB7 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(7));
  /* Release TIM5 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_UART4_ID);
  ResMgr_Release(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(91));
}

void MX_LPUART1_UART_Init(void)
{
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_LPUART1_ID))
  {
    Error_Handler();
  }
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOZ, RESMGR_GPIO_PIN(4)))
  {
    Error_Handler();
  }
  if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOZ, RESMGR_GPIO_PIN(9)))
  {
    Error_Handler();
  }
  if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(101)))
  {
    __HAL_RCC_GPIOG_CLK_ENABLE();
  }
  hlpuart1.Instance = LPUART1;
  hlpuart1.Init.BaudRate = 115200;
  hlpuart1.Init.WordLength = UART_WORDLENGTH_8B;
  hlpuart1.Init.StopBits = UART_STOPBITS_1;
  hlpuart1.Init.Parity = UART_PARITY_NONE;
  hlpuart1.Init.Mode = UART_MODE_TX_RX;
  hlpuart1.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  hlpuart1.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  hlpuart1.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  hlpuart1.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&hlpuart1, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&hlpuart1, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&hlpuart1) != HAL_OK)
  {
    Error_Handler();
  }
}
void MX_LPUART1_UART_DeInit(void)
{
  HAL_UART_DeInit(&hlpuart1);
  /* Release GPIOG1 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOZ, RESMGR_GPIO_PIN(4));
  /* Release GPIOG2 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOZ, RESMGR_GPIO_PIN(9));
  /* Release TIM5 using Resource manager */
  ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_LPUART1_ID);
  ResMgr_Release(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(101));
}
