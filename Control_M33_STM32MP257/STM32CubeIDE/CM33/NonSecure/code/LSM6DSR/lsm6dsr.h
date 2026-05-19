#ifndef LSM6DSR_H
#define LSM6DSR_H

typedef struct
{
    float       x   ;                                                           // X 轴的物理量数据
    float       y   ;                                                           // Y 轴的物理量数据
    float       z   ;                                                           // Z 轴的物理量数据
}lsm6dsr_phy_data_struct;

void lsm6dsr_init(void);
void lsm6dsr_get_acc(lsm6dsr_phy_data_struct * acc);
void lsm6dsr_get_gyro(lsm6dsr_phy_data_struct * gyro);

#endif // LSM6DSR_H
