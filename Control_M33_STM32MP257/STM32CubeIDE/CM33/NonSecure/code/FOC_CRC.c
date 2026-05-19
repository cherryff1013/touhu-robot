#include "FOC_CRC.h"
#include "usart.h"

// 定义寄存器地址和相关常量
#define MAX_HEART_VALUE 60000 // 最大心跳值
#define REG_HEARTBEAT 6000    // 心跳寄存器地址
#define REG_CONTROL_MODE 6001 // 控制模式
// 电流 / 转速 / 占空比 / 位置 设置
#define REG_SET_CURRENT 6002      // 设定电流，单位10mA
#define REG_SET_SPEED 6003        // 设定转速，单位1rpm
#define REG_SET_DUTY 6005         // 设定占空比，单位1%
#define REG_SET_ABS_POSITION 6006 // 设定绝对位置，单位0.01度
#define REG_SET_NOW_POSITION 6012 // 设定当前位置，单位0.01度

// 电流设定（刹车/手刹）
#define REG_SET_BRAKE_CURRENT 6014      // 设定刹车电流，单位10mA
#define REG_SET_HAND_BRAKE_CURRENT 6015 // 设定手刹电流，单位10mA

// 加减速参数设置
#define REG_SET_MAX_SPEED 6018 // 设定最大速度，单位1rpm
#define REG_SET_ACCEL 6016     // 设定速度环加速度
#define REG_SET_DECEL 6025     // 设定速度环减速度
#define REG_SET_MAX_ACCEL 6020 // 设定最大加速度，单位1rpm/s
#define REG_SET_MAX_DECEL 6022 // 设定最大减速度，单位1rpm/s

// 其他功能配置
#define REG_MOTOR_CONFIG 6024       // 设置当前生效的电机配置表
#define REG_ZERO_MODE 6027          // 设置回零模式
#define REG_MAX_CURRENT_LIMIT 6028  // 闭环模式最大电流值
#define REG_CURRENT_RAMP_SPEED 6029 // 电流爬升加速度
#define REG_CURRENT_MODE_LIMIT 6030 // 电流爬升加速度下设定电流值

#define MODE_CURRENT_CONTROL 0            // 电流控制模式
#define MODE_SPEED_CONTROL 1              // 转速控制模式
#define MODE_DUTY_CONTROL 2               // 占空比控制模式
#define MODE_ABSOLUTE_POSITION_CONTROL 3  // 绝对位置控制模式
#define MODE_LAST_POSITION_CONTROL 4      // 相对上一次目标位置控制模式
#define MODE_RELATIVE_POSITION_CONTROL 5  // 相对当前位置控制模式
#define MODE_BRAKE_CURRENT_CONTROL 6      // 刹车电流控制模式
#define MODE_HAND_BRAKE_CURRENT_CONTROL 7 // 手刹电流控制模式
#define MODE_BACK_ORIGIN 8                // 回零模式
#define MODE_STOP 9                       // 回零停止
#define MODE_CURRENT_RAMP 10              // 电流爬升模式
#define MODE_NULL 0xFFFF                  // 空模式（无效）

bool add_send_task_16bit(uint16_t reg_addr, uint16_t value);
bool add_send_task_32bit(uint16_t reg_addr, uint32_t value);

motor_t motor = {.max_speed = 10000, // 最大速度
                 .set_pos_0_yes = 0, // 是否设置了位置0
                 .heart_value = 0,
                 .speed = 0,
                 .back_to_start = 0}; // 初始化电机状态
flag_t flag = {.heart_beat = false};  // 初始化标志

void set_speed(int speed)
{
    add_send_task_32bit(REG_SET_SPEED, speed);                 // 设置速度
    add_send_task_16bit(REG_CONTROL_MODE, MODE_SPEED_CONTROL); // 设置为速度控制模式
}

void set_now_position_0(void)
{
    add_send_task_16bit(REG_CONTROL_MODE, MODE_NULL);            // 设置为空模式（无效）
    add_send_task_16bit(REG_SET_CURRENT, 0);                     // 设置电流为0
    add_send_task_16bit(REG_CONTROL_MODE, MODE_CURRENT_CONTROL); // 设置为电流控制模式
    add_send_task_32bit(REG_SET_NOW_POSITION, 0);                // 设置当前位置为0
}

