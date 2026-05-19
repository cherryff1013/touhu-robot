#include "pwm.h"

TIM_HandleTypeDef htim4;
TIM_HandleTypeDef htim5;
TIM_HandleTypeDef htim6;
TIM_HandleTypeDef htim7;
TIM_HandleTypeDef htim8;
TIM_HandleTypeDef htim16;
TIM_HandleTypeDef htim17;

TIM_HandleTypeDef htim1;
TIM_HandleTypeDef htim2;
TIM_HandleTypeDef htim3;

uint32_t Prescaler;
TIM_MasterConfigTypeDef sMasterConfig;
TIM_OC_InitTypeDef sConfigOC;
TIM_BreakDeadTimeConfigTypeDef sBreakDeadTimeConfig;

PWMChannelMap pwm_channels[] = {
    {-1, -1, "QUIVER_SERVO", &htim5, TIM_CHANNEL_4},   // GPIOZ1 箭筒旋转
    {-1, -1, "CLAW_SERVO", &htim3, TIM_CHANNEL_3},     // GPIOZ0 夹爪
    {-1, -1, "CHASSIS_SERVO1", &htim8, TIM_CHANNEL_1}, // GPIOG1 底盘1
    {-1, -1, "CHASSIS_SERVO2", &htim8, TIM_CHANNEL_2}, // GPIOG1 底盘2
    {-1, -1, "PF13", &htim3, TIM_CHANNEL_3},           // GPIOF13
    {-1, -1, "PF10", &htim2, TIM_CHANNEL_3},           // GPIOF10
    {-1, -1, "PB0", &htim16, TIM_CHANNEL_1},           // GPIOB0
    {-1, -1, "PG2", &htim5, TIM_CHANNEL_3},            // GPIOG2 底盘1
    {-1, -1, "PG1", &htim5, TIM_CHANNEL_4},            // GPIOG1 底盘2
    {-1, -1, "PZ0", &htim8, TIM_CHANNEL_1},            // GPIOZ0 夹爪
    {-1, -1, "PZ1", &htim8, TIM_CHANNEL_2},            // GPIOZ1 箭筒旋转
    {-1, -1, "PD8", &htim1, TIM_CHANNEL_4},            // GPIOD8
};

void PWM_Output_ByName(const char *servo_name, float duty_percent)
{
    if (duty_percent > 100 || duty_percent < 0)
        return;

    for (int i = 0; i < sizeof(pwm_channels) / sizeof(pwm_channels[0]); i++)
    {
        if (strcmp(pwm_channels[i].name, servo_name) == 0)
        {
            pwm_channels[i].duty_percent = duty_percent; // 更新占空比
            if (pwm_channels[i].last_duty_percent == pwm_channels[i].duty_percent)
            {
                // loc_printf("Duty percent is the same as last time: %s, %f\r\n", pwm_channels[i].name, duty_percent);
                return; // 如果占空比与上次相同，则不进行任何操作
            }
            pwm_channels[i].last_duty_percent = duty_percent; // 更新上次占空比
            uint32_t pulse = (PERIOD_VALUE + 1) * duty_percent / 100;
            sConfigOC.Pulse = pulse;
            __HAL_TIM_SET_COMPARE(pwm_channels[i].htim, pwm_channels[i].channel, pulse);
            // if (HAL_TIM_PWM_Stop(pwm_channels[i].htim, pwm_channels[i].channel) != HAL_OK)
            //     Error_Handler();
            // if (HAL_TIM_PWM_ConfigChannel(pwm_channels[i].htim, &sConfigOC, pwm_channels[i].channel) != HAL_OK)
            //     Error_Handler();
            // if (HAL_TIM_PWM_Start(pwm_channels[i].htim, pwm_channels[i].channel) != HAL_OK)
            //     Error_Handler();
            return;
        }
    }

    loc_printf("Unknown servo name: %s\r\n", servo_name);
}

void HAL_TIM_MspPostInit(TIM_HandleTypeDef *htim);

