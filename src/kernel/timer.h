#ifndef MINIKERNEL_TIMER_H
#define MINIKERNEL_TIMER_H

#include <stdint.h>

#define KERNEL_TICK_PERIOD_US 1000U

/** Captura el origen relativo del contador de ticks. */
void kernel_timer_init(void);

/**
 * Obtiene los milisegundos transcurridos desde kernel_timer_init().
 *
 * La aritmética sin signo permite medir intervalos correctamente a través del
 * desbordamiento, siempre que el intervalo sea menor que 2^31 ticks.
 */
uint32_t kernel_tick_now(void);

#endif
