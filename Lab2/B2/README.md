## Đề bài
Blink the two LEDs every second. Meanwhile, number 3 is displayed on the third seven
segment and number 0 is displayed on the last one (to present 12 hour and a half). The
switching time for each seven segment LED is also a half of second (500ms). Implement
yourcode in the timer interrupt function.
Report1: Capture yours chematic fromProteus and show in the report.
Report2: Present your source code in the HAL_TIM_PeriodElapsedCallback function.
Short question: What is the frequency of the scanning process?

## Report1
![alt text](RESULT.png)
## Report2
```
void HAL_TIM_PeriodElapsedCallback(TIM_HandleTypeDef *htim) {
    if (htim->Instance == TIM2) {
        counter1--;
        counter2--;
        if (counter1 <= 0) {
            counter1 = 100;
            timer1_flagh = 1;
        }
        if (counter2 <= 0) {
        	counter2 = 50;
        	timer2_flagh = 1;
        }
    }
}

## Report3
??? scanning