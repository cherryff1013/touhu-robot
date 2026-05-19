#include "hx711.h"

#include "stm32g4xx_hal.h"

static const float GapValue = 106.5 * 3.5876;

static uint32_t zero_offset = 0;

static volatile int delay_int;
static const int delay_cnt = 100;

#define HX711_DOUT_PORT GPIOC
#define HX711_DOUT_PIN GPIO_PIN_10

#define HX711_SCK_PORT GPIOC
#define HX711_SCK_PIN GPIO_PIN_11

uint32_t HX711_Read(void) {
    uint32_t count = 0;
    uint8_t i;

    // 确保 SCK 为低
    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_RESET);
    for (delay_int = 0; delay_int < delay_cnt; delay_int++);

    // 等待 DOUT 变为低电平，表示数据准备好
    while (HAL_GPIO_ReadPin(HX711_DOUT_PORT, HX711_DOUT_PIN) == GPIO_PIN_SET);

    // 读取 24 位数据
    for (i = 0; i < 24; i++) {
        HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_SET);
        count = count << 1;
        for (delay_int = 0; delay_int < delay_cnt; delay_int++);

        HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_RESET);
        if (HAL_GPIO_ReadPin(HX711_DOUT_PORT, HX711_DOUT_PIN) == GPIO_PIN_SET) {
            count++;
        }
        for (delay_int = 0; delay_int < delay_cnt; delay_int++);
    }

    // 第25个 SCK 脉冲，设置增益为128（通道 A）
    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_SET);
    for (delay_int = 0; delay_int < delay_cnt; delay_int++);
    HAL_GPIO_WritePin(HX711_SCK_PORT, HX711_SCK_PIN, GPIO_PIN_RESET);
    for (delay_int = 0; delay_int < delay_cnt; delay_int++);

    // 补符号位（HX711输出为 24-bit 补码，需扩展为32位有符号数）
    if (count & 0x800000) {
        count |= 0xFF000000;
    }

    return count;
}

void HX711_set_zero(void) {
    zero_offset = HX711_Read();
}

float HX711_get_weight(void) {
    uint32_t read = HX711_Read();
    read -= zero_offset;  // 获取实物的AD采样数值。

    float weight =
        (float)((int32_t)read) / GapValue;  // 计算实物的实际重量
                                 // 因为不同的传感器特性曲线不一样，因此，每一个传感器需要矫正这里的GapValue这个除数。
                                 // 当发现测试出来的重量偏大时，增加该数值。
                                 // 如果测试出来的重量偏小时，减小改数值。
    return weight;
}
