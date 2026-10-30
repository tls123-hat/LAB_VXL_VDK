#include "led_display.h"

// Mã hiển thị LED 7 đoạn Anode chung (0: Sáng, 1: Tắt)
static const uint8_t seg7_table[10] = {
    0x40, // 0: 0b1000000
    0x79, // 1: 0b1111001
    0x24, // 2: 0b0100100
    0x30, // 3: 0b0110000
    0x19, // 4: 0b0011001
    0x12, // 5: 0b0010010
    0x02, // 6: 0b0000010
    0x78, // 7: 0b1111000
    0x00, // 8: 0b0000000
    0x10  // 9: 0b0010000
};

void clearAllTrafficLeds(void) {
    HAL_GPIO_WritePin(GPIOA, RED1_Pin | AMBER1_Pin | GREEN1_Pin |
                             RED2_Pin | AMBER2_Pin | GREEN2_Pin, GPIO_PIN_RESET);
}

void setTrafficLightRoad1(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green) {
    HAL_GPIO_WritePin(RED1_GPIO_Port, RED1_Pin, red);
    HAL_GPIO_WritePin(AMBER1_GPIO_Port, AMBER1_Pin, amber);
    HAL_GPIO_WritePin(GREEN1_GPIO_Port, GREEN1_Pin, green);
}

void setTrafficLightRoad2(GPIO_PinState red, GPIO_PinState amber, GPIO_PinState green) {
    HAL_GPIO_WritePin(RED2_GPIO_Port, RED2_Pin, red);
    HAL_GPIO_WritePin(AMBER2_GPIO_Port, AMBER2_Pin, amber);
    HAL_GPIO_WritePin(GREEN2_GPIO_Port, GREEN2_Pin, green);
}

// Chớp tắt các LED theo Mode (tần số 2Hz khi gọi mỗi 250ms)
void toggleAllRedLeds(void) {
    HAL_GPIO_TogglePin(RED1_GPIO_Port, RED1_Pin);
    HAL_GPIO_TogglePin(RED2_GPIO_Port, RED2_Pin);
}

void toggleAllAmberLeds(void) {
    HAL_GPIO_TogglePin(AMBER1_GPIO_Port, AMBER1_Pin);
    HAL_GPIO_TogglePin(AMBER2_GPIO_Port, AMBER2_Pin);
}

void toggleAllGreenLeds(void) {
    HAL_GPIO_TogglePin(GREEN1_GPIO_Port, GREEN1_Pin);
    HAL_GPIO_TogglePin(GREEN2_GPIO_Port, GREEN2_Pin);
}

void display7SEG(int num) {
    if (num < 0 || num > 9) num = 0;
    uint8_t code = seg7_table[num];

    HAL_GPIO_WritePin(SEG0_GPIO_Port, SEG0_Pin, (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG1_GPIO_Port, SEG1_Pin, (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG2_GPIO_Port, SEG2_Pin, (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG3_GPIO_Port, SEG3_Pin, (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG4_GPIO_Port, SEG4_Pin, (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG5_GPIO_Port, SEG5_Pin, (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    HAL_GPIO_WritePin(SEG6_GPIO_Port, SEG6_Pin, (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
}

void update7SEG(int index) {
    // Tắt toàn bộ EN0..EN3 trước khi bật LED tiếp theo để chống lem sáng
    HAL_GPIO_WritePin(GPIOA, EN0_Pin | EN1_Pin | EN2_Pin | EN3_Pin, GPIO_PIN_SET);

    switch (index) {
        case 0:
            display7SEG(led_buffer[0]);
            HAL_GPIO_WritePin(EN0_GPIO_Port, EN0_Pin, GPIO_PIN_RESET);
            break;
        case 1:
            display7SEG(led_buffer[1]);
            HAL_GPIO_WritePin(EN1_GPIO_Port, EN1_Pin, GPIO_PIN_RESET);
            break;
        case 2:
            display7SEG(led_buffer[2]);
            HAL_GPIO_WritePin(EN2_GPIO_Port, EN2_Pin, GPIO_PIN_RESET);
            break;
        case 3:
            display7SEG(led_buffer[3]);
            HAL_GPIO_WritePin(EN3_GPIO_Port, EN3_Pin, GPIO_PIN_RESET);
            break;
        default:
            break;
    }
}

// Cập nhật 2 cặp số (val1 hiển thị trên EN0-EN1, val2 hiển thị trên EN2-EN3)
void updateClockBuffer(int val1, int val2) {
    led_buffer[0] = val1 / 10;
    led_buffer[1] = val1 % 10;
    led_buffer[2] = val2 / 10;
    led_buffer[3] = val2 % 10;
}
