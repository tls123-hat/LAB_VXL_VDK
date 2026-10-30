#ifndef INC_GLOBAL_H_
#define INC_GLOBAL_H_

#include "main.h"

/* --- CẤU HÌNH THỜI GIAN & SỐ LƯỢNG PHẦN CỨNG --- */
#define TIMER_CYCLE             10  // Chu kỳ ngắt Timer2: 10ms
#define NO_OF_BUTTONS           3   // 3 nút nhấn: MODE, MODIFY, SET
#define NO_OF_TIMERS            4   // Số lượng Software Timer

/* --- ĐỊNH NGHĨA CHỈ SỐ NÚT NHẤN --- */
#define BTN_MODE                0   // Nút 1: Chọn Mode
#define BTN_MODIFY              1   // Nút 2: Tăng thời gian (1 - 99)
#define BTN_SET                 2   // Nút 3: Lưu giá trị

/* --- ĐỊNH NGHĨA CHỈ SỐ EVENT SOFTWARE TIMER (TIMER EVENTS) --- */
#define TIMER_TRAFFIC_1S        0   // Chu kỳ 1000ms đếm lùi thời gian đèn
#define TIMER_7SEG_SCAN         1   // Chu kỳ 50ms quét 4 LED 7 đoạn
#define TIMER_BLINK_2HZ         2   // Chu kỳ 250ms (T = 500ms -> 2Hz) chớp tắt LED
#define TIMER_AUTO_INC          3   // Chu kỳ 500ms tự động tăng khi giữ nút > 1s

/* --- 1. ĐỊNH NGHĨA STATE CHO NÚT NHẤN (BUTTON FSM) --- */
typedef enum {
    BUTTON_RELEASED = 0,
    BUTTON_PRESSED,
    BUTTON_PRESSED_MORE_THAN_1_SECOND
} ButtonState;

/* --- 2. ĐỊNH NGHĨA STATE CHO CHẾ ĐỘ HỆ THỐNG (SYSTEM MODE FSM) --- */
typedef enum {
    INIT_SYSTEM = 0,
    MODE_1_NORMAL,
    MODE_2_MODIFY_RED,
    MODE_3_MODIFY_AMBER,
    MODE_4_MODIFY_GREEN
} SystemState;

/* --- 3. ĐỊNH NGHĨA STATE CHO ĐÈN GIAO THÔNG Ở MODE 1 --- */
typedef enum {
    AUTO_RED_GREEN = 0,
    AUTO_RED_AMBER,
    AUTO_GREEN_RED,
    AUTO_AMBER_RED,
    MODE_1_RED_GREEN = 0,
    MODE_1_RED_AMBER = 1,
    MODE_1_GREEN_RED = 2,
    MODE_1_AMBER_RED = 3
} TrafficAutoState;

/* --- 4. ĐỊNH NGHĨA EVENT TỪ NÚT NHẤN (BUTTON EVENTS) --- */
typedef enum {
    EVENT_NONE = 0,
    EVENT_MODE_PRESS,
    EVENT_MODIFY_PRESS,
    EVENT_SET_PRESS
} SystemEvent;

/* --- BIẾN TOÀN CỤC --- */
extern SystemState system_state;
extern TrafficAutoState traffic_state;
extern SystemEvent current_event;

extern int time_red;
extern int time_amber;
extern int time_green;

extern int temp_value;
extern int temp_val;

extern int road1_counter;
extern int road2_counter;

extern int led_buffer[4];
extern int index_led;

#endif /* INC_GLOBAL_H_ */
