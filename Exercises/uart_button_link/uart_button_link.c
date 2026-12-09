#include "uart_button_link.h"
#include "uart_link_logic.h"
#include "main.h"

static UART_HandleTypeDef *link_uart;
static button_debounce_t button;
static uint8_t received_byte;

void uart_button_link_init(UART_HandleTypeDef *uart)
{
    link_uart = uart;
    /* The external LED on PA5 is active high. Start with it off. */
    HAL_GPIO_WritePin(LAB_LED_GPIO_Port, LAB_LED_Pin, GPIO_PIN_RESET);
    button = (button_debounce_t){0};
    if (HAL_UART_Receive_IT(link_uart, &received_byte, 1U) != HAL_OK)
    {
        Error_Handler();
    }
}

void uart_button_link_rx_complete(UART_HandleTypeDef *uart)
{
    if (uart != link_uart)
    {
        return;
    }
    if (received_byte == UART_LINK_TOGGLE_COMMAND)
    {
        HAL_GPIO_TogglePin(LAB_LED_GPIO_Port, LAB_LED_Pin);
    }
    /* Rearm immediately; never send a response to an incoming toggle. */
    (void)HAL_UART_Receive_IT(link_uart, &received_byte, 1U);
}

void uart_button_link_process(void)
{
    /* HAL stops interrupt reception after an overrun. Resume on the next poll. */
    if (link_uart->RxState == HAL_UART_STATE_READY)
    {
        (void)HAL_UART_Receive_IT(link_uart, &received_byte, 1U);
    }

    const bool pressed = HAL_GPIO_ReadPin(LAB_BUTTON_GPIO_Port, LAB_BUTTON_Pin)
                         == GPIO_PIN_RESET;
    if (button_debounce_pressed(&button, pressed, HAL_GetTick()))
    {
        uint8_t command = UART_LINK_TOGGLE_COMMAND;
        if (HAL_UART_Transmit(link_uart, &command, 1U, 10U) != HAL_OK)
        {
            Error_Handler();
        }
    }
}