void MX_TIM5_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(96)))
    {
        __HAL_RCC_GPIOG_CLK_ENABLE();
    }
    /* Acquire GPIOG1 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(1)))
    {
        Error_Handler();
    }
    /* Acquire GPIOG2 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(2)))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM5) / (16 * 100000)) - 1;
    htim5.Instance = TIM5;
    htim5.Init.Prescaler = Prescaler;
    htim5.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim5.Init.Period = PERIOD_VALUE;
    htim5.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim5.Init.RepetitionCounter = 0;
    htim5.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim5) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim5, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim5);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim5, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_TIM_PWM_ConfigChannel(&htim5, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
    {
        Error_Handler();
    }

    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_3, 0);
    __HAL_TIM_SET_COMPARE(&htim5, TIM_CHANNEL_4, 0);

    // GPIOG2
    if (HAL_TIM_PWM_Stop(&htim5, TIM_CHANNEL_3) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_3) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
    // GPIOG1
    if (HAL_TIM_PWM_Stop(&htim5, TIM_CHANNEL_4) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim5, TIM_CHANNEL_4) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
}

void MX_TIM2_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(95)))
    {
        __HAL_RCC_GPIOF_CLK_ENABLE();
    }
    /* Acquire GPIOF10 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOF, RESMGR_GPIO_PIN(10)))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM2) / (16 * 100000)) - 1;
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = Prescaler;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = PERIOD_VALUE;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.RepetitionCounter = 0;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim2) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim2, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim2);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim2, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
    {
        Error_Handler();
    }
    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_3, 0);

    // GPIOG2
    if (HAL_TIM_PWM_Stop(&htim2, TIM_CHANNEL_3) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim2, TIM_CHANNEL_3) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
}

void MX_TIM3_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(95)))
    {
        __HAL_RCC_GPIOF_CLK_ENABLE();
    }
    /* Acquire GPIOF13 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOF, RESMGR_GPIO_PIN(13)))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM3) / (16 * 100000)) - 1;
    htim3.Instance = TIM3;
    htim3.Init.Prescaler = Prescaler;
    htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim3.Init.Period = PERIOD_VALUE;
    htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim3.Init.RepetitionCounter = 0;
    htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim3) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim3);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim3, &sConfigOC, TIM_CHANNEL_3) != HAL_OK)
    {
        Error_Handler();
    }
    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim3, TIM_CHANNEL_3, 0);

    // GPIOG2
    if (HAL_TIM_PWM_Stop(&htim3, TIM_CHANNEL_3) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim3, TIM_CHANNEL_3) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
}

void MX_TIM8_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(101)))
    {
        ATK_PWM_GPIO_CLK_ENABLE();
    }
    /* Acquire GPIOZ0 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(ATK_PWM_RIF_RES_TYP_GPIO, 0))
    {
        Error_Handler();
    }
    /* Acquire GPIOZ1 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(ATK_PWM_RIF_RES_TYP_GPIO, ATK_PWM_RIF_RES_NUM_GPIO))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM8) / (16 * 100000)) - 1;
    htim8.Instance = TIM8;
    htim8.Init.Prescaler = Prescaler;
    htim8.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim8.Init.Period = PERIOD_VALUE;
    htim8.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim8.Init.RepetitionCounter = 0;
    htim8.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim8) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim8, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }

    sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
    sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
    sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
    sBreakDeadTimeConfig.DeadTime = 0;
    sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
    sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
    sBreakDeadTimeConfig.BreakFilter = 0;
    sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
    sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
    sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
    sBreakDeadTimeConfig.Break2Filter = 0;
    sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
    sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
    if (HAL_TIMEx_ConfigBreakDeadTime(&htim8, &sBreakDeadTimeConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim8);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim8, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_TIM_PWM_ConfigChannel(&htim8, &sConfigOC, TIM_CHANNEL_2) != HAL_OK)
    {
        Error_Handler();
    }
    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_1, 0);
    __HAL_TIM_SET_COMPARE(&htim8, TIM_CHANNEL_2, 0);
    // GPIOZ0
    if (HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_1) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_1) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
    // GPIOZ1
    if (HAL_TIM_PWM_Stop(&htim8, TIM_CHANNEL_2) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim8, TIM_CHANNEL_2) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
}

void MX_TIM1_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(93)))
    {
        __HAL_RCC_GPIOD_CLK_ENABLE();
    }
    /* Acquire GPIOD8 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOD, RESMGR_GPIO_PIN(8)))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM1) / (16 * 100000)) - 1;
    htim1.Instance = TIM1;
    htim1.Init.Prescaler = Prescaler;
    htim1.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim1.Init.Period = PERIOD_VALUE;
    htim1.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim1.Init.RepetitionCounter = 0;
    htim1.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim1) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterOutputTrigger2 = TIM_TRGO2_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim1, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }

    sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
    sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
    sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
    sBreakDeadTimeConfig.DeadTime = 0;
    sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
    sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
    sBreakDeadTimeConfig.BreakFilter = 0;
    sBreakDeadTimeConfig.BreakAFMode = TIM_BREAK_AFMODE_INPUT;
    sBreakDeadTimeConfig.Break2State = TIM_BREAK2_DISABLE;
    sBreakDeadTimeConfig.Break2Polarity = TIM_BREAK2POLARITY_HIGH;
    sBreakDeadTimeConfig.Break2Filter = 0;
    sBreakDeadTimeConfig.Break2AFMode = TIM_BREAK_AFMODE_INPUT;
    sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
    if (HAL_TIMEx_ConfigBreakDeadTime(&htim1, &sBreakDeadTimeConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim1);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;

    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim1, &sConfigOC, TIM_CHANNEL_4) != HAL_OK)
    {
        Error_Handler();
    }

    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim1, TIM_CHANNEL_4, 0);

    if (HAL_TIM_PWM_Stop(&htim1, TIM_CHANNEL_4) != HAL_OK)
    {
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim1, TIM_CHANNEL_4) != HAL_OK)
    {
        Error_Handler();
    }
}

void MX_TIM16_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(91)))
    {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    }
    /* Acquire GPIOB0 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(0)))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM16) / (16 * 100000)) - 1;
    htim16.Instance = TIM16;
    htim16.Init.Prescaler = Prescaler;
    htim16.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim16.Init.Period = PERIOD_VALUE;
    htim16.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim16.Init.RepetitionCounter = 0;
    htim16.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim16) != HAL_OK)
    {
        Error_Handler();
    }
    sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
    sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
    sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
    sBreakDeadTimeConfig.DeadTime = 0;
    sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
    sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
    sBreakDeadTimeConfig.BreakFilter = 0;
    sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
    if (HAL_TIMEx_ConfigBreakDeadTime(&htim16, &sBreakDeadTimeConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim16);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim16, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim16, TIM_CHANNEL_1, 0);
    // GPIOZ0
    if (HAL_TIM_PWM_Stop(&htim16, TIM_CHANNEL_1) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim16, TIM_CHANNEL_1) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
}

void MX_TIM17_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK == ResMgr_Request(RESMGR_RESOURCE_RIF_RCC, RESMGR_RCC_RESOURCE(91)))
    {
        __HAL_RCC_GPIOB_CLK_ENABLE();
    }
    /* Acquire GPIOB10 using Resource manager */
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(10)))
    {
        Error_Handler();
    }
    Prescaler = (HAL_RCCEx_GetTimerCLKFreq(RCC_PERIPHCLK_TIM17) / (16 * 100000)) - 1;
    htim17.Instance = TIM17;
    htim17.Init.Prescaler = Prescaler;
    htim17.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim17.Init.Period = PERIOD_VALUE;
    htim17.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim17.Init.RepetitionCounter = 0;
    htim17.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_PWM_Init(&htim17) != HAL_OK)
    {
        Error_Handler();
    }
    sBreakDeadTimeConfig.OffStateRunMode = TIM_OSSR_DISABLE;
    sBreakDeadTimeConfig.OffStateIDLEMode = TIM_OSSI_DISABLE;
    sBreakDeadTimeConfig.LockLevel = TIM_LOCKLEVEL_OFF;
    sBreakDeadTimeConfig.DeadTime = 0;
    sBreakDeadTimeConfig.BreakState = TIM_BREAK_DISABLE;
    sBreakDeadTimeConfig.BreakPolarity = TIM_BREAKPOLARITY_HIGH;
    sBreakDeadTimeConfig.BreakFilter = 0;
    sBreakDeadTimeConfig.AutomaticOutput = TIM_AUTOMATICOUTPUT_DISABLE;
    if (HAL_TIMEx_ConfigBreakDeadTime(&htim17, &sBreakDeadTimeConfig) != HAL_OK)
    {
        Error_Handler();
    }
    HAL_TIM_MspPostInit(&htim17);

    sConfigOC.OCMode = TIM_OCMODE_PWM1;
    sConfigOC.Pulse = 0; // 清除默认占空比
    sConfigOC.OCPolarity = TIM_OCPOLARITY_HIGH;
    sConfigOC.OCNPolarity = TIM_OCNPOLARITY_HIGH;
    sConfigOC.OCFastMode = TIM_OCFAST_DISABLE;
    sConfigOC.OCIdleState = TIM_OCIDLESTATE_RESET;
    sConfigOC.OCNIdleState = TIM_OCNIDLESTATE_RESET;
    // 配置通道
    if (HAL_TIM_PWM_ConfigChannel(&htim17, &sConfigOC, TIM_CHANNEL_1) != HAL_OK)
    {
        Error_Handler();
    }
    // 显式清零 CCR 值
    __HAL_TIM_SET_COMPARE(&htim17, TIM_CHANNEL_1, 0);
    // GPIOZ0
    if (HAL_TIM_PWM_Stop(&htim17, TIM_CHANNEL_1) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }

    if (HAL_TIM_PWM_Start(&htim17, TIM_CHANNEL_1) != HAL_OK)
    {
        /* PWM Generation Error */
        Error_Handler();
    }
}

