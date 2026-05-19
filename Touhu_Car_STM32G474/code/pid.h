#ifndef _PID_H
#define _PID_H

typedef struct
{
    float kp,ki,kd;                         //三个系数
    float error,lastError,lastlastError;    //误差、上次误差、上上次误差
    float integral,maxIntegral;             //积分、积分限幅
    float output,maxOutput;                 //输出、输出限幅
} PID;

void Incremental_PID_Init(PID *pid, float p, float i, float d, float maxOutput);
void Incremental_PID_Calc(PID *pid, float set_value, float get_value);

void Positional_PID_Init(PID *pid, float p, float i, float d, float maxI, float maxOutput);
void Positional_PID_Calc(PID *pid,float set_value, float get_value);

void PID_Init(void);

extern PID left_top_pid, right_top_pid, left_bottom_pid, right_bottom_pid;

#endif
