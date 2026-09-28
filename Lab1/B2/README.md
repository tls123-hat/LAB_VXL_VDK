## Đề bài
![alt text](Picture/Ex2.png)

## Ảnh
![alt text](Picture/Led_Green.png)
## Code

### Hàm bổ sung
static void MX_GPIO_Init(void)
{
  GPIO_InitTypeDef GPIO_InitStruct = {0};

  /* 1. Bật xung nhịp Clock cho ngoại vi GPIOA */
  __HAL_RCC_GPIOA_CLK_ENABLE();

  /* 2. Cài đặt mức logic đầu ra ban đầu là HIGH (Mức 1 = TẮT LED đối với mạch Active LOW) */
  HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7, GPIO_PIN_SET);

  /* 3. Cấu hình các chân PA5, PA6, PA7 làm ngõ ra Output Push-Pull */
  GPIO_InitStruct.Pin = GPIO_PIN_5 | GPIO_PIN_6 | GPIO_PIN_7;
  GPIO_InitStruct.Mode = GPIO_MODE_OUTPUT_PP;
  GPIO_InitStruct.Pull = GPIO_NOPULL;
  GPIO_InitStruct.Speed = GPIO_SPEED_FREQ_LOW;

  /* 4. Khởi tạo ngoại vi với cấu hình trên */
  HAL_GPIO_Init(GPIOA, &GPIO_InitStruct);
}

### Hàm while
MX_GPIO_Init();
while (1)
{
    /* Giai đoạn 1: ĐÈN ĐỎ SÁNG (5 giây) - PA5 = 0, PA6 = 1, PA7 = 1 */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET); // BẬT Đỏ
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);   // TẮT Vàng
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);   // TẮT Xanh
    HAL_Delay(5000);
    /* Giai đoạn 2: ĐÈN XANH SÁNG (3 giây) - PA5 = 1, PA6 = 1, PA7 = 0 */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);   // TẮT Đỏ
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);   // TẮT Vàng
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_RESET); // BẬT Xanh
    HAL_Delay(3000);
    /* Giai đoạn 3: ĐÈN VÀNG SÁNG (2 giây) - PA5 = 1, PA6 = 0, PA7 = 1 */
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);   // TẮT Đỏ
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_RESET); // BẬT Vàng
    HAL_GPIO_WritePin(GPIOA, GPIO_PIN_7, GPIO_PIN_SET);   // TẮT Xanh
    HAL_Delay(2000);
}

