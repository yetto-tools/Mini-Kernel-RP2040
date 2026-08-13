#ifndef MINIKERNEL_CONSOLE_H
#define MINIKERNEL_CONSOLE_H

#include <stddef.h>

void console_init(void);
void console_write(const char *text);
void console_write_n(const char *data, size_t length);
int console_read_char_nonblocking(char *out_char);

#endif
