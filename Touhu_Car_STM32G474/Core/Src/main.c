/* USER CODE BEGIN Header */
/**
 ******************************************************************************
 * @file           : main.c
 * @brief          : Main program body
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
#include "main.h"
#include "i2c.h"
#include "tim.h"
#include "usart.h"
#include "gpio.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include <string.h>

#include "button/button.h"
#include "menu_nest/menu.h"
#include "menu_nest_tiny/item_auto_variable.h"
#include "menu_nest_tiny/item_cstr.h"
#include "menu_nest_tiny/item_page_entrance.h"
#include "menu_nest_tiny/item_static_variable.h"
#include "menu_nest_tiny/page_base.h"
#include "menu_nest_tiny/page_hibernate.h"
#include "ssd1306/ssd1306.h"
#include "ssd1306/ssd1306_fonts.h"
#include "ssd1306/ssd1306_tests.h"
#include "encoder.h"
#include "pid.h"
#include "motor.h"
#include "nine_grid.h"
#include "arrow_counter.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
void SystemClock_Config(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

void menu_init()
{
  MN_page *p_main_page = create_base_page("mainPage");
  MN_menu_init(p_main_page);
}

static uint8_t query_func_0()
{
  return !HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_6);
}
static uint8_t query_func_1()
{
  return !HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_5);
}
static uint8_t query_func_2()
{
  return !HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_4);
}
static uint8_t query_func_3()
{
  return !HAL_GPIO_ReadPin(GPIOB, GPIO_PIN_3);
}

#include "menu_nest_tiny/input_def.h"

static void button_click_event_0()
{
  MN_menu_input(BUTTON_0_CLICK);
}
static void button_click_event_1()
{
  MN_menu_input(BUTTON_1_CLICK);
}
static void button_click_event_2()
{
  MN_menu_input(BUTTON_2_CLICK);
}
static void button_click_event_3()
{
  MN_menu_input(BUTTON_3_CLICK);
}

static void button_long_press_event_0()
{
  MN_menu_input(BUTTON_0_LONG_PRESS);
}

static void button_long_press_event_1()
{
  MN_menu_input(BUTTON_1_LONG_PRESS);
}

void button_config()
{
  set_button_query_func(0, query_func_0);
  set_button_query_func(1, query_func_1);
  set_button_query_func(2, query_func_2);
  set_button_query_func(3, query_func_3);
  set_button_event_func(0, CLICK, button_click_event_0);
  set_button_event_func(1, CLICK, button_click_event_1);
  set_button_event_func(2, CLICK, button_click_event_2);
  set_button_event_func(3, CLICK, button_click_event_3);
  set_button_event_func(0, LONG_TOUCH, button_long_press_event_0);
  set_button_event_func(1, LONG_TOUCH, button_long_press_event_1);
}

int recv_test = 0;
/* USER CODE END 0 */

/**
 * @brief  The application entry point.
 * @retval int
 */
int main(void)
{

  /* USER CODE BEGIN 1 */

  /* USER CODE END 1 */

  /* MCU Configuration--------------------------------------------------------*/

  /* Reset of all peripherals, Initializes the Flash interface and the Systick. */
  HAL_Init();

  /* USER CODE BEGIN Init */

  /* USER CODE END Init */

  /* Configure the system clock */
  SystemClock_Config();

  /* USER CODE BEGIN SysInit */

  /* USER CODE END SysInit */

  /* Initialize all configured peripherals */
  MX_GPIO_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM4_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  MX_USART1_UART_Init();
  MX_I2C1_Init();
  MX_TIM6_Init();
  /* USER CODE BEGIN 2 */
  HAL_TIM_Encoder_Start(&htim2, TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&htim3, TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&htim4, TIM_CHANNEL_ALL);
  HAL_TIM_Encoder_Start(&htim5, TIM_CHANNEL_ALL);

  HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1);
  HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2);
  HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_3);
  HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_4);

  button_init();       // ??????
  button_config();     // ????????????
  menu_init();         // ?????
  ssd1306_Init();      // ???OLED
  ssd1306_Fill(Black); // ??

//	arrow_counter_init();

  float weight = 0;
//  MN_item *item_weight = create_item_static_variable("weight", &left_top_pid.output, TYPE_F32);
//  MN_item *item_left_top = create_item_static_variable("left_top", &encoder_left_top, TYPE_I16);
//  MN_item *item_right_top = create_item_static_variable("right_top", &encoder_right_top, TYPE_I16);
//  MN_item *item_left_bottom = create_item_static_variable("left_bottom", &encoder_left_bottom, TYPE_I16);
//  MN_item *item_right_bottom = create_item_static_variable("right_bottom", &encoder_right_bottom, TYPE_I16);
//  MN_item *item_total_left_top = create_item_static_variable("total_left_top", &encoder_total_left_top, TYPE_I32);
//  MN_item *item_total_right_top = create_item_static_variable("total_right_top", &encoder_total_right_top, TYPE_I32);
//  MN_item *item_total_left_bottom = create_item_static_variable("total_left_bottom", &encoder_total_left_bottom, TYPE_I32);
//  MN_item *item_total_right_bottom = create_item_static_variable("total_right_bottom", &encoder_total_right_bottom, TYPE_I32);

