## Đề bài
Thefirstexerciseshowhowto interfaceformultiplesevensegmentLEDstoSTM32F103C6
micro-controller (MCU). Seven segment displays are common anode type, meaning that
the anode of all LEDs are tied together as a single terminal and cathodes are left alone as
individual pins.
In order to save the resource of the MCU, individual cathode pins from all the seven seg
ment LEDs are connected together, and connect to 7 pins of the MCU. These pins are
popular knownasthesignalpins. Meanwhile,theanodepinofeachsevensegmentLEDs
are controlled under a power enabling circuit, for instance, an PNP transistor. At a given
time, only one seven segment LED is turned on. However, if the delay is small enough, it
seemsthat all LEDs are enabling.
Implement the circuit simulation in Proteus with two 7-SEGMENT LEDs as following:
![alt text](Picture/B1.png)
Students are proposedtouse thefunctiondisplay7SEG(intnum)intheLab1inthisexer
cise. Implement the source code intheinterrupt callback function to display number "1"
on the first seven segment and number "2" for second one. The switching time between 2 LEDs is half of second.
Report1: Capture yourschematic fromProteus andshowinthereport.
Report2: Present your source code in the HAL_TIM_PeriodElapsedCallback function.
Short question: Whatis the frequency of the scanning process?
## Report1:
![alt text](Picture/Sche.png)
## Report2:
/* USER CODE BEGIN 4 */
```
int counter_led = 50;
int led_index = 0;
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim)
{
    if (htim->Instance == TIM2) {
        counter_led--;
        if (counter_led <= 0) {
            counter_led = 50; // Reset lại mốc 500ms

            // Chuyển đổi qua lại giữa LED 1 và LED 2
            led_index = 1 - led_index;
        }

        // Quét LED theo index mỗi chu kỳ ngắt 10ms
        if (led_index == 0) {
            // Tắt LED 2 (EN1 mức cao vì dùng PNP), Bật LED 1 (EN0 mức thấp)
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);   // EN1 = 1 (Tắt LED 2)
            display7SEG(1);                                       // �?ưa mã số 1 ra chân dữ liệu PB0-PB6
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET); // EN0 = 0 (Bật LED 1)
        } else {
            // Tắt LED 1 (EN0 mức cao), Bật LED 2 (EN1 mức thấp)
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);   // EN0 = 1 (Tắt LED 1)
            display7SEG(2);                                       // �?ưa mã số 2 ra chân dữ liệu PB0-PB6
            HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // EN1 = 0 (Bật LED 2)
        }
    }
}
/* USER CODE END 4 */
```
## Short question:
 The switching time between 2 LEDs is 0.5s so the frequency of the scaning process is 1 Hz