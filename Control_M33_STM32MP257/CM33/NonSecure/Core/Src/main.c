/**
 ******************************************************************************
 * @file    main.c
 * @author  MCD Application Team
 * @brief   Main program body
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
/* Includes ------------------------------------------------------------------*/
#include "main.h"
#include "usart.h"
#include "gpio.h"
#include "pwm.h"
#include "system.h"
#include "attitude_algorithm/attitude_algorithm.h"
#include "FOC_CRC.h"
#include "my_queue.h"
#include "interrupt.h"
#include "arrow_giver.h"
#include "pid.h"
#include "motion_predict.h"
// OpenAMP
__IO FlagStatus VirtUart0TxMsg = RESET;
__IO FlagStatus VirtUart0RxMsg = RESET;
uint8_t VirtUart0ChannelBuffTx[MAX_BUFFER_SIZE];
uint8_t VirtUart0ChannelBuffRx[MAX_BUFFER_SIZE];
uint16_t VirtUart0ChannelTxSize = 0;
uint16_t VirtUart0ChannelRxSize = 0;
// virtual UART cmd
#define CMD_BUFFER_SIZE 256
static char cmd_buffer[CMD_BUFFER_SIZE];
static uint16_t cmd_buffer_pos = 0;
int count_msg = 0;
// Servo control structure
typedef struct
{
  const char *command;
  void (*function)(const char *arg); // 所有函数都接受参数
} CommandMapping;

float duty = 12;
int dir = 1;
uint32_t count = 0;

void main_test(void); // 这里可以放置测试代码
void process_uart_command(char *msg);

void handle_speed(const char *arg);
void handle_position_0(const char *arg);
void handle_duty(const char *arg);
void handle_motor_start(const char *arg);
void handle_motor_end(const char *arg);
void handle_touhu(const char *arg);
void handle_release_angle(const char *arg);
void handle_take_arrow(const char *arg);
void handle_clip_arrow(const char *arg);
void handle_slip_arrow(const char *arg);
void handle_hu_pos(const char *arg);
void handle_move(const char *arg);
void handle_auto_stop(const char *arg);
void handle_auto_move(const char *arg);
void handle_pk_stop(const char *arg);
void handle_pk_move(const char *arg);
void handle_add_people(const char *arg);
void handle_video_only_touhu(const char *arg);
void handle_video_auto_touhu(const char *arg);
void handle_video_take_arrow(const char *arg);
void handle_add_distance(const char *arg);

CommandMapping commands[] = {
    {"TAKE_ARROW", handle_take_arrow},
    {"CLIP_ARROW", handle_clip_arrow},
    {"SPEED", handle_speed},
    {"SET_POSITION_0", handle_position_0},
    {"DUTY", handle_duty},
    {"MOTOR_START", handle_motor_start},
    {"MOTOR_END", handle_motor_end},
    {"TOUHU", handle_touhu},
    {"RELEASE_ANGLE", handle_release_angle},
    {"PUSH", arrow_giver_push},
    {"PULL", arrow_giver_pull},
    {"CLOCKWISE", arrow_giver_turn_clockwise},
    {"COUNTERCLOCKWISE", arrow_giver_turn_counterclockwise},
    {"HU_POS", handle_hu_pos},
    {"SLIP_ARROW", handle_slip_arrow},
    {"MOVE", handle_move},
    {"AUTO_STOP", handle_auto_stop},
    {"AUTO_MOVE", handle_auto_move},
    {"PK_STOP", handle_pk_stop},
    {"PK_MOVE", handle_pk_move},
    {"ADD_PEOPLE", handle_add_people},
    {"video_only_touhu", handle_video_only_touhu},
    {"video_auto_touhu", handle_video_auto_touhu},
    {"video_take_arrow", handle_video_take_arrow},
    {"ADD_DISTANCE", handle_add_distance},
};

