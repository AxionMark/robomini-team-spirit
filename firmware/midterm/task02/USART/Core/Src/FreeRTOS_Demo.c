#include "FreeRTOS_Demo.h"
#include "FreeRTOS.h"
#include "task.h"

#define START_TASK_STACK 128
#define START_TASK_PRIORITY 1
TaskHandle_t start_task_handle;
void start_task(void *pvParameters);

#define TASK1_STACK 128
#define TASK1_PRIORITY 1
TaskHandle_t task1_handle;
void task1(void *pvParameters);

#define TASK2_STACK 128
#define TASK2_PRIORITY 1
TaskHandle_t task2_handle;
void task2(void *pvParameters);

#define TASK3_STACK 128
#define TASK3_PRIORITY 1
TaskHandle_t task3_handle;
void task3(void *pvParameters);

void freertos_start(void)
{
    xTaskCreate((TaskFunction_t) start_task, (char *) "start_task", (configSTACK_DEPTH_TYPE) START_TASK_STACK, (void *) NULL, (UBaseType_t) START_TASK_PRIORITY, (TaskHandle_t *) &start_task_handle);
    vTaskStartScheduler();
}

void start_task(void *pvParameters)
{
    taskENTER_CRITICAL();

    xTaskCreate((TaskFunction_t) task1, (char *) "task1", (configSTACK_DEPTH_TYPE) TASK1_STACK, (void *) NULL, (UBaseType_t) TASK1_PRIORITY, (TaskHandle_t *) &task1_handle);
    xTaskCreate((TaskFunction_t) task2, (char *) "task2", (configSTACK_DEPTH_TYPE) TASK2_STACK, (void *) NULL, (UBaseType_t) TASK2_PRIORITY, (TaskHandle_t *) &task2_handle);
    xTaskCreate((TaskFunction_t) task3, (char *) "task3", (configSTACK_DEPTH_TYPE) TASK3_STACK, (void *) NULL, (UBaseType_t) TASK3_PRIORITY, (TaskHandle_t *) &task3_handle);
    taskEXIT_CRITICAL();

    vTaskDelete(NULL);
}

void task1(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void task2(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void task3(void *pvParameters)
{
    (void) pvParameters;

    for (;;)
    {
        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}
