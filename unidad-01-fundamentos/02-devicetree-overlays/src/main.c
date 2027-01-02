#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(dt_lab, LOG_LEVEL_INF);

/* 1. Referencia al nodo mediante el alias definido en app.overlay */
#define LED_NODE DT_ALIAS(led_placa)

/* 2. Validación en tiempo de compilación: si falta el alias, el build se detiene */
#if !DT_NODE_HAS_STATUS_OKAY(LED_NODE)
#error "El alias 'led-placa' no esta definido o habilitado en el DeviceTree"
#endif

/* 3. Extrae controlador GPIO, pin y polaridad (activo bajo/alto) desde el DTS */
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

int main(void)
{
    k_msleep(1500);

    if (!gpio_is_ready_dt(&led)) {
        LOG_ERR("El controlador GPIO del LED no esta listo");
        return 0;
    }

    int ret = gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE);
    if (ret < 0) {
        LOG_ERR("Error configurando el pin (%d)", ret);
        return 0;
    }

    LOG_INF("=== Leccion 02: DeviceTree y Overlays ===");
    LOG_INF("Placa: %s", CONFIG_BOARD);
    LOG_INF("Controlador: %s | Pin fisico: %d | Flags DT: 0x%x",
            led.port->name, led.pin, led.dt_flags);

    while (1) {
        gpio_pin_toggle_dt(&led);
        LOG_INF("LED alternado en pin %d", led.pin);
        k_msleep(500);
    }

    return 0;
}