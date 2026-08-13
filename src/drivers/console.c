#include "drivers/console.h"

#include "hardware/gpio.h"
#include "hardware/uart.h"

#define CONSOLE_UART uart0
#define CONSOLE_BAUD_RATE 115200U
#define CONSOLE_TX_PIN 0U
#define CONSOLE_RX_PIN 1U

void console_init(void)
{
    (void)uart_init(CONSOLE_UART, CONSOLE_BAUD_RATE);
    gpio_set_function(CONSOLE_TX_PIN, GPIO_FUNC_UART);
    gpio_set_function(CONSOLE_RX_PIN, GPIO_FUNC_UART);
    uart_set_format(CONSOLE_UART, 8U, 1U, UART_PARITY_NONE);
    uart_set_fifo_enabled(CONSOLE_UART, true);
}

void console_write(const char *text)
{
    if (text == NULL) {
        return;
    }

    uart_puts(CONSOLE_UART, text);
}

void console_write_n(const char *data, size_t length)
{
    if (data == NULL || length == 0U) {
        return;
    }

    uart_write_blocking(CONSOLE_UART, (const uint8_t *)data, length);
}

int console_read_char_nonblocking(char *out_char)
{
    if (out_char == NULL || !uart_is_readable(CONSOLE_UART)) {
        return 0;
    }

    *out_char = (char)uart_getc(CONSOLE_UART);
    return 1;
}
