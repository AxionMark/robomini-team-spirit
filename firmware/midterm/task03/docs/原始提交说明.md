# robomini-team-spirit

Team Spirit 参加 **RoboMini 机甲杯 2027** 的代码仓库。

目前已加入 E3 云台舵机角度控制（电控）的代码与文档，后续按下面的约定逐步补充其他模块。

## E3 云台舵机角度控制 — STM32F407VET6

机甲杯电控 E3：云台舵机角度控制。

### 功能
- TIM3 输出 50Hz PWM 驱动 MG995 舵机
- 角度 0~180° 映射脉宽 500~2500µs
- 10ms 中断限速推进，串口命令 S,ch,angle 设定角度

### 硬件
- MCU: STM32F407VET6, 168MHz
- TIM3: PSC=83, ARR=19999 → 50Hz；PA6(YAW) / PA7(PITCH)
- USART2 (PA2/PA3) 收命令，USART1 (PA9) 打印调试

### 文件
- app/servo.c, servo.h：舵机驱动
- app/config.h：脉宽/限位/限速参数
- snippets/：main.c 集成片段与 TIM3 配置
- docs/：实现调试记录与操作指南

## 以后放东西的约定

用到哪个建哪个，不用一次建全：

| 文件夹 | 放什么 |
|---|---|
| `firmware/` | 单片机程序（电控） |
| `vision/` | 视觉算法（算法） |
| `ros2_ws/` | 机器人程序（算法） |
| `hardware/` | 电路板文件（电控） |
| `mechanical/` | 图纸索引（图纸本身放网盘） |
| `docs/` | 规则、接口、联调记录 |

**大文件不进仓库**：三维模型、视频、安装包请放网盘。
