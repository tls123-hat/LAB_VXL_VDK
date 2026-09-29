## Đề bài
Implement a function named setNumberOnClock(intnum). The input for this function is from 0 to 11 and an appropriate LED is turn on. Present the sourcecode of this function.
## Code report
### Hàm bổ trợ
// 12 bit tương ứng 12 LED.
// Ban đầu 0x0FFF (12 bit đều bằng 1 -> Tắt hết vì LED Anode chung)
uint16_t state = 0x0FFF;

// Mảng 12 chân tương ứng với 12 vị trí từ 0 đến 11
const uint16_t clock_pins[12] = {
    GPIO_PIN_4,  GPIO_PIN_5,  GPIO_PIN_6,  GPIO_PIN_7,
    GPIO_PIN_8,  GPIO_PIN_9,  GPIO_PIN_10, GPIO_PIN_11,
    GPIO_PIN_12, GPIO_PIN_13, GPIO_PIN_14, GPIO_PIN_15
};

// Hàm cập nhật trạng thái biến state ra 12 chân LED
void stateUpdate(void) {
    for (int i = 0; i < 12; i++) {
        // Bit = 1 -> SET (Tắt), Bit = 0 -> RESET (Sáng)
        HAL_GPIO_WritePin(GPIOA, clock_pins[i], (state & (1 << i)) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}
### Hàm chính
```
void setNumberOnClock(int num) {
    if (num >= 0 && num <= 11) {
        state &= ~(1 << num); // Xóa bit num về 0 để bật sáng LED
        stateUpdate();
    }
}