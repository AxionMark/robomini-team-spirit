#ifndef FREERTOS_CONFIG_H
#define FREERTOS_CONFIG_H

/* STM32F4 系列头文件，提供 SystemCoreClock 和 NVIC 相关定义 */
#include "stm32f4xx_hal.h"

/*
 * 如果你使用的是标准库，保留上面的 #include "stm32f4xx.h"
 * 如果是 HAL 库，也可以改成：
 *   #include "stm32f4xx_hal.h"
 *
 * 如果编译提示 SystemCoreClock 未定义，
 * 可以把下面一行取消注释：
 */
extern uint32_t SystemCoreClock;

/* ================== 调度器 ================== */
#define configUSE_PREEMPTION                    1   /* 抢占式调度 */
#define configUSE_TIME_SLICING                  1   /* 同优先级时间片轮转 */
#define configUSE_PORT_OPTIMISED_TASK_SELECTION 1   /* CM4 硬件优化任务选择 */
#define configUSE_TICKLESS_IDLE                 0   /* 暂不开启低功耗 Tickless */

/* ================== 时钟 ================== */
/*
 * F401 实际主频取决于你的 RCC 配置。
 * 常见值：84MHz。
 * 如果不确定，先用 SystemCoreClock，
 * 但必须保证 SystemCoreClock 在调用 vTaskStartScheduler() 前已正确更新。
 */
#define configCPU_CLOCK_HZ                      (SystemCoreClock)
#define configTICK_RATE_HZ                      ((TickType_t)1000)

/* ================== 任务 ================== */
#define configMAX_PRIORITIES                    5
#define configMINIMAL_STACK_SIZE                ((unsigned short)128)
#define configMAX_TASK_NAME_LEN                 16
#define configUSE_16_BIT_TICKS                  0   /* 32位 MCU 必须为 0 */
#define configIDLE_SHOULD_YIELD                 1

/* ================== 内存 ================== */
/* F401CCU6 只有 64KB SRAM，这里先给 20KB，后续可按任务数量调整 */
#define configTOTAL_HEAP_SIZE                   ((size_t)(20 * 1024))

/* ================== 钩子 / 断言 ================== */
#define configUSE_IDLE_HOOK                     0
#define configUSE_TICK_HOOK                     0
#define configUSE_MALLOC_FAILED_HOOK            0
#define configCHECK_FOR_STACK_OVERFLOW          0   /* 调试阶段可改为 2 */

/*
 * 调试阶段建议开启断言，便于捕获 FreeRTOS 配置错误。
 * 如果出现 vAssertCalled 未定义，可先注释掉。
 */
#define configASSERT(x)                         if ((x) == 0) { taskDISABLE_INTERRUPTS(); for (;;); }

/* ================== 内核功能 ================== */
#define configUSE_MUTEXES                       1
#define configUSE_RECURSIVE_MUTEXES             1
#define configUSE_COUNTING_SEMAPHORES           1
#define configUSE_QUEUE_SETS                    0
#define configQUEUE_REGISTRY_SIZE               8
#define configUSE_TASK_NOTIFICATIONS            1
#define configTASK_NOTIFICATION_ARRAY_ENTRIES   3
#define INCLUDE_vTaskDelete                     1
#define INCLUDE_vTaskDelay                      1

/* ================== 软件定时器 ================== */
#define configUSE_TIMERS                        0

/* 如果后面开启 configUSE_TIMERS，需要补充：
#define configTIMER_TASK_PRIORITY               (configMAX_PRIORITIES - 1)
#define configTIMER_QUEUE_LENGTH                10
#define configTIMER_TASK_STACK_DEPTH            configMINIMAL_STACK_SIZE
*/

/* ================== 中断优先级 ================== */
/* STM32F4 使用 4 位优先级。
 * 这里必须写成纯数字 4：__NVIC_PRIO_BITS 是 4U，
 * 带 U 的表达式会让 Keil AC5 的内嵌汇编器报 A1586E。 */
#define configPRIO_BITS                         4

/* 最低中断优先级 */
#define configLIBRARY_LOWEST_INTERRUPT_PRIORITY         15

/* FreeRTOS API 可安全调用的最高中断优先级 */
#define configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY    5

/* 内核使用的 PendSV / SysTick 优先级 */
#define configKERNEL_INTERRUPT_PRIORITY \
        (configLIBRARY_LOWEST_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/* 系统调用中断优先级 */
#define configMAX_SYSCALL_INTERRUPT_PRIORITY \
        (configLIBRARY_MAX_SYSCALL_INTERRUPT_PRIORITY << (8 - configPRIO_BITS))

/* ================== 异常处理函数映射 ================== */
/* Keil RVDS / ARM_CM4F 端口通常需要这些映射。
 * SVC 和 PendSV 由 port.c 直接提供，CubeMX 生成的同名空函数
 * 已在 stm32f4xx_it.c 的 USER CODE 区通过宏改名，因此不会重复定义。
 * SysTick 不做映射，保持 stm32f4xx_it.c 中的 SysTick_Handler，
 * 由它在调度器启动后调用 xPortSysTickHandler()（HAL 时基已切到 TIM5）。 */
#define vPortSVCHandler         SVC_Handler
#define xPortPendSVHandler      PendSV_Handler

/* 让 stm32f4xx_it.c 能判断调度器是否已经启动 */
#define INCLUDE_xTaskGetSchedulerState          1

#endif /* FREERTOS_CONFIG_H */
