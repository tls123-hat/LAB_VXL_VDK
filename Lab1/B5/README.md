## Đề bài
Integrate the 7SEG-LED to the 4 way traffic light. In this case, the 7SEG-LED is used to
display countdown value.
In this exercise, only source code is required to present. The function display7SEG in
previous exercise can be re-used.
## Sche
![](Picture/Led_Green_Red.png)
## Code
### Hàm bổ sung
void display7SEG(int num) { #hàm ở bài 3, không cần ghi lại report 
    uint8_t segPatterns[10] = {
        0x3F, // 0
        0x06, // 1
        0x5B, // 2
        0x4F, // 3
        0x66, // 4
        0x6D, // 5
        0x7D, // 6
        0x07, // 7
        0x7F, // 8
        0x6F  // 9
    };
    if (num >= 0 && num <= 9) {
        uint8_t code = ~segPatterns[num];
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0, (code & 0x01) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_1, (code & 0x02) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_2, (code & 0x04) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_3, (code & 0x08) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_4, (code & 0x10) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_5, (code & 0x20) ? GPIO_PIN_SET : GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_6, (code & 0x40) ? GPIO_PIN_SET : GPIO_PIN_RESET);
    }
}

// Hướng Bắc - Nam: PA5 (Đỏ), PA6 (Vàng), PA7 (Xanh) - Mức 0 SÁNG, Mức 1 TẮT
void setTraffic_NS(int color) { // 1: Đỏ, 2: Vàng, 3: Xanh
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, (color == 1) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, (color == 2) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, (color == 3) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

// Hướng Đông - Tây: PA8 (Đỏ), PA9 (Vàng), PA10 (Xanh) - Mức 0 SÁNG, Mức 1 TẮT
void setTraffic_EW(int color) { // 1: Đỏ, 2: Vàng, 3: Xanh
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_8,  (color == 1) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_9,  (color == 2) ? GPIO_PIN_RESET : GPIO_PIN_SET);
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_10, (color == 3) ? GPIO_PIN_RESET : GPIO_PIN_SET);
}

static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* Bật xung clock */
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOB_CLK_ENABLE();

  /* Tắt toàn bộ đèn ban đầu (Mức 1 là TẮT vì cực Anode treo lên +3.3V) */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7
                          |GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10, GPIO_PIN_SET);

  /* Tắt LED 7 đoạn ban đầu */
  HAL_GPIO_WritePin(GPIOB, GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                          |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6, GPIO_PIN_SET);

  /* Cấu hình các chân PA5 -> PA10 điều khiển đèn giao thông */
  GPIO_InitStruct.Pin = GPIO_PIN_5|GPIO_PIN_6|GPIO_PIN_7
                       |GPIO_PIN_8|GPIO_PIN_9|GPIO_PIN_10;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);

  /* Cấu hình các chân PB0 -> PB6 điều khiển LED 7 đoạn */
  GPIO_InitStruct.Pin = GPIO_PIN_0|GPIO_PIN_1|GPIO_PIN_2|GPIO_PIN_3
                       |GPIO_PIN_4|GPIO_PIN_5|GPIO_PIN_6;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;
  HAL_GPIO_Init(GPIOB, &GPIO_InitStruct);
}
### Hàm while
```
while (1)
    {
        // ==============================================================
        // PHA 1: Bắc-Nam ĐỎ (5s) | Đông-Tây XANH (3s)
        // ==============================================================
        setTraffic_NS(1); // Bắc-Nam: ĐỎ
        setTraffic_EW(3); // Đông-Tây: XANH

        display7SEG(5);
        HAL_Delay(1000);

        display7SEG(4);
        HAL_Delay(1000);

        display7SEG(3);
        HAL_Delay(1000);

        // ==============================================================
        // PHA 2: Bắc-Nam ĐỎ (tiếp 2s) | Đông-Tây VÀNG (2s)
        // ==============================================================
        setTraffic_NS(1); // Bắc-Nam: Vẫn ĐỎ
        setTraffic_EW(2); // Đông-Tây: chuyển sang VÀNG

        display7SEG(2);
        HAL_Delay(1000);

        display7SEG(1);
        HAL_Delay(1000);

        // ==============================================================
        // PHA 3: Bắc-Nam XANH (3s) | Đông-Tây ĐỎ (5s)
        // ==============================================================
        setTraffic_NS(3); // Bắc-Nam: XANH
        setTraffic_EW(1); // Đông-Tây: ĐỎ

        display7SEG(3);
        HAL_Delay(1000);

        display7SEG(2);
        HAL_Delay(1000);

        display7SEG(1);
        HAL_Delay(1000);

        // ==============================================================
        // PHA 4: Bắc-Nam VÀNG (2s) | Đông-Tây ĐỎ (tiếp 2s)
        // ==============================================================
        setTraffic_NS(2); // Bắc-Nam: VÀNG
        setTraffic_EW(1); // Đông-Tây: Vẫn ĐỎ

        display7SEG(2);
        HAL_Delay(1000);

        display7SEG(1);
        HAL_Delay(1000);

      /* USER CODE END WHILE */
    }