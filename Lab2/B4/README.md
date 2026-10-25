DÙng chung code với B3, đổi couter
## Report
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
        	counter2 = 25;
        	timer2_flagh = 1;
        }
    }
}
