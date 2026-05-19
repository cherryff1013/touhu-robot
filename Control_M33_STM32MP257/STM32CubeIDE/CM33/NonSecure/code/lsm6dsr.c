#include "LSM6DSR/lsm6dsr.h"

#include <stdint.h>

#include "LSM6DSR/lsm6dsr_reg.h"
#include "soft_iic/zf_driver_soft_iic.h"

#define BOOT_TIME 10  // ms

static int16_t data_raw_acceleration[3];
static int16_t data_raw_angular_rate[3];
static uint8_t whoamI, rst;

static soft_iic_info_struct soft_iic;
static stmdev_ctx_t dev_ctx;

static int32_t platform_write(void *handle, uint8_t reg, const uint8_t *bufp, uint16_t len) {
    soft_iic_write_8bit_registers(handle, reg, bufp, len);
    return 0;
}

static int32_t platform_read(void *handle, uint8_t reg, uint8_t *bufp, uint16_t len) {
    soft_iic_read_8bit_registers(handle, reg, bufp, len);
    return 0;
}

static void platform_delay(uint32_t ms) {
    HAL_Delay(ms);
}

void lsm6dsr_init(void) {
    // softiic 内部会移位，所以初始化器件地址时要求7位地址
    soft_iic_init(&soft_iic, LSM6DSR_I2C_ADD_H >> 1, 5, GPIOB, GPIO_PIN_1, GPIOB, GPIO_PIN_2);

    /* Initialize mems driver interface */
    dev_ctx.write_reg = platform_write;
    dev_ctx.read_reg = platform_read;
    dev_ctx.mdelay = platform_delay;
    dev_ctx.handle = &soft_iic;

    /* Wait sensor boot time */
    platform_delay(BOOT_TIME);
    /* Check device ID */
    lsm6dsr_device_id_get(&dev_ctx, &whoamI);

    if (whoamI != LSM6DSR_ID)
        while (1);

    /* Restore default configuration */
    lsm6dsr_reset_set(&dev_ctx, PROPERTY_ENABLE);

    do {
        lsm6dsr_reset_get(&dev_ctx, &rst);
    } while (rst);

    /* Disable I3C interface */
    lsm6dsr_i3c_disable_set(&dev_ctx, LSM6DSR_I3C_DISABLE);
    /* Enable Block Data Update */
    lsm6dsr_block_data_update_set(&dev_ctx, PROPERTY_ENABLE);
    /* Set Output Data Rate */
    lsm6dsr_xl_data_rate_set(&dev_ctx, LSM6DSR_XL_ODR_52Hz);
    lsm6dsr_gy_data_rate_set(&dev_ctx, LSM6DSR_GY_ODR_52Hz);
    /* Set full scale */
    lsm6dsr_xl_full_scale_set(&dev_ctx, LSM6DSR_8g);
    lsm6dsr_gy_full_scale_set(&dev_ctx, LSM6DSR_2000dps);
    /* Configure filtering chain(No aux interface)
     * Accelerometer - LPF1 + LPF2 path
     */
    lsm6dsr_xl_hp_path_on_out_set(&dev_ctx, LSM6DSR_LP_ODR_DIV_100);
    lsm6dsr_xl_filter_lp2_set(&dev_ctx, PROPERTY_ENABLE);
}

void lsm6dsr_get_acc(lsm6dsr_phy_data_struct * acc) {
    /* Read samples in polling mode */
    uint8_t reg;
    /* Read output only if new xl value is available */
    lsm6dsr_xl_flag_data_ready_get(&dev_ctx, &reg);

    if (reg) {
        /* Read acceleration field data */
        lsm6dsr_acceleration_raw_get(&dev_ctx, data_raw_acceleration);
        acc->x = lsm6dsr_from_fs8g_to_mg(data_raw_acceleration[0]);
        acc->y = lsm6dsr_from_fs8g_to_mg(data_raw_acceleration[1]);
        acc->z = lsm6dsr_from_fs8g_to_mg(data_raw_acceleration[2]);
    }
}

void lsm6dsr_get_gyro(lsm6dsr_phy_data_struct * gyro) {
    uint8_t reg;
    lsm6dsr_gy_flag_data_ready_get(&dev_ctx, &reg);

    if (reg) {
        /* Read angular rate field data */
        lsm6dsr_angular_rate_raw_get(&dev_ctx, data_raw_angular_rate);
        gyro->x = lsm6dsr_from_fs2000dps_to_mdps(data_raw_angular_rate[0]);
        gyro->y = lsm6dsr_from_fs2000dps_to_mdps(data_raw_angular_rate[1]);
        gyro->z = lsm6dsr_from_fs2000dps_to_mdps(data_raw_angular_rate[2]);
    }
}
