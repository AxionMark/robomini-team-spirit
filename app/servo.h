#ifndef __SERVO_H
#define __SERVO_H

#include <stdint.h>

/* 云台两轴：YAW 接 TIM3_CH1(PA6)，PITCH 接 TIM3_CH2(PA7) */
typedef enum {
  SERVO_YAW   = 0,
  SERVO_PITCH = 1,
  SERVO_COUNT = 2
} servo_id_t;

void     servo_init(void);                          /* 启动 PWM，两轴回中位 90° */
void     servo_set_angle(servo_id_t id, float deg); /* 设定目标角（内部有限速） */
float    servo_get_target(servo_id_t id);           /* 目标角，用于显示/校验 */
float    servo_get_angle(servo_id_t id);            /* 当前实际输出角（限速后） */
void     servo_center(void);                        /* 两轴回中 */
void     servo_task(void);                          /* 每 10ms 调用一次，做限速推进 */
uint32_t servo_angle_to_us(float deg);              /* 角度→脉宽，调试用 */

#endif