void handle_position_0(const char *arg) // 设置当前位置为0
{
  set_now_position_0();
}
void handle_speed(const char *arg) // 设置电机速度
{
  int speed = atoi(arg);
  if (speed < 0)
    return;                // 如果速度小于0，直接返回
  motor.max_speed = speed; // 更新最大速度
  // set_speed(speed);
}
void handle_motor_start(const char *arg) // 设置电机开始位置
{
  int position = atoi(arg);
  set_motor_start_position(position);
}
void handle_motor_end(const char *arg) // 设置电机结束位置
{
  int position = atoi(arg);
  set_motor_end_position(position);
}
void handle_touhu(const char *arg) // 处理投壶命令
{
  servo.ready_to_release = 1; // 设置为1，表示准备释放
  int position = atoi(arg);
  set_motor_end_position(position);
  // char temp[100];
  // sprintf(temp, "position:%d\r\n", position);
  // HAL_UART_Transmit(&huart4, (uint8_t *)temp, strlen(temp), 50);
}

void handle_duty(const char *arg) // 设置占空比
{
  // char *endptr;
  // float set_duty = strtof(arg, &endptr);
  // if (endptr == arg || *endptr != '\0')
  // {
  //   loc_printf("Invalid float format: %s\n", arg);
  //   return;
  // }
  // PWM_Output_ByName("CHASSIS_SERVO1", set_duty);
  // PWM_Output_ByName("CHASSIS_SERVO2", set_duty);
  // PWM_Output_ByName("PF13", set_duty);
  // PWM_Output_ByName("PF10", set_duty);
  // PWM_Output_ByName("PB0", set_duty);
  // PWM_Output_ByName("PD8", set_duty);
  // PWM_Output_ByName("PF13", set_duty);
  // PWM_Output_ByName("PG2", set_duty);
  // PWM_Output_ByName("PG1", set_duty);
  // PWM_Output_ByName("PZ0", set_duty);
  // PWM_Output_ByName("PZ1", set_duty);
  // servo.clip_duty = set_duty; // 更新夹紧占空比
}

void handle_release_angle(const char *arg) // 设置释放角度
{
  char *endptr;
  float angle = strtof(arg, &endptr);
  if (endptr == arg || *endptr != '\0')
  {
    loc_printf("Invalid float format: %s\n", arg);
    return;
  }
  servo.release_angle = angle; // 设置释放角度
}

void handle_take_arrow(const char *arg) // 处理取箭命令
{
  int position = atoi(arg);
  set_motor_start_position(position);
  PWM_Output_ByName("PF13", servo.release_duty); // 爪子张开
}

void handle_clip_arrow(const char *arg)
{
  PWM_Output_ByName("PF13", servo.clip_duty); // 爪子夹紧
}

void handle_slip_arrow(const char *arg)
{
  PWM_Output_ByName("PF13", servo.slip_duty); // 设置滑动占空比
}

int add_distance = 17.5;

void handle_add_distance(const char *arg)
{
  int add_distance_send = atoi(arg);
  add_distance = add_distance_send;
}

double distance = 0, last_distance = 0, p_distance = 0;

double history[10] = {0};

void handle_hu_pos(const char *arg)
{
  if (sscanf(arg, "CX:%d,CY:%d,DIST:%f", &servo.hu_x, &servo.hu_y, &servo.hu_distance) == 3)
  {
    double dis_raw = servo.hu_distance;
    for (int i = 1; i < 10; i++)
    {
      history[i - 1] = history[i];
    }
    history[9] = dis_raw;
    double sum_dis = 0;
    for (int i = 0; i < 10; i++)
    {
      sum_dis += history[i];
    }
    sum_dis /= 10;
    double distance = sum_dis + add_distance; // 15
    motor.max_speed = -0.1339 * distance * distance +
                      74.458 * distance - 819.35; // 根据距离计算速度
    if (motor.max_speed < 5000)
    {
      motor.max_speed = 5000; // 最小速度限制
    }
    else if (motor.max_speed > 10000)
    {
      motor.max_speed = 10000; // 最大速度限制
    }
    // char temp[100];
    // sprintf(temp, "dir:%d,now_distance:%.2f, predict_distance:%.2f\r\n", dir0, distance, p_distance);
    // HAL_UART_Transmit(&huart4, (uint8_t *)temp, strlen(temp), 50);
    // loc_printf("Hu position set: CX=%d, CY=%d, DIST=%.2f, error=%d\r\n",
    //            servo.hu_x, servo.hu_y, servo.hu_distance, servo.error);
  }
  else
  {
    // loc_printf("Invalid format for HU_POS command: %s\r\n", arg);
  }
}

void handle_move(const char *arg)
{
  move_touhu();
}

