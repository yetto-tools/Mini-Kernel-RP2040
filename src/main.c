#include "kernel/task.h"
#include "kernel/scheduler.h"
#include "kernel/timer.h"
#include "drivers/console.h"
#include "shell/shell.h"
#include "math/math_service.h"
#include "display/display.h"

int main(void)
{
    console_init();
    console_write("MiniKernel RP2040\r\n");

    kernel_timer_init();
    task_system_init();
    scheduler_init();
    math_service_init();
    display_init();
    shell_init();

    console_write("Boot OK\r\n");

    scheduler_start();

    for (;;) {
        /* Nunca debería alcanzarse después de iniciar el scheduler. */
    }
}