//  MN_page_add_item(MN_get_main_page(), item_weight);
//  MN_page_add_item(MN_get_main_page(), item_total_left_top);
//  MN_page_add_item(MN_get_main_page(), item_total_right_top);
//  MN_page_add_item(MN_get_main_page(), item_total_left_bottom);
//  MN_page_add_item(MN_get_main_page(), item_total_right_bottom);
//  MN_page_add_item(MN_get_main_page(), item_left_top);
//  MN_page_add_item(MN_get_main_page(), item_right_top);
//  MN_page_add_item(MN_get_main_page(), item_left_bottom);
//  MN_page_add_item(MN_get_main_page(), item_right_bottom);
	//MN_page_add_item(MN_get_main_page(), create_item_static_variable("recv", &recv_test, TYPE_I32));

  PID_Init();

  //    HX711_set_zero();
  HAL_TIM_Base_Start_IT(&htim6); // ??????????
  HAL_UART_Receive_IT(&huart1, &rx_data, 1);

  nine_grid_init();
  /* USER CODE END 2 */

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */
  while (1)
  {
    // HAL_Delay(100);
    // uart_rx_proc();
    if (move_flag == 1)
    {
      nine_grid_move_next();
      move_flag = 0;
    }
    // HAL_UART_Transmit(&huart1, (uint8_t *)"temp", strlen("temp"), 50);
    // weight = HX711_get_weight();
    MN_menu_handle_input_queue();
    MN_menu_rendering();
    /* USER CODE END WHILE */

    /* USER CODE BEGIN 3 */
  }
  /* USER CODE END 3 */
}

/**
 * @brief System Clock Configuration
 * @retval None
 */
void SystemClock_Config(void)
{
  RCC_OscInitTypeDef RCC_OscInitStruct = {0};
  RCC_ClkInitTypeDef RCC_ClkInitStruct = {0};

  /** Configure the main internal regulator output voltage
   */
  HAL_PWREx_ControlVoltageScaling(PWR_REGULATOR_VOLTAGE_SCALE1_BOOST);

  /** Initializes the RCC Oscillators according to the specified parameters
   * in the RCC_OscInitTypeDef structure.
   */
  RCC_OscInitStruct.OscillatorType = RCC_OSCILLATORTYPE_HSE;
  RCC_OscInitStruct.HSEState = RCC_HSE_ON;
  RCC_OscInitStruct.PLL.PLLState = RCC_PLL_ON;
  RCC_OscInitStruct.PLL.PLLSource = RCC_PLLSOURCE_HSE;
  RCC_OscInitStruct.PLL.PLLM = RCC_PLLM_DIV6;
  RCC_OscInitStruct.PLL.PLLN = 85;
  RCC_OscInitStruct.PLL.PLLP = RCC_PLLP_DIV2;
  RCC_OscInitStruct.PLL.PLLQ = RCC_PLLQ_DIV2;
  RCC_OscInitStruct.PLL.PLLR = RCC_PLLR_DIV2;
  if (HAL_RCC_OscConfig(&RCC_OscInitStruct) != HAL_OK)
  {
    Error_Handler();
  }

  /** Initializes the CPU, AHB and APB buses clocks
   */
  RCC_ClkInitStruct.ClockType = RCC_CLOCKTYPE_HCLK | RCC_CLOCKTYPE_SYSCLK | RCC_CLOCKTYPE_PCLK1 | RCC_CLOCKTYPE_PCLK2;
  RCC_ClkInitStruct.SYSCLKSource = RCC_SYSCLKSOURCE_PLLCLK;
  RCC_ClkInitStruct.AHBCLKDivider = RCC_SYSCLK_DIV1;
  RCC_ClkInitStruct.APB1CLKDivider = RCC_HCLK_DIV1;
  RCC_ClkInitStruct.APB2CLKDivider = RCC_HCLK_DIV1;

  if (HAL_RCC_ClockConfig(&RCC_ClkInitStruct, FLASH_LATENCY_4) != HAL_OK)
  {
    Error_Handler();
  }
}

uint32_t count_100ms = 0; // 100ms计数器

/* USER CODE BEGIN 4 */
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
  if (htim == (&htim6))
  {
    button_turn_query();
    encoder_get_clear(); // 读取编码器值并清零
    nine_grid_detection();
    count_100ms += 10;
    if (count_100ms >= 100)
    {
      arrow_counter_detect();
      count_100ms = 0; // 重置计数器
    }
    //    if(is_top_bottom)
    //    {
    //      move_top_bottom();
    //    }
    //    else if(is_right_left)
    //    {
    //      move_right_left();
    //    }
    //    else if(is_stop)
    //    {
    //      move_stop();
    //    }
    //    motor_pid();
  }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
	//recv_test++;
  if (huart->Instance == USART1)
  {
		//recv_test+=10000;

    if (rx_data == '\n' || rx_data == '\r')
    {
      rx_buffer[rx_pointer] = '\0'; // 添加字符串终止符
      uart_rx_proc();               // 调用处理函数
      rx_pointer = 0;               // 重置指针
    }
    else
    {
      if (rx_pointer < sizeof(rx_buffer) - 1)
      {
        rx_buffer[rx_pointer++] = rx_data;
      }
      else
      {
        // 缓冲区满，清空避免溢出
        rx_pointer = 0;
        memset(rx_buffer, 0, sizeof(rx_buffer));
      }
    }

    HAL_UART_Receive_IT(&huart1, &rx_data, 1); // 继续接收
    // rx_buffer[rx_pointer++] = rx_data;
    // HAL_UART_Receive_IT(&huart1, &rx_data, 1);
  }
}
/* USER CODE END 4 */

/**
 * @brief  This function is executed in case of error occurrence.
 * @retval None
 */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}

#ifdef USE_FULL_ASSERT
/**
 * @brief  Reports the name of the source file and the source line number
 *         where the assert_param error has occurred.
 * @param  file: pointer to the source file name
 * @param  line: assert_param error line source number
 * @retval None
 */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
