#ifndef MINIKERNEL_CONSOLE_H
#define MINIKERNEL_CONSOLE_H

#include <stddef.h>

/** Inicializa UART0 con la configuración de consola definida por el driver. */
void console_init(void);

/** Escribe una cadena terminada en cero. Un puntero nulo no produce salida. */
void console_write(const char *text);

/** Escribe exactamente @p length bytes; no agrega terminadores. */
void console_write_n(const char *data, size_t length);

/**
 * Intenta leer un carácter sin esperar.
 *
 * @param[out] out_char Destino del carácter recibido.
 * @return 1 si se recibió un carácter; 0 si no hay datos o el destino es nulo.
 */
int console_read_char_nonblocking(char *out_char);

#endif
