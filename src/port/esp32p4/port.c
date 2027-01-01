#define DMOD_ENABLE_REGISTRATION    ON
#include "dmod.h"
#include "dmgpio_port.h"
#include "esp32p4_gpio.h"

/**
 * The interrupt of the GPIO: dmod calls this handler when the firmware gets the line ESP32P4_GPIO_LINE of the CLIC. The module routes
 * the source of the GPIO to that line when a pin asks for an interrupt (set_interrupt_trigger).
 */
DMOD_IRQ_HANDLER(13)    /* ESP32P4_GPIO_LINE */
{
    esp32p4_gpio_irq_handler();
}

/**
 * @brief Initialize the dmgpio port module (ESP32-P4)
 *
 * The GPIO matrix and the IO MUX are always clocked, there is nothing to enable here.
 */
int dmod_init(const Dmod_Config_t *Config)
{
    (void)Config;
    Dmod_Printf("DMGPIO port module initialized (ESP32-P4)\n");
    return 0;
}

int dmod_deinit(void)
{
    esp32p4_gpio_irq_shutdown();
    Dmod_Printf("DMGPIO port module deinitialized (ESP32-P4)\n");
    return 0;
}
