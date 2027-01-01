#ifndef ESP32P4_GPIO_H
#define ESP32P4_GPIO_H

#include <stdint.h>

/*
 * ESP32-P4 (rev 3.x): 55 pads, GPIO0-54. dmgpio addresses a pin by a port and a 16-bit mask, so the pads are cut into ports of 16:
 * port A = GPIO0-15, B = GPIO16-31, C = GPIO32-47, D = GPIO48-54 ("PD6" is GPIO54). The registers of the GPIO matrix and of the IO MUX
 * are those of the ESP32-S3 at other addresses; the flash and the PSRAM of the chip have pads of their own (not GPIOs).
 */

/** Number of the ports (A-D) */
#define ESP32P4_GPIO_PORTS              4U
/** Pins that exist, by port (port D has GPIO48-54) */
#define ESP32P4_GPIO_VALID_PINS_A       0xFFFFU
#define ESP32P4_GPIO_VALID_PINS_B       0xFFFFU
#define ESP32P4_GPIO_VALID_PINS_C       0xFFFFU
#define ESP32P4_GPIO_VALID_PINS_D       0x007FU
/**
 * Pins that dmgpio refuses to touch without "protection=unlock": the USB-Serial-JTAG D-/D+ (GPIO24, GPIO25) and the pads of UART0 that
 * the ROM and the console use (GPIO37 TX, GPIO38 RX).
 */
#define ESP32P4_GPIO_PROTECTED_PINS_B   0x0300U
#define ESP32P4_GPIO_PROTECTED_PINS_C   0x0060U

/* GPIO matrix (DR_REG_GPIO_BASE) */
#define ESP32P4_GPIO_BASE               0x500E0000UL
#define ESP32P4_GPIO_OUT_REG            (ESP32P4_GPIO_BASE + 0x04UL)    /* GPIO0-31, the next one is GPIO32-54 (+0x0C) */
#define ESP32P4_GPIO_OUT_W1TS_REG       (ESP32P4_GPIO_BASE + 0x08UL)
#define ESP32P4_GPIO_OUT_W1TC_REG       (ESP32P4_GPIO_BASE + 0x0CUL)
#define ESP32P4_GPIO_OUT1_REG           (ESP32P4_GPIO_BASE + 0x10UL)
#define ESP32P4_GPIO_OUT1_W1TS_REG      (ESP32P4_GPIO_BASE + 0x14UL)
#define ESP32P4_GPIO_OUT1_W1TC_REG      (ESP32P4_GPIO_BASE + 0x18UL)
#define ESP32P4_GPIO_ENABLE_REG         (ESP32P4_GPIO_BASE + 0x20UL)
#define ESP32P4_GPIO_ENABLE_W1TS_REG    (ESP32P4_GPIO_BASE + 0x24UL)
#define ESP32P4_GPIO_ENABLE_W1TC_REG    (ESP32P4_GPIO_BASE + 0x28UL)
#define ESP32P4_GPIO_ENABLE1_REG        (ESP32P4_GPIO_BASE + 0x2CUL)
#define ESP32P4_GPIO_ENABLE1_W1TS_REG   (ESP32P4_GPIO_BASE + 0x30UL)
#define ESP32P4_GPIO_ENABLE1_W1TC_REG   (ESP32P4_GPIO_BASE + 0x34UL)
#define ESP32P4_GPIO_IN_REG             (ESP32P4_GPIO_BASE + 0x3CUL)
#define ESP32P4_GPIO_IN1_REG            (ESP32P4_GPIO_BASE + 0x40UL)
#define ESP32P4_GPIO_PIN_REG(n)         (ESP32P4_GPIO_BASE + 0x74UL + 4UL * (n))
#define ESP32P4_GPIO_FUNC_OUT_SEL_REG(n) (ESP32P4_GPIO_BASE + 0x558UL + 4UL * (n))
#define ESP32P4_GPIO_STATUS_REG         (ESP32P4_GPIO_BASE + 0x44UL)    /* the interrupts of GPIO0-31, the next one is GPIO32-54 (+0x0C) */
#define ESP32P4_GPIO_STATUS_W1TC_REG    (ESP32P4_GPIO_BASE + 0x4CUL)
#define ESP32P4_GPIO_STATUS1_REG        (ESP32P4_GPIO_BASE + 0x50UL)
#define ESP32P4_GPIO_STATUS1_W1TC_REG   (ESP32P4_GPIO_BASE + 0x58UL)
/** GPIO_PINn_REG: the interrupt type (0: off, 1: rising edge, 2: falling edge, 3: both edges, 4: low level, 5: high level) */
#define ESP32P4_GPIO_PIN_INT_TYPE_S     7U
#define ESP32P4_GPIO_PIN_INT_TYPE_M     (7UL << ESP32P4_GPIO_PIN_INT_TYPE_S)
/** GPIO_PINn_REG: the interrupt of the pad goes to GPIO_INTR0 (bit 13 of INT_ENA, the interrupt of the first core) */
#define ESP32P4_GPIO_PIN_INT_ENA_CPU    (1UL << 13)
/** GPIO_PINn_REG: the output stage is open-drain */
#define ESP32P4_GPIO_PIN_PAD_DRIVER     (1UL << 2)
/** GPIO_FUNCn_OUT_SEL_CFG_REG: the signal that drives the pad - the output register of the GPIO matrix */
#define ESP32P4_GPIO_SIG_GPIO_OUT       256UL