void MX_TIM4_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM4_ID))
    {
        Error_Handler();
    }
    htim4.Instance = TIM4;
    htim4.Init.Prescaler = 2000 - 1;
    htim4.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim4.Init.Period = 1000 - 1;
    htim4.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim4.Init.RepetitionCounter = 0;
    htim4.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim4) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim4, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

void MX_TIM6_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM6_ID))
    {
        Error_Handler();
    }
    htim6.Instance = TIM6;
    htim6.Init.Prescaler = 2000 - 1;
    htim6.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim6.Init.Period = 100 - 1;
    htim6.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim6.Init.RepetitionCounter = 0;
    htim6.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim6) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim6, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

void MX_TIM7_Init(void)
{
    if (RESMGR_STATUS_ACCESS_OK != ResMgr_Request(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM7_ID))
    {
        Error_Handler();
    }
    htim7.Instance = TIM7;
    htim7.Init.Prescaler = 2000 - 1;
    htim7.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim7.Init.Period = 100 - 1;
    htim7.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim7.Init.RepetitionCounter = 0;
    htim7.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    if (HAL_TIM_Base_Init(&htim7) != HAL_OK)
    {
        Error_Handler();
    }
    sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
    sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
    if (HAL_TIMEx_MasterConfigSynchronization(&htim7, &sMasterConfig) != HAL_OK)
    {
        Error_Handler();
    }
}

