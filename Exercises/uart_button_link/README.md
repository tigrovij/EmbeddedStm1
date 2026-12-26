# STM32 UART button link

For wiring and behavior, see `Exercises/uart_button_link/README.md` in the ESP32 repository.

1. Copy this folder's stm32_start.ioc over the root stm32_start.ioc and
   generate code in CubeMX. It configures USART1 at 115200 8N1 with the
   USART1 interrupt enabled, PA0 as the button, and PA5 as the LED.
2. In the root CMakeLists.txt, add Exercises/uart_button_link/uart_button_link.c
   to target_sources and Exercises/uart_button_link to target_include_directories.
3. Include "uart_button_link.h" in the Includes USER CODE block of main.c.
4. Call uart_button_link_init(&huart1); in USER CODE block 2.
5. Call uart_button_link_process(); and HAL_Delay(1U); in USER CODE block 3.
6. Forward the HAL receive callback in USER CODE block 4:

~~~c
void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart)
{
    uart_button_link_rx_complete(huart);
}
~~~
