#include "input_process.h"
#include "input_reading.h"
#include "led_display.h"
#include "software_timer.h"

static ButtonState buttonState[NO_OF_BUTTONS] = {
    BUTTON_RELEASED, BUTTON_RELEASED, BUTTON_RELEASED
};

// Hàm tự động cân bằng: time_red = time_green + time_amber (trong giới hạn 1..99)
static void autoBalanceTrafficTime(SystemState modified_mode) {
    switch (modified_mode) {
        case MODE_2_MODIFY_RED:
            // Đèn Đỏ tối thiểu phải bằng 2s để Đèn Xanh (>= 1s) + Đèn Vàng (>= 1s)
            if (time_red < 2) {
                time_red = 2;
            }
            if (time_red > time_amber) {
                time_green = time_red - time_amber;
            } else {
                // Nếu chỉnh Đỏ nhỏ hơn hoặc bằng Vàng hiện tại -> đặt lại Vàng = 1s
                time_amber = 1;
                time_green = time_red - time_amber;
            }
            temp_value = time_red;
            break;

        case MODE_3_MODIFY_AMBER:
            // Chừa tối thiểu 1s cho đèn Xanh khi tổng không vượt quá 99s
            if (time_amber >= 99) {
                time_amber = 98;
            }
            if (time_green + time_amber > 99) {
                time_red = 99;
                time_green = time_red - time_amber;
            } else {
                time_red = time_green + time_amber;
            }
            temp_value = time_amber;
            break;

        case MODE_4_MODIFY_GREEN:
            // Chừa tối thiểu 1s cho đèn Vàng khi tổng không vượt quá 99s
            if (time_green >= 99) {
                time_green = 98;
            }
            if (time_green + time_amber > 99) {
                time_red = 99;
                time_amber = time_red - time_green;
            } else {
                time_red = time_green + time_amber;
            }
            temp_value = time_green;
            break;

        default:
            break;
    }
}

// Hàm khởi tạo lại thông số khi vào Mode 1 (Normal Mode)
static void enterMode1Normal(void) {
    system_state = MODE_1_NORMAL;
    traffic_state = AUTO_RED_GREEN;

    road1_counter = time_red;
    road2_counter = time_green;

    setTrafficLightRoad1(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET); // Đ1: Đỏ
    setTrafficLightRoad2(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET); // Đ2: Xanh

    updateClockBuffer(road1_counter, road2_counter);
    setTimer(TIMER_TRAFFIC_1S, 1000);
}

// 1. FSM đọc trạng thái 3 nút nhấn và sinh Event (current_event)
static void fsm_button_event_generator(void) {
    for (int i = 0; i < NO_OF_BUTTONS; i++) {
        switch (buttonState[i]) {
            case BUTTON_RELEASED:
                if (is_button_pressed(i)) {
                    buttonState[i] = BUTTON_PRESSED;
                    if (i == BTN_MODE)   current_event = EVENT_MODE_PRESS;
                    if (i == BTN_MODIFY) current_event = EVENT_MODIFY_PRESS;
                    if (i == BTN_SET)    current_event = EVENT_SET_PRESS;
                }
                break;

            case BUTTON_PRESSED:
                if (!is_button_pressed(i)) {
                    buttonState[i] = BUTTON_RELEASED;
                } else {
                    if (is_button_pressed_1s(i)) {
                        buttonState[i] = BUTTON_PRESSED_MORE_THAN_1_SECOND;
                        if (i == BTN_MODIFY) {
                            setTimer(TIMER_AUTO_INC, 500);
                        }
                    }
                }
                break;

            case BUTTON_PRESSED_MORE_THAN_1_SECOND:
                if (!is_button_pressed(i)) {
                    buttonState[i] = BUTTON_RELEASED;
                } else {
                    if (i == BTN_MODIFY && isTimerExpired(TIMER_AUTO_INC)) {
                        current_event = EVENT_MODIFY_PRESS;
                        setTimer(TIMER_AUTO_INC, 500);
                    }
                }
                break;
        }
    }
}

// 2. FSM điều khiển đèn giao thông tự động ở Mode 1
static void fsm_traffic_normal_run(void) {
    if (isTimerExpired(TIMER_TRAFFIC_1S)) {
        road1_counter--;
        road2_counter--;

        switch (traffic_state) {
            case AUTO_RED_GREEN:
                if (road2_counter <= 0) {
                    traffic_state = AUTO_RED_AMBER;
                    road2_counter = time_amber;
                    setTrafficLightRoad1(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET); // Đ1: Đỏ
                    setTrafficLightRoad2(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET); // Đ2: Vàng
                }
                break;

            case AUTO_RED_AMBER:
                if (road2_counter <= 0 || road1_counter <= 0) {
                    traffic_state = AUTO_GREEN_RED;
                    road1_counter = time_green;
                    road2_counter = time_red;
                    setTrafficLightRoad1(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET); // Đ1: Xanh
                    setTrafficLightRoad2(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET); // Đ2: Đỏ
                }
                break;

            case AUTO_GREEN_RED:
                if (road1_counter <= 0) {
                    traffic_state = AUTO_AMBER_RED;
                    road1_counter = time_amber;
                    setTrafficLightRoad1(GPIO_PIN_RESET, GPIO_PIN_SET, GPIO_PIN_RESET); // Đ1: Vàng
                    setTrafficLightRoad2(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET); // Đ2: Đỏ
                }
                break;

            case AUTO_AMBER_RED:
                if (road1_counter <= 0 || road2_counter <= 0) {
                    traffic_state = AUTO_RED_GREEN;
                    road1_counter = time_red;
                    road2_counter = time_green;
                    setTrafficLightRoad1(GPIO_PIN_SET, GPIO_PIN_RESET, GPIO_PIN_RESET); // Đ1: Đỏ
                    setTrafficLightRoad2(GPIO_PIN_RESET, GPIO_PIN_RESET, GPIO_PIN_SET); // Đ2: Xanh
                }
                break;
        }

        updateClockBuffer(road1_counter, road2_counter);
        setTimer(TIMER_TRAFFIC_1S, 1000);
    }
}