#define MAX_POSITION 1200  // 最大位置值
#define MIN_POSITION -1200 // 最小位置值

void set_motor_start_position(int position) // 往回走
{
    if (position > MAX_POSITION)
    {
        position = MAX_POSITION;
    }
    else if (position < MIN_POSITION)
    {
        position = MIN_POSITION;
    }
    add_send_task_16bit(REG_CONTROL_MODE, MODE_NULL);                      // 设置为空模式（无效）
    add_send_task_32bit(REG_SET_ABS_POSITION, position * 100);             // 设置绝对位置为position
    add_send_task_32bit(REG_SET_MAX_SPEED, 5000);                          // 设置最大速度为5000
    add_send_task_32bit(REG_SET_ACCEL, 3000);                              // 设置加速度为3000
    add_send_task_32bit(REG_SET_DECEL, 3000);                              // 设置减速度为3000
    add_send_task_32bit(REG_SET_MAX_ACCEL, 5000);                          // 设置最大加速度为5000
    add_send_task_32bit(REG_SET_MAX_DECEL, 5000);                          // 设置最大减速度为5000
    add_send_task_16bit(REG_CONTROL_MODE, MODE_ABSOLUTE_POSITION_CONTROL); // 设置为绝对位置控制模式
}

void set_motor_end_position(int position) // 往前走
{
    if (position > MAX_POSITION)
    {
        position = MAX_POSITION;
    }
    else if (position < MIN_POSITION)
    {
        position = MIN_POSITION;
    }
    add_send_task_16bit(REG_CONTROL_MODE, MODE_NULL);                      // 设置为空模式（无效）
    add_send_task_32bit(REG_SET_ABS_POSITION, position * 100);             // 设置绝对位置为position
    add_send_task_32bit(REG_SET_MAX_SPEED, motor.max_speed);               // 设置最大速度为20000
    add_send_task_32bit(REG_SET_ACCEL, 20000);                             // 设置加速度为20000
    add_send_task_32bit(REG_SET_DECEL, 20000);                             // 设置减速度为20000
    add_send_task_32bit(REG_SET_MAX_ACCEL, 40000);                         // 设置最大加速度为40000
    add_send_task_32bit(REG_SET_MAX_DECEL, 40000);                         // 设置最大减速度为40000
    add_send_task_16bit(REG_CONTROL_MODE, MODE_ABSOLUTE_POSITION_CONTROL); // 设置为绝对位置控制模式
}

void touhu(void)
{
}
/**
 * @brief 发送心跳信号
 *
 * 每次调用此函数时，心跳值会增加1，并在达到最大值后重置为0。
 */
void sent_heart_beat(void)
{
    if (!flag.heart_beat)
    {
        return; // 如果心跳标志未设置，则不发送心跳
    }
    flag.heart_beat = false; // 重置心跳标志

    add_send_task_16bit(REG_HEARTBEAT, motor.heart_value);
    motor.heart_value = (motor.heart_value + 1) % (MAX_HEART_VALUE + 1);
}

/**
 * @brief 写单个寄存器
 *
 * @param reg_address     寄存器地址（16位）
 * @param value           要写入的数据（16位）
 */
void write_one_register(uint16_t reg_address, uint16_t value)
{
    uint8_t frame[8];
    uint16_t crc;
    int idx = 0;

    frame[idx++] = 0x01; // ID = 1
    frame[idx++] = 0x06; // 功能码：写单个寄存器
    frame[idx++] = (reg_address >> 8) & 0xFF;
    frame[idx++] = reg_address & 0xFF;
    frame[idx++] = (value >> 8) & 0xFF;
    frame[idx++] = value & 0xFF;

    crc = usMBCRC16(frame, idx);
    frame[idx++] = crc & 0xFF;        // CRC低字节
    frame[idx++] = (crc >> 8) & 0xFF; // CRC高字节

    HAL_UART_Transmit(&huart1, (uint8_t *)frame, idx, 50);
}

/**
 * @brief 写一个 32 位整数（分为两个寄存器）到指定寄存器地址
 *
 * @param start_address  起始寄存器地址（会写入start_address 和 start_address+1）
 * @param value          32位有符号整数（如 position * 100）
 */
