#include "interrupt.h"
#include "usart.h"
#include "attitude_algorithm/attitude_algorithm.h"
#include "FOC_CRC.h"
#include "pwm.h"
#include "stm32mp2xx_hal_tim.h"
#include "arrow_giver.h"
#include "pid.h"
#include "gpio.h"

int count_1s = 0; // 1秒计数器
int counter_1000ms = 0, counter_500ms = 0, counter_100ms = 0, counter_10ms = 0, counter_1ms = 0;
uint32_t counter_10000ms = 0;

servo_t servo = {.chassis_duty = 7.5f * 100,
                 .chassis_speed = 10.0f,
                 .error = 0,
                 .error_threshold = 40,
                 .hu_x = 320,
                 .hu_distance = 0,
                 .release_angle = 78.0f,
                 .release_duty = 12.0f,
                 .clip_duty = 8.4f,
                 .slip_duty = 8.9f,
                 .ready_to_release = 0};

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM4)
    {
        if (counter_10000ms++ >= 10000)
        {
            counter_10000ms = 0;
        }
        if (counter_1000ms++ >= 1000)
        {
            flag.heart_beat = true; // 心跳标志
            counter_1000ms = 0;
        }
        if (counter_500ms++ >= 500)
        {
            counter_500ms = 0;
        }
        if (counter_100ms++ >= 100)
        {
            HAL_GPIO_TogglePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN);
            counter_100ms = 0;
        }
        if (servo.ready_to_release == 1)
        {
            count_1s += 10;
            if (count_1s >= 1000)
            {
                count_1s = 0;
                motor.back_to_start = 1; // 设置为1，表示需要回到起始位置
            }
        }
        else
        {
            count_1s = 0; // 重置计数器
        }
        process_send_tasks();              // 处理发送任务
        update_attitude(&attitude_module); // 更新姿态数据
        release_judge();                   // 判断是否释放舵机
        chassis_servo_control();           // 底盘舵机控制

        touhu_auto_state_machine(); // 投壶状态机处理
        touhu_pk_state_machine();
        take_arrow_state_machine();
        only_touhu_state_machine();

        arrow_giver_update_tick(); // 更新投壶装置的状态

        key_handler();
        key_action();
        // if (counter_1ms++ >= 1)
        // {
        //     HAL_GPIO_TogglePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN);
        //     counter_1ms = 0;
        // }
    }
    // if (htim->Instance == TIM6)
    // {
    //     // 100ms
    //     if (counter_100ms++ >= 100)
    //     {
    //         HAL_GPIO_TogglePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN);
    //         counter_100ms = 0;
    //     }
    // }
    // if (htim->Instance == TIM7)
    // {
    //     // 100ms
    //     if (counter_100ms++ >= 100)
    //     {
    //         HAL_GPIO_TogglePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN);
    //         counter_100ms = 0;
    //     }
    // }
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{

    if (huart->Instance == UART4)
    {
    	send_add_point=1;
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

        HAL_UART_Receive_IT(&huart4, &rx_data, 1); // 继续接收
        // rx_buffer[rx_pointer++] = rx_data;
        // HAL_UART_Receive_IT(&huart4, &rx_data, 1);
    }
    if (huart->Instance == LPUART1)
    {
        arrow_giver_check_receive((char)rx_data_servo);    // 检查接收数据
        HAL_UART_Receive_IT(&hlpuart1, &rx_data_servo, 1); // 继续接收
    }
}

void release_judge()
{
    if (servo.ready_to_release == 1 && (-1 * attitude_module.pose_module.data.rol) < servo.release_angle)
    {
        PWM_Output_ByName("PF13", servo.release_duty); // 释放舵机
        servo.ready_to_release = 0;                    // 重置为0，表示已经释放
    }
    // if (motor.back_to_start == 1)
    // {
    //     set_motor_start_position(-1000);
    //     // HAL_GPIO_TogglePin(ATK_GPIO_PORT, (uint16_t)ATK_PIN);
    //     motor.back_to_start = 0;    // 重置为0，表示已经回到起始位置
    //     servo.ready_to_release = 0; // 重置为0，表示已经释放
    // }
}