void handle_auto_stop(const char *arg)
{
  touhu_auto_state = TOUHU_START; // 设置投壶状态为开始
  is_move = 0;                    // 停止移动
  is_add_robot = 1;
}
void handle_auto_move(const char *arg)
{
  touhu_auto_state = TOUHU_START; // 设置投壶状态为开始
  is_move = 1;                    // 开始移动
  is_add_robot = 1;
}

void handle_pk_stop(const char *arg)
{
  is_move = 0;      // 停止移动
  is_add_robot = 0; // 人先投
}
void handle_pk_move(const char *arg)
{
  move_touhu();
  is_move = 1;      // 移动
  is_add_robot = 0; // 人先投
}

void handle_add_people(const char *arg)
{
  is_add_robot = 1;             // 机器投
  touhu_pk_state = TOUHU_START; // 设置投壶状态为开始
}

void handle_video_only_touhu(const char *arg)
{
  only_touhu_state = TOUHU_START;
  is_move = 0; // 停止移动
  is_add_robot = 1;
}
void handle_video_auto_touhu(const char *arg)
{
  touhu_auto_state = TOUHU_START; // 设置投壶状态为开始
  touhu_count = 3;
  is_move = 0; // 停止移动
  is_add_robot = 1;
}
void handle_video_take_arrow(const char *arg)
{
  is_move = 0; // 停止移动
  is_add_robot = 1;
  take_arrow_state = TOUHU_START;
}

int main(void)
{
  system_init();

  arrow_giver_init(); // 初始化投壶装置
  key_list_init(10);

  MX_GPIO_Init();
  loc_printf("IMU start init.\r\n");
  init_attitude(&attitude_module, 0.01f);
  loc_printf("IMU end init.\r\n");

  MX_TIM1_Init();
  MX_TIM5_Init();
  MX_TIM8_Init();
  MX_TIM2_Init();
  MX_TIM3_Init();
  MX_TIM16_Init();
  MX_TIM17_Init();
  loc_printf("TIM17:%lu\r\n", HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM17));

  MX_TIM4_Init();
  // MX_TIM6_Init();
  // MX_TIM7_Init();
  MX_USART1_UART_Init();
  MX_LPUART1_UART_Init();
  MX_UART4_Init(); // 初始化UART4

  Positional_PID_Init(&chassis_pid, 0.02f, 0.0f, 0.0f, 500.0f, 10000.0f); // 初始化底盘PID
  //////////////////////////////////////////

  openamp_virtual_uart_init();

  HAL_UART_Receive_IT(&huart1, &rx_data, 1);
  HAL_UART_Receive_IT(&hlpuart1, &rx_data_servo, 1);
  HAL_UART_Receive_IT(&huart4, &rx_data, 1);
  HAL_TIM_Base_Start_IT(&htim4);
  // HAL_TIM_Base_Start_IT(&htim6);
  // HAL_TIM_Base_Start_IT(&htim7);

  /* Infinite loop */
  /* USER CODE BEGIN WHILE */

  // touhu_init();
  chassis_back_to_middle(); // 回到中间位置

  while (1)
  {
	add_point();
    main_test();       // 这里可以放置测试代码
    sent_heart_beat(); // 发送心跳包
    // uart_rx_proc();           // 处理串口接收数据
    // if (send_flag == 1)
    // {
    //   add_point();
    //   send_flag = 0;
    // }
    HandleVirtUart0Message(); // 处理虚拟串口消息
  }
}

