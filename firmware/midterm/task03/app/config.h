#ifndef __CONFIG_H
#define __CONFIG_H

// 速度环采样周期：必须与 TIM6 中断周期一致（10ms = 0.01秒）
#define LOOP_DT_S      0.01f

// 编码器参数（★ 按你的实物铭牌改 ENC_PPR）
#define ENC_PPR        11        // 编码器 A/B 线数（电机高速轴），问卖家/看铭牌
#define GEAR_RATIO     139       // 减速比，GA36Y-555 为 139

// 电机 PWM（TIM2，20kHz，ARR=4199，与 CubeMX 一致）
#define PWM_ARR        4199
#define PWM_MAX        4000      // PID 输出限幅，留余量不占满

// ---------- 舵机云台（TIM3，50Hz，PSC=83 → 1 计数 = 1us，ARR=19999 → 20ms）----------
#define SERVO_ANGLE_MIN   0.0f      // 行程下限（度）
#define SERVO_ANGLE_MAX   180.0f    // 行程上限（度）
#define SERVO_CENTER_DEG  90.0f     // 中位角

// 脉宽标定：先按通用值 500~2500us 起步，实测后再改这两个数（见调试指南第 3 步）
#define SERVO_MIN_US      500.0f    // 0° 对应脉宽
#define SERVO_MAX_US      2500.0f   // 180° 对应脉宽

// 限速：每 10ms 最多转多少度。1.5 度/拍 = 150 度/秒，
// 目的是把阶跃变成平滑转动，避免瞬间大电流拉垮电源
#define SERVO_MAX_DEG_PER_TICK  1.5f

#endif
