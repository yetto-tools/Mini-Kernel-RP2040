#ifndef MINIKERNEL_SHELL_H
#define MINIKERNEL_SHELL_H

/** Inicializa el estado estático de la shell. */
void shell_init(void);

/** Punto de entrada de la tarea de shell. */
void shell_task(void *argument);

#endif
