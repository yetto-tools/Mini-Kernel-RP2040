#ifndef MINIKERNEL_DISPLAY_H
#define MINIKERNEL_DISPLAY_H

#include <stdint.h>

/** Operaciones mínimas que debe ofrecer un controlador de display. */
typedef struct {
    int (*init)(void);
    int (*clear)(void);
    /** Escribe texto desde una columna y fila lógicas. */
    int (*write_text)(uint16_t column, uint16_t row, const char *text);
    int (*set_enabled)(int enabled);
} display_driver_t;

/** Restablece la abstracción sin requerir hardware conectado. */
void display_init(void);

/** Selecciona un controlador; NULL deshabilita la salida. */
void display_set_driver(const display_driver_t *driver);

/** Muestra dos líneas si existe un controlador con write_text. */
void display_show_status(const char *line1, const char *line2);

#endif