/* IO MUX (DR_REG_IO_MUX_BASE): one register per pad, GPIOn at +0x04 + 4 * n */
#define ESP32P4_IO_MUX_BASE             0x500E1000UL
#define ESP32P4_IO_MUX_REG(n)           (ESP32P4_IO_MUX_BASE + 0x04UL + 4UL * (n))
#define ESP32P4_IO_MUX_FUN_PD           (1UL << 7)
#define ESP32P4_IO_MUX_FUN_PU           (1UL << 8)
#define ESP32P4_IO_MUX_FUN_IE           (1UL << 9)
#define ESP32P4_IO_MUX_FUN_DRV_S        10U
#define ESP32P4_IO_MUX_FUN_DRV_M        (3UL << ESP32P4_IO_MUX_FUN_DRV_S)
#define ESP32P4_IO_MUX_MCU_SEL_S        12U
#define ESP32P4_IO_MUX_MCU_SEL_M        (7UL << ESP32P4_IO_MUX_MCU_SEL_S)
/** The function of the pad that makes it a GPIO driven by the GPIO matrix */
#define ESP32P4_IO_MUX_FUNC_GPIO        1UL
/** The highest function of the IO MUX */
#define ESP32P4_IO_MUX_FUNC_MAX         4U

/*
 * The interrupt of the GPIO (GPIO_INTR0, the first core's) is one source of the interrupt matrix (ETS_GPIO_INTR0_SOURCE = 74, level
 * type) for all the pads. It goes to the line 13 of the CLIC, which nothing else of the firmware takes (the tick has 1, the UARTs 3..7,
 * the GDMA 8, the I2Cs 9 and 10, the DW-GDMA of dmdsi 11, the SD/MMC host 12); the firmware hands it to dmod and the handler of this
 * module (DMOD_IRQ_HANDLER) takes it from there.
 */
#define ESP32P4_GPIO_LINE               13U
#define ESP32P4_INTMTX_GPIO_MAP_REG     (0x500D6000UL + 4UL * 74UL)
#define ESP32P4_CLIC_EXT_OFFSET         16U             /* the line n is the id 16 + n */
#define ESP32P4_CLIC_INT_CTRL_REG(id)   (0x20801000UL + 4UL * (id))
#define ESP32P4_CLIC_INT_IE             (1UL << 8)

/** The handler of the interrupt of the GPIO (the module registers it in port.c as the handler of ESP32P4_GPIO_LINE) */
void esp32p4_gpio_irq_handler(void);
/** Turns off the interrupts of all the pins and the line of the CPU, forgets the handlers (the unload of the module) */
void esp32p4_gpio_irq_shutdown(void);

#endif /* ESP32P4_GPIO_H */
