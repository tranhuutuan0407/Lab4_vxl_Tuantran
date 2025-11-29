#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>
#include "main.h"
#define SCH_MAX_TASKS      (10)
#define TIME_CYCLE         (10)
typedef void (*TaskFunction)(void);
typedef struct {
    TaskFunction pTask;
    uint32_t     Delay;
    uint32_t     Period;
    uint8_t      RunMe;
} sTask;
#define SCH_INVALID_TASK   (SCH_MAX_TASKS)
#define NO_ERROR                          (0)
#define ERROR_SCH_TOO_MANY_TASKS          (1)
#define ERROR_SCH_CANNOT_DELETE_TASK      (2)
#define ERROR_SCH_TASK_HOOK_FAILED        (3)
void SCH_Init(void);
uint32_t SCH_Add_Task(TaskFunction pFunction, uint32_t DELAY_MS, uint32_t PERIOD_MS);
void SCH_Update(void);
void SCH_Dispatch_Tasks(void);
uint8_t SCH_Delete_Task(uint32_t taskID);
uint8_t SCH_Get_Error_Code(void);
#endif /* INC_SCHEDULER_H_ */
