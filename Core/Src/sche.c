/*
 * scheduler.c
 *
 *  Created on: 10 Nov 2025
 *      Author: Your Name
 *      Reviewer: Prof. Hung, HCMUT
 *
 *  Description:
 *  Implementation file for a cooperative task scheduler.
 */

#include "sche.h"
#include <stddef.h> // Cho NULL

// --- KHAI BÁO CÁC BIẾN NỘI BỘ (STATIC) ---

// Mảng chứa danh sách các task.
static sTask SCH_tasks_G[SCH_MAX_TASKS];

// Biến lưu mã lỗi cuối cùng.
static uint8_t Error_code_G = NO_ERROR;

// Khai báo các handle cho ngoại vi (được định nghĩa trong main.c).
extern TIM_HandleTypeDef htim2; // Giả sử dùng TIM2 cho scheduler tick
extern IWDG_HandleTypeDef hiwdg; // Handle của Independent Watchdog

// --- ĐỊNH NGHĨA CÁC HÀM ---

void SCH_Init(void) {
    Error_code_G = NO_ERROR;
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        SCH_Delete_Task(i);
    }
}

uint32_t SCH_Add_Task(TaskFunction pFunction, uint32_t DELAY_MS, uint32_t PERIOD_MS) {
    uint32_t taskIndex = 0;

    // Tìm vị trí trống đầu tiên trong mảng task
    while ((taskIndex < SCH_MAX_TASKS) && (SCH_tasks_G[taskIndex].pTask != NULL)) {
        taskIndex++;
    }

    if (taskIndex == SCH_MAX_TASKS) {
        // Mảng task đã đầy, ghi nhận lỗi
        Error_code_G = ERROR_SCH_TOO_MANY_TASKS;
        return SCH_INVALID_TASK;
    }

    // ----- BẮT ĐẦU VÙNG GĂNG (CRITICAL SECTION) -----
    __HAL_TIM_DISABLE_IT(&htim2, TIM_IT_UPDATE);

    // Thêm task mới vào mảng
    SCH_tasks_G[taskIndex].pTask = pFunction;
    SCH_tasks_G[taskIndex].Delay = DELAY_MS / TIME_CYCLE;
    SCH_tasks_G[taskIndex].Period = PERIOD_MS / TIME_CYCLE;
    SCH_tasks_G[taskIndex].RunMe = 0;

    // ----- KẾT THÚC VÙNG GĂNG -----
    __HAL_TIM_ENABLE_IT(&htim2, TIM_IT_UPDATE);

    return taskIndex;
}

uint8_t SCH_Delete_Task(uint32_t taskID) {
    if (taskID >= SCH_MAX_TASKS) {
        Error_code_G = ERROR_SCH_CANNOT_DELETE_TASK;
        return 0; // Thất bại
    }

    // Nếu vị trí đã trống sẵn thì cũng không thành công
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

    return 1; // Thành công
}

void SCH_Update(void) {
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        if (SCH_tasks_G[i].pTask != NULL) {
            if (SCH_tasks_G[i].Delay > 0) {
                SCH_tasks_G[i].Delay--;
            }

            if (SCH_tasks_G[i].Delay == 0) {
                SCH_tasks_G[i].RunMe = 1; // Bật cờ để Dispatcher chạy
                if (SCH_tasks_G[i].Period > 0) {
                    // Nạp lại delay cho lần chạy tiếp theo
                    SCH_tasks_G[i].Delay = SCH_tasks_G[i].Period;
                }
            }
        }
    }
}

void SCH_Dispatch_Tasks(void) {
    for (uint32_t i = 0; i < SCH_MAX_TASKS; i++) {
        if (SCH_tasks_G[i].RunMe > 0) {
            (*SCH_tasks_G[i].pTask)(); // Chạy task
            SCH_tasks_G[i].RunMe = 0;   // Reset cờ

            // Nếu là task chạy một lần, tự động xóa nó đi
            if (SCH_tasks_G[i].Period == 0) {
                SCH_Delete_Task(i);
            }
        }
    }

    // "Cho Watchdog ăn" sau khi đã dispatch xong một lượt
    // Đây là vị trí tốt để refresh, đảm bảo tất cả các task sẵn sàng đều đã được chạy
    HAL_IWDG_Refresh(&hiwdg);
}

uint8_t SCH_Get_Error_Code(void) {
    return Error_code_G;
}
