#ifndef MINIKERNEL_DISPLAY_H
#define MINIKERNEL_DISPLAY_H

#include <stdint.h>

typedef struct {
    int (*init)(void);
    int (*clear)(void);
    int (*write_text)(uint16_t x, uint16_t y, const char *text);
    int (*set_enabled)(int enabled);
} display_driver_t;

void display_init(void);
void display_set_driver(const display_driver_t *driver);
void display_show_status(const char *line1, const char *line2);

#endif
