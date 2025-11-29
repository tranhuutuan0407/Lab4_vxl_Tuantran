#include "sche.h"
#include <stddef.h>
static sTask SCH_tasks_G[SCH_MAX_TASKS];
static uint8_t Error_code_G = NO_ERROR;
extern TIM_HandleTypeDef htim2;
extern IWDG_HandleTypeDef hiwdg;
void SCH_Init(void) {
    Error_code_G = NO_ERROR;
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_Delete_Task(i);
    }
}

uint32_t SCH_Add_Task(TaskFunction pFunction, uint32_t DELAY_MS, uint32_t PERIOD_MS) {
    uint32_t taskIndex = 0;
    while ((taskIndex < SCH_MAX_TASKS) && (SCH_tasks_G[taskIndex].pTask != NULL)) {
        taskIndex++;
    }
    if (taskIndex == SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return SCH_INVALID_TASK;
    }
    __HAL_TIM_DISABLE_IT(&htim2, TIM_IT_UPDATE);
    SCH_tasks_G[taskIndex].pTask = pFunction;
    SCH_tasks_G[taskIndex].Delay = DELAY_MS / TIME_CYCLE;
    SCH_tasks_G[taskIndex].Period = PERIOD_MS / TIME_CYCLE;
    SCH_tasks_G[taskIndex].RunMe = 0;
    __HAL_TIM_ENABLE_IT(&htim2, TIM_IT_UPDATE);
    return taskIndex;
}
uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID >= SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return 0;
    }
    if (SCH_tasks_G[taskID].pTask == NULL) {
    	Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
    	return 0;
    }

    __HAL_TIM_DISABLE_IT(&htim2, TIM_IT_UPDATE);

    SCH_tasks_G[taskID].pTask = NULL;
    SCH_tasks_G[taskID].Delay = 0;
    SCH_tasks_G[taskID].Period = 0;
    SCH_tasks_G[taskID].RunMe = 0;
    __HAL_TIM_ENABLE_IT(&htim2, TIM_IT_UPDATE);
    return 1;
}

void SCH_Update(void) {
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        if (SCH_tasks_G[i].pTask != NULL) {
            if (SCH_tasks_G[i].Delay > 0) {
                SCH_tasks_G[i].Delay--;
            }

            if (SCH_tasks_G[i].Delay == 0) {
                SCH_tasks_G[i].RunMe = 1;
                if (SCH_tasks_G[i].Period > 0) {
                    SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
                }
            }
        }
    }
}

void SCH_Dispatch_Tasks(void) {
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        if (SCH_tasks_G[i].RunMe > 0) {
            (*SCH_tasks_G[i].pTask)();
            SCH_tasks_G[i].RunMe = 0;
            if (SCH_tasks_G[i].Period == 0) {
                SCH_Delete_Task(i);
            }
        }
    }
    HAL_IWDG_Refresh(&hiwdg);
}

uint8_t SCH_Get_Error_Code(void) {
    return Error_code_G;
}
