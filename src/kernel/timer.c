#include "kernel/timer.h"

#include "pico/time.h"

static uint32_t boot_tick;

void kernel_timer_init(void)
{
    boot_tick = to_ms_since_boot(get_absolute_time());
}

uint32_t kernel_tick_now(void)
{
    const uint32_t current_tick = to_ms_since_boot(get_absolute_time());

    /* La resta sin signo mantiene el tiempo relativo correcto tras el wrap. */
    return current_tick - boot_tick;
}
