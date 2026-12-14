#include "servo.h"
#include "config.h"

void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
  if (htim->Instance == TIM6) {
    servo_task();
  }
}

// USART2 收到 "S,ch,angle" 时：
if (ch == 0) servo_center();
else servo_set_angle((servo_id_t)(ch - 1), a);

// while 循环打印：
printf("%.1f,%.1f\r\n",
       servo_get_angle(SERVO_YAW), servo_get_angle(SERVO_PITCH));