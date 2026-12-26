#include "console.h"

#include <stdint.h>
#include <string.h>

#define CONSOLE_TX_TIMEOUT_MS 100U

static UART_HandleTypeDef *console_uart;

/* Прив'язує UART, через який передаватимуться повідомлення. */
void console_init(UART_HandleTypeDef *uart)
{
    console_uart = uart;
}

/* Перевіряє текст і передає його через UART з обмеженим таймаутом. */
bool console_write(const char *text)
{
    if (console_uart == NULL || text == NULL)
    {
        return false;
    }

    const size_t length = strlen(text);
    if (length > UINT16_MAX)
    {
        return false;
    }

    if (length == 0U)
    {
        return true;
    }

    return HAL_UART_Transmit(console_uart, (const uint8_t *)text,
                             (uint16_t)length, CONSOLE_TX_TIMEOUT_MS) == HAL_OK;
}
