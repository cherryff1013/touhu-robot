#ifndef MOTION_PREDICT_H
#define MOTION_PREDICT_H

// 运动范围
#define D_MIN 120
#define D_MAX 180
#define SPEED 19 // cm/s

#ifdef __cplusplus
extern "C"
{
#endif
    /**
     * 根据两次测距结果判断方向
     * @param d0 第一次测距距离
     * @param d1 第二次测距距离
     * @return 方向（1=向远，-1=向近）
     */
    int estimate_direction(double d0, double d1);

    /**
     * 预测未来 t 秒后的距离
     * @param d0 当前距离
     * @param dir0 当前方向（1=向远，-1=向近）
     * @param t 预测时间
     * @return 预测距离
     */
    double predict_distance(double d0, int dir0, double t);

#ifdef __cplusplus
}
#endif

#endif // MOTION_PREDICT_H
