#ifndef __USART_H__
#define __USART_H__

#ifdef __cplusplus
extern "C"
{
#endif

#include "main.h"

    extern UART_HandleTypeDef hlpuart1;
    extern UART_HandleTypeDef huart1;
    extern UART_HandleTypeDef huart4;

    extern uint8_t rx_data_servo;
    extern char rx_buffer_servo[30];
    extern uint8_t rx_pointer_servo;
    extern char data_servo[30];

    extern uint8_t rx_data;
    extern char rx_buffer[30];
    extern uint8_t rx_pointer;
    extern char data[30];
    extern uint8_t send_flag;
    extern uint8_t send_add_point;

    void MX_USART1_UART_Init(void);
    void MX_USART1_UART_DeInit(void);
    void MX_LPUART1_UART_Init(void);
    void MX_LPUART1_UART_DeInit(void);
    void MX_UART4_Init(void);
    void MX_UART4_DeInit(void);

    void uart_rx_proc_servo(void);
    void uart_rx_proc(void);
    void robot_add_point(void);
    void people_add_point(void);
    void add_point(void);
    char *trim(char *str);

#ifdef __cplusplus
}
#endif

#endif /* __USART_H__ */
