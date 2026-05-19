#ifndef MOTOR_H
#define MOTOR_H

void motor_pid(void);
void motor_set_pwm(float pwm_left_top, float pwm_right_top, float pwm_left_bottom, float pwm_right_bottom);
void move_top_bottom(void);
void move_right_left(void);
void move_stop(void);

extern int speed_left_top,
    speed_right_top,
    speed_left_bottom,
    speed_right_bottom;

#endif // MOTOR_H
