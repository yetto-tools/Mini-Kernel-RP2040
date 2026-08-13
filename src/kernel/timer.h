#ifndef MINIKERNEL_TIMER_H
#define MINIKERNEL_TIMER_H

#include <stdint.h>

#define KERNEL_TICK_PERIOD_US 1000U

void kernel_timer_init(void);
uint32_t kernel_tick_now(void);

#endif
