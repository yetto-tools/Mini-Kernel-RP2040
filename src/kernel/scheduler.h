#ifndef MINIKERNEL_SCHEDULER_H
#define MINIKERNEL_SCHEDULER_H

/** Inicializa el estado interno del planificador. */
void scheduler_init(void);

/** Transfiere la ejecución a la primera tarea preparada. */
void scheduler_start(void);

/** Notifica un tick para contabilidad y desbloqueo de tareas. */
void scheduler_tick(void);

#endif