void MX_TIM7_DeInit(void)
{
    HAL_TIM_Base_Init(&htim7);
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM7_ID);
}

void MX_TIM6_DeInit(void)
{
    HAL_TIM_Base_Init(&htim6);
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM6_ID);
}

void MX_TIM4_DeInit(void)
{
    HAL_TIM_Base_Init(&htim4);
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM4_ID);
}

void MX_TIM1_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim1);
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOD, RESMGR_GPIO_PIN(8));
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM1_ID);
}

void MX_TIM2_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim2);
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOF, RESMGR_GPIO_PIN(10));
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM2_ID);
}

void MX_TIM3_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim3);
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOF, RESMGR_GPIO_PIN(13));
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM3_ID);
}
void MX_TIM16_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim16);
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(0));
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM16_ID);
}
void MX_TIM17_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim17);
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOB, RESMGR_GPIO_PIN(10));
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM17_ID);
}
void MX_TIM5_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim5);
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(1));
    ResMgr_Release(RESMGR_RESOURCE_RIF_GPIOG, RESMGR_GPIO_PIN(2));
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM5_ID);
}
void MX_TIM8_DeInit(void)
{
    HAL_TIM_PWM_DeInit(&htim8);
    ResMgr_Release(ATK_PWM_RIF_RES_TYP_GPIO, RESMGR_GPIO_PIN(0));
    ResMgr_Release(ATK_PWM_RIF_RES_TYP_GPIO, ATK_PWM_RIF_RES_NUM_GPIO);
    ResMgr_Release(RESMGR_RESOURCE_RIFSC, STM32MP25_RIFSC_TIM8_ID);
}
