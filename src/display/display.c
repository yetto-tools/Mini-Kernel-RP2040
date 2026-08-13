#include "display/display.h"

static const display_driver_t *active_driver;

void display_init(void)
{
    active_driver = 0;
}

void display_set_driver(const display_driver_t *driver)
{
    active_driver = driver;
}

void display_show_status(const char *line1, const char *line2)
{
    if (active_driver == 0 || active_driver->write_text == 0) {
        return;
    }

    (void)active_driver->write_text(0, 0, line1);
    (void)active_driver->write_text(0, 16, line2);
}