// 3. FSM chính của hệ thống (Quản lý 4 Mode & Quét LED 7 đoạn)
void fsm_for_input_process(void) {
    fsm_button_event_generator();

    // Quét 4 LED 7 đoạn định kỳ mỗi 50ms
    if (isTimerExpired(TIMER_7SEG_SCAN)) {
        update7SEG(index_led);
        index_led = (index_led + 1) % 4;
        setTimer(TIMER_7SEG_SCAN, 250);
    }

    switch (system_state) {
        case INIT_SYSTEM:
            clearAllTrafficLeds();
            setTimer(TIMER_7SEG_SCAN, 250);
            update7SEG(0);
            enterMode1Normal();
            break;

        /* ==================== MODE 1: NORMAL MODE ==================== */
        case MODE_1_NORMAL:
            fsm_traffic_normal_run();

            if (current_event == EVENT_MODE_PRESS) {
                current_event = EVENT_NONE;
                system_state = MODE_2_MODIFY_RED;
                temp_value = time_red;
                clearAllTrafficLeds();
                updateClockBuffer(temp_value, 2);
                setTimer(TIMER_BLINK_2HZ, 250);
            }
            break;

        /* ==================== MODE 2: MODIFY RED LEDS ==================== */
        case MODE_2_MODIFY_RED:
            if (isTimerExpired(TIMER_BLINK_2HZ)) {
                toggleAllRedLeds();
                setTimer(TIMER_BLINK_2HZ, 250);
            }

            if (current_event == EVENT_MODE_PRESS) {
                current_event = EVENT_NONE;
                system_state = MODE_3_MODIFY_AMBER;
                temp_value = time_amber;
                clearAllTrafficLeds();
                updateClockBuffer(temp_value, 3);
                setTimer(TIMER_BLINK_2HZ, 250);
            } else if (current_event == EVENT_MODIFY_PRESS) {
                current_event = EVENT_NONE;
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(temp_value, 2);
            } else if (current_event == EVENT_SET_PRESS) {
                current_event = EVENT_NONE;
                time_red = temp_value;
                autoBalanceTrafficTime(MODE_2_MODIFY_RED);
                updateClockBuffer(temp_value, 2);
            }
            break;

        /* ==================== MODE 3: MODIFY AMBER LEDS ==================== */
        case MODE_3_MODIFY_AMBER:
            if (isTimerExpired(TIMER_BLINK_2HZ)) {
                toggleAllAmberLeds();
                setTimer(TIMER_BLINK_2HZ, 250);
            }

            if (current_event == EVENT_MODE_PRESS) {
                current_event = EVENT_NONE;
                system_state = MODE_4_MODIFY_GREEN;
                temp_value = time_green;
                clearAllTrafficLeds();
                updateClockBuffer(temp_value, 4);
                setTimer(TIMER_BLINK_2HZ, 250);
            } else if (current_event == EVENT_MODIFY_PRESS) {
                current_event = EVENT_NONE;
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(temp_value, 3);
            } else if (current_event == EVENT_SET_PRESS) {
                current_event = EVENT_NONE;
                time_amber = temp_value;
                autoBalanceTrafficTime(MODE_3_MODIFY_AMBER);
                updateClockBuffer(temp_value, 3);
            }
            break;

        /* ==================== MODE 4: MODIFY GREEN LEDS ==================== */
        case MODE_4_MODIFY_GREEN:
            if (isTimerExpired(TIMER_BLINK_2HZ)) {
                toggleAllGreenLeds();
                setTimer(TIMER_BLINK_2HZ, 250);
            }

            if (current_event == EVENT_MODE_PRESS) {
                current_event = EVENT_NONE;
                enterMode1Normal();
            } else if (current_event == EVENT_MODIFY_PRESS) {
                current_event = EVENT_NONE;
                temp_value++;
                if (temp_value > 99) temp_value = 1;
                updateClockBuffer(temp_value, 4);
            } else if (current_event == EVENT_SET_PRESS) {
                current_event = EVENT_NONE;
                time_green = temp_value;
                autoBalanceTrafficTime(MODE_4_MODIFY_GREEN);
                updateClockBuffer(temp_value, 4);
            }
            break;

        default:
            system_state = INIT_SYSTEM;
            break;
    }

    current_event = EVENT_NONE;
}