void main_test(void)
{
  if (count++ >= 1000 * 200) // 200000=1s
  {
    // PWM_Output_ByName("CHASSIS_SERVO1", 12.4f); // 设置舵机1占空比
    // PWM_Output_ByName("CHASSIS_SERVO2", 12.4f); // 设置舵机2占空比
    // set_now_position_0(); // 设置当前位置为0
    // set_speed(1000);      // 设置速度为1000
    // PWM_Output_ByName("PF10", 5);
    // PWM_Output_ByName("PB0", 10);
    // PWM_Output_ByName("PD8", 15);
    // PWM_Output_ByName("PF13", 20);
    // PWM_Output_ByName("PG2", 25);
    // PWM_Output_ByName("PG1", 30);
    // PWM_Output_ByName("PZ0", 35);
    // PWM_Output_ByName("PZ1", 40);
    // duty += 1 * dir;       // 增加占空比
    // if (duty >= 10)
    // {
    //   dir = -1; // 达到最大值后反向
    // }
    // else if (duty <= 5)
    // {
    //   dir = 1; // 达到最小值后正向
//    char temp[100];
//    sprintf(temp, "roll:%.4f pitch:%.4f yaw:%.4f\r\n", attitude_module.pose_module.data.rol, attitude_module.pose_module.data.pit, attitude_module.pose_module.data.yaw);
//    HAL_UART_Transmit(&huart4, (uint8_t *)temp, strlen(temp), 50);
    // sprintf(temp, "roll:%.4f\r\n", attitude_module.pose_module.data.rol);
    // VIRT_UART_Transmit(&huart0, (uint8_t *)temp, strlen(temp));
    // loc_printf("%d  %.2f %d\r\n", (int)(-1 * attitude_module.pose_module.data.rol), servo.release_angle, arrow_giver_get_state());
    // VIRT_UART_Transmit(&huart0, (uint8_t *)"ADD_PEOPLE\n", strlen("ADD_PEOPLE\n"));
    count = 0;
  }
}

void VIRT_UART0_RxCpltCallback(VIRT_UART_HandleTypeDef *huart)
{
  if (huart == NULL || huart->pRxBuffPtr == NULL)
    return;

  for (uint16_t i = 0; i < huart->RxXferSize; i++)
  {
    char c = huart->pRxBuffPtr[i];
    if (cmd_buffer_pos < CMD_BUFFER_SIZE - 1)
    {
      cmd_buffer[cmd_buffer_pos++] = c;

      if (c == '\n') // 命令结尾
      {
        cmd_buffer[cmd_buffer_pos - 1] = '\0'; // 去掉 '\n'
        loc_printf("%d Msg received: %s\r\n", ++count_msg, cmd_buffer);
        // HAL_UART_Transmit(&huart4, (uint8_t *)cmd_buffer, cmd_buffer_pos, 50); // 回显到UART4

        process_uart_command(cmd_buffer); // 处理命令

        cmd_buffer_pos = 0; // 清空缓冲区，准备接收下一条命令
      }
    }
    else
    {
      // 缓冲区溢出，清空
      cmd_buffer_pos = 0;
    }
  }
}

void process_uart_command(char *msg)
{
  char *command = NULL;
  char *arg = NULL;

  char *equal_sign = strchr(msg, '=');
  if (equal_sign)
  {
    *equal_sign = '\0';
    command = trim(msg);
    arg = trim(equal_sign + 1);
  }
  else
  {
    command = trim(msg);
    arg = NULL;
  }

  for (int i = 0; i < sizeof(commands) / sizeof(commands[0]); i++)
  {
    if (strcasecmp(command, commands[i].command) == 0)
    {
      commands[i].function(arg);
      VirtUart0RxMsg = SET;
      return;
    }
  }

  loc_printf("Unknown command: %s\n\r", command);
  VirtUart0RxMsg = SET;
}

void CoproSync_ShutdownCb(IPCC_HandleTypeDef *hipcc, uint32_t ChannelIndex, IPCC_CHANNELDirTypeDef ChannelDir)
{
  VIRT_UART_DeInit(&huart0);
  BSP_COM_DeInit(COM_VCP_CM33);
  OPENAMP_DeInit();

  MX_TIM1_DeInit();
  MX_TIM5_DeInit();
  MX_TIM8_DeInit();
  MX_TIM2_DeInit();
  MX_TIM3_DeInit();
  MX_TIM16_DeInit();
  MX_TIM17_DeInit();
  MX_TIM4_DeInit();
  // MX_TIM6_DeInit();
  // MX_TIM7_DeInit();
  MX_USART1_UART_DeInit();
  MX_LPUART1_UART_DeInit();
  MX_UART4_DeInit(); // 反初始化UART4
  MX_GPIO_DeInit();

  /* When ready, notify the remote processor that we can be shut down */
  HAL_IPCC_NotifyCPU(hipcc, ChannelIndex, IPCC_CHANNEL_DIR_RX);

  /* Wait for complete shutdown */
  while (1)
    ;
}

void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  while (1)
  {
    HAL_Delay(1000);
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
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  Error_Handler();

  while (1)
  {
  }
}
#endif /* USE_FULL_ASSERT */

/************************ (C) COPYRIGHT STMicroelectronics *****END OF FILE****/