void write_two_register(uint16_t start_address, uint32_t value)
{
    uint8_t frame[13];
    int idx = 0;

    frame[idx++] = 0x01; // ID = 1
    frame[idx++] = 0x10; // 功能码：写多个寄存器
    frame[idx++] = (start_address >> 8) & 0xFF;
    frame[idx++] = start_address & 0xFF;
    frame[idx++] = 0x00;
    frame[idx++] = 0x02; // 写2个寄存器
    frame[idx++] = 0x04; // 写入4个字节

    // 写入32位数据，高位在前（big-endian）
    frame[idx++] = (value >> 24) & 0xFF;
    frame[idx++] = (value >> 16) & 0xFF;
    frame[idx++] = (value >> 8) & 0xFF;
    frame[idx++] = value & 0xFF;

    uint16_t crc = usMBCRC16(frame, idx);
    frame[idx++] = crc & 0xFF;
    frame[idx++] = (crc >> 8) & 0xFF;

    HAL_UART_Transmit(&huart1, (uint8_t *)frame, idx, 50);
}

static const uint8_t aucCRCHi[] = {
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x00, 0xC1, 0x81, 0x40,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40, 0x01, 0xC0, 0x80, 0x41, 0x01, 0xC0, 0x80, 0x41,
    0x00, 0xC1, 0x81, 0x40};

static const uint8_t aucCRCLo[] = {
    0x00, 0xC0, 0xC1, 0x01, 0xC3, 0x03, 0x02, 0xC2, 0xC6, 0x06, 0x07, 0xC7,
    0x05, 0xC5, 0xC4, 0x04, 0xCC, 0x0C, 0x0D, 0xCD, 0x0F, 0xCF, 0xCE, 0x0E,
    0x0A, 0xCA, 0xCB, 0x0B, 0xC9, 0x09, 0x08, 0xC8, 0xD8, 0x18, 0x19, 0xD9,
    0x1B, 0xDB, 0xDA, 0x1A, 0x1E, 0xDE, 0xDF, 0x1F, 0xDD, 0x1D, 0x1C, 0xDC,
    0x14, 0xD4, 0xD5, 0x15, 0xD7, 0x17, 0x16, 0xD6, 0xD2, 0x12, 0x13, 0xD3,
    0x11, 0xD1, 0xD0, 0x10, 0xF0, 0x30, 0x31, 0xF1, 0x33, 0xF3, 0xF2, 0x32,
    0x36, 0xF6, 0xF7, 0x37, 0xF5, 0x35, 0x34, 0xF4, 0x3C, 0xFC, 0xFD, 0x3D,
    0xFF, 0x3F, 0x3E, 0xFE, 0xFA, 0x3A, 0x3B, 0xFB, 0x39, 0xF9, 0xF8, 0x38,
    0x28, 0xE8, 0xE9, 0x29, 0xEB, 0x2B, 0x2A, 0xEA, 0xEE, 0x2E, 0x2F, 0xEF,
    0x2D, 0xED, 0xEC, 0x2C, 0xE4, 0x24, 0x25, 0xE5, 0x27, 0xE7, 0xE6, 0x26,
    0x22, 0xE2, 0xE3, 0x23, 0xE1, 0x21, 0x20, 0xE0, 0xA0, 0x60, 0x61, 0xA1,
    0x63, 0xA3, 0xA2, 0x62, 0x66, 0xA6, 0xA7, 0x67, 0xA5, 0x65, 0x64, 0xA4,
    0x6C, 0xAC, 0xAD, 0x6D, 0xAF, 0x6F, 0x6E, 0xAE, 0xAA, 0x6A, 0x6B, 0xAB,
    0x69, 0xA9, 0xA8, 0x68, 0x78, 0xB8, 0xB9, 0x79, 0xBB, 0x7B, 0x7A, 0xBA,
    0xBE, 0x7E, 0x7F, 0xBF, 0x7D, 0xBD, 0xBC, 0x7C, 0xB4, 0x74, 0x75, 0xB5,
    0x77, 0xB7, 0xB6, 0x76, 0x72, 0xB2, 0xB3, 0x73, 0xB1, 0x71, 0x70, 0xB0,
    0x50, 0x90, 0x91, 0x51, 0x93, 0x53, 0x52, 0x92, 0x96, 0x56, 0x57, 0x97,
    0x55, 0x95, 0x94, 0x54, 0x9C, 0x5C, 0x5D, 0x9D, 0x5F, 0x9F, 0x9E, 0x5E,
    0x5A, 0x9A, 0x9B, 0x5B, 0x99, 0x59, 0x58, 0x98, 0x88, 0x48, 0x49, 0x89,
    0x4B, 0x8B, 0x8A, 0x4A, 0x4E, 0x8E, 0x8F, 0x4F, 0x8D, 0x4D, 0x4C, 0x8C,
    0x44, 0x84, 0x85, 0x45, 0x87, 0x47, 0x46, 0x86, 0x82, 0x42, 0x43, 0x83,
    0x41, 0x81, 0x80, 0x40};

