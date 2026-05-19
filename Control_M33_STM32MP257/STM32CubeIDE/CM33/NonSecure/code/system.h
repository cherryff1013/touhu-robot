
/* Define to prevent recursive inclusion -------------------------------------*/
#ifndef __SYSTEM_H__
#define __SYSTEM_H__

#ifdef __cplusplus
extern "C"
{
#endif

/* Includes ------------------------------------------------------------------*/
#include "main.h"

    void MX_IPCC_Init(void);
    void VIRT_UART0_RxCpltCallback(VIRT_UART_HandleTypeDef *huart);
    void SystemClock_Config(void);
    void system_init(void);
    void openamp_virtual_uart_init(void);
    void HandleVirtUart0Message(void);

    extern COM_InitTypeDef COM_Init;
    extern IPCC_HandleTypeDef hipcc;

    extern VIRT_UART_HandleTypeDef huart0;
    extern EXTI_HandleTypeDef hexti; // EXTI（外部中断/事件控制器）句柄



#ifdef __cplusplus
}
#endif
#endif /*__SYSTEM_H__ */
