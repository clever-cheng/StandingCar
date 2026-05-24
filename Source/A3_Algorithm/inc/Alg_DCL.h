#ifndef __ALG_DCL_H
#define __ALG_DCL_H

/* PID控制器结构体*/
typedef volatile struct {
    float Kp;       // 比例增益
    float Ki;       // 积分增益
    float Kd;       // 微分增益
    float Kr;       // 设定点权重
    float c1;       // D滤波器系数1
    float c2;       // D滤波器系数2
    float d2;       // D滤波器存储1
    float d3;       // D滤波器存储2
    float i10;      // 积分存储
    float i14;      // 饱和存储
    float Umax;     // 上限饱和值
    float Umin;     // 下限饱和值
} PID;

#define PID_DEFAULTS {1.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, -1.0f}

extern float DCL_runPID(PID *p, float rk, float yk, float lk); // 运行PID控制器
extern float DCL_runPIDc(PID *p, float rk, float yk, float lk); // 运行PID控制器(连续版本)

/* PI控制器结构体*/
typedef volatile struct {
    float Kp;       // 比例增益
    float Ki;       // 积分增益
    float i10;      // 积分存储
    float Umax;     // 上限饱和值
    float Umin;     // 下限饱和值
    float i6;       // 饱和存储
} PID;

#define PID_DEFAULTS {1.0f, 0.0f, 0.0f, 1.0f, -1.0f, 1.0f}

extern float DCL_runPI(PID *p, float rk, float yk); // 运行PI控制器
extern float DCL_runPIc(PID *p, float rk, float yk); // 运行PI控制器(连续版本)

#endif