uint16_t usMBCRC16(uint8_t *pucFrame, uint16_t usLen)
{
    uint8_t ucCRCHi = 0xFF;
    uint8_t ucCRCLo = 0xFF;
    int iIndex;
    while (usLen--)
    {
        iIndex = ucCRCLo ^ *(pucFrame++);
        ucCRCLo = (uint8_t)(ucCRCHi ^ aucCRCHi[iIndex]);
        ucCRCHi = aucCRCLo[iIndex];
    }
    return (uint16_t)(ucCRCHi << 8 | ucCRCLo);
}

enum data_length
{
    LENGTH_16BIT = 0,
    LENGTH_32BIT = 1,
};

union send_data
{
    uint16_t value_16; // 16位数据
    uint32_t value_32; // 32位数据
};

struct send_task
{
    uint16_t reg_addr;
    enum data_length length;
    union send_data data;
};

#define SEND_TASK_QUEUE_SIZE (128)
struct send_task_queue
{
    struct send_task tasks[SEND_TASK_QUEUE_SIZE];
    int front;
    int rear;
    int size;
};

struct send_task_queue task_queue = {
    .front = 0,
    .rear = 0,
    .size = 0,
};

/**
 * @brief 添加发送任务到队列
 *
 * @param reg_addr 寄存器地址
 * @param length 数据长度（16位或32位）
 * @param value 要发送的数据
 * @return true 添加成功
 * @return false 队列已满
 */
bool add_send_task_16bit(uint16_t reg_addr, uint16_t value)
{
    if (task_queue.size >= SEND_TASK_QUEUE_SIZE)
    {
        return false; // 队列已满
    }

    task_queue.tasks[task_queue.rear].reg_addr = reg_addr;
    task_queue.tasks[task_queue.rear].length = LENGTH_16BIT;
    task_queue.tasks[task_queue.rear].data.value_16 = value;

    task_queue.rear = (task_queue.rear + 1) % SEND_TASK_QUEUE_SIZE;
    task_queue.size++;

    return true; // 添加成功
}

bool add_send_task_32bit(uint16_t reg_addr, uint32_t value)
{
    if (task_queue.size >= SEND_TASK_QUEUE_SIZE)
    {
        return false; // 队列已满
    }

    task_queue.tasks[task_queue.rear].reg_addr = reg_addr;
    task_queue.tasks[task_queue.rear].length = LENGTH_32BIT;
    task_queue.tasks[task_queue.rear].data.value_32 = value;

    task_queue.rear = (task_queue.rear + 1) % SEND_TASK_QUEUE_SIZE;
    task_queue.size++;

    return true; // 添加成功
}

/**
 * @brief 处理发送任务队列
 *
 * 该函数会从队列中取出一个任务并发送数据。
 */
void process_send_tasks(void)
{
    if (task_queue.size > 0)
    {
        struct send_task task = task_queue.tasks[task_queue.front];
        task_queue.front = (task_queue.front + 1) % SEND_TASK_QUEUE_SIZE;
        task_queue.size--;

        if (task.length == LENGTH_16BIT)
        {
            write_one_register(task.reg_addr, task.data.value_16);
        }
        else if (task.length == LENGTH_32BIT)
        {
            write_two_register(task.reg_addr, task.data.value_32);
        }
    }
}
