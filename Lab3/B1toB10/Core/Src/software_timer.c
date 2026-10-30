#include "software_timer.h"
#include "input_reading.h"

static int timer_counter[NO_OF_TIMERS] = {0};
int timer_flag[NO_OF_TIMERS]    = {0};

void setTimer(int index, int duration_ms) {
    if (index < 0 || index >= NO_OF_TIMERS) return;
    timer_counter[index] = duration_ms / TIMER_CYCLE;
    timer_flag[index] = 0;
}

int isTimerExpired(int index) {
    if (index < 0 || index >= NO_OF_TIMERS) return 0;
    if (timer_flag[index] == 1) {
        timer_flag[index] = 0; // Tự động xóa cờ khi đã đọc sự kiện
        return 1;
    }
    return 0;
}

void timerRun(void) {
    for (int i = 0; i < NO_OF_TIMERS; i++) {
        if (timer_counter[i] > 0) {
            timer_counter[i]--;
            if (timer_counter[i] <= 0) {
                timer_flag[i] = 1;
            }
        }
    }
}

// Hàm Callback ngắt Timer 2 (gọi mỗi 10ms)
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        timerRun();
        button_reading();
    }
}
