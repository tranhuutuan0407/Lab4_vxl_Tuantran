/*
 * scheduler.h
 *
 *  Created on: 10 Nov 2025
 *      Author: Your Name
 *      Reviewer: Prof. Hung, HCMUT
 *
 *  Description:
 *  Header file for a cooperative task scheduler with error reporting and watchdog support.
 */

#ifndef INC_SCHEDULER_H_
#define INC_SCHEDULER_H_

#include <stdint.h>
#include "main.h" // Cần thiết để có các định nghĩa HAL

//----- CÁC ĐỊNH NGHĨA CẤU HÌNH -----

// Số lượng task tối đa mà bộ lập lịch có thể quản lý.
#define SCH_MAX_TASKS      (10)

// Chu kỳ tick của timer hệ thống (tính bằng mili-giây).
// GIÁ TRỊ NÀY PHẢI KHỚP VỚI CẤU HÌNH TIMER TRONG main.c
#define TIME_CYCLE         (10)


//----- CÁC ĐỊNH NGHĨA KIỂU DỮ LIỆU -----

// Định nghĩa kiểu con trỏ hàm cho các task.
typedef void (*TaskFunction)(void);

// Cấu trúc dữ liệu để lưu thông tin của một task.
typedef struct {
    TaskFunction pTask;   // Con trỏ đến hàm của task. NULL nếu slot trống.
    uint32_t     Delay;   // Bộ đếm thời gian trễ (tính bằng tick).
    uint32_t     Period;  // Chu kỳ lặp lại (tính bằng tick). 0 = chạy một lần.
    uint8_t      RunMe;   // Cờ báo hiệu task sẵn sàng chạy.
    // TaskID có thể được suy ra từ chỉ số mảng nên không cần lưu lại.
} sTask;


//----- CÁC MÃ LỖI VÀ GIÁ TRỊ TRẢ VỀ -----

// Giá trị trả về bởi SCH_Add_Task khi thất bại.
#define SCH_INVALID_TASK   (SCH_MAX_TASKS)

// Các mã lỗi được ghi nhận bởi bộ lập lịch.
#define NO_ERROR                          (0)
#define ERROR_SCH_TOO_MANY_TASKS          (1)
#define ERROR_SCH_CANNOT_DELETE_TASK      (2)
// Thêm các mã lỗi khác nếu cần...
#define ERROR_SCH_TASK_HOOK_FAILED        (3)


//----- KHAI BÁO NGUYÊN MẪU CÁC HÀM CÔNG KHAI (PUBLIC API) -----

/**
 * @brief  Khởi tạo bộ lập lịch.
 */
void SCH_Init(void);

/**
 * @brief  Thêm một task vào lịch trình.
 * @param  pFunction Con trỏ đến hàm của task.
 * @param  DELAY_MS  Thời gian trễ ban đầu (tính bằng mili-giây).
 * @param  PERIOD_MS Chu kỳ lặp lại (tính bằng mili-giây). 0 = chạy 1 lần.
 * @retval ID của task vừa được thêm, hoặc SCH_INVALID_TASK nếu thất bại.
 */
uint32_t SCH_Add_Task(TaskFunction pFunction, uint32_t DELAY_MS, uint32_t PERIOD_MS);

/**
 * @brief  Cập nhật trạng thái của tất cả các task (được gọi trong ngắt timer).
 */
void SCH_Update(void);

/**
 * @brief  Thực thi các task đã sẵn sàng (được gọi trong while(1)).
 */
void SCH_Dispatch_Tasks(void);

/**
 * @brief  Xóa một task khỏi lịch trình.
 * @param  taskID ID của task cần xóa.
 * @retval 1 nếu thành công, 0 nếu thất bại.
 */
uint8_t SCH_Delete_Task(uint32_t taskID);

/**
 * @brief  Lấy mã lỗi cuối cùng được ghi nhận.
 * @retval Mã lỗi hiện tại.
 */
uint8_t SCH_Get_Error_Code(void);


#endif /* INC_SCHEDULER_H_ */
