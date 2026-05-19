#include "motion_predict.h"
#include <math.h>

#define EPS 5

int estimate_direction(double d0, double d1)
{
    if (fabs(d1 - D_MIN) < EPS)
    {
        return 1; // 一定是向远
    }
    else if (fabs(d1 - D_MAX) < EPS)
    {
        return -1; // 一定是向近
    }
    else
    {
        return (d1 > d0) ? 1 : -1; // 正常判断
    }
}

#define EPSILON 1e-6

double predict_distance(double d0, int dir0, double t)
{
    double distance = d0;
    int direction = dir0;
    double remaining_time = t;

    // 确保初始值在区间内
    if (distance < D_MIN)
        distance = D_MIN;
    if (distance > D_MAX)
        distance = D_MAX;

    while (remaining_time > EPSILON)
    {
        double time_to_boundary;

        if (direction > 0)
        {
            time_to_boundary = (D_MAX - distance) / SPEED;
        }
        else
        {
            time_to_boundary = (distance - D_MIN) / SPEED;
        }

        if (remaining_time <= time_to_boundary)
        {
            distance += direction * SPEED * remaining_time;
            break;
        }
        else
        {
            distance += direction * SPEED * time_to_boundary;
            remaining_time -= time_to_boundary;
            direction = -direction; // 反弹
        }
    }

    return distance;
}
