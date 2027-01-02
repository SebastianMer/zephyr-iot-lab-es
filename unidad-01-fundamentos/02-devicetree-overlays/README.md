# Lección 2: DeviceTree y Overlays (`02-devicetree-overlays`)

---

## 1. Explicación teórica

- El DeviceTree en su archivo **`.dtsi`** trae toda la información del chip de silicio (gpio, i2c, spi, uart, usbd, radio...), pero por defecto todos los periféricos vienen con **`status="disabled"`** con el fin de optimizar memoria y energía, lo que hace necesario habilitarlos para poder usarlos.

- En el archivo **`.dts`** se encuentra la información de cómo está cableado o conectado el hardware de los periféricos de tu placa de desarrollo con el chip que se integra. Por ejemplo, el **`.dtsi`** trae la información del MCU nRF52840 y el **`.dts`** de la placa de desarrollo Arduino Nano 33 BLE Sense.

- Por otro lado, **app.overlay** es una capa superior que nos permite habilitar los periféricos, renombrar nodos o conectar nodos externos. Es decir, este es quien tiene la última palabra sin necesidad de cambiar la lógica de tu programa.

> Al finalizar, **`west build`** genera un **`zephyr.dts`** donde se combinan estos 3 archivos.

## 2. Anatomía del DeviceTree y overlay

---

```dts
/ {
    /* 1. /chosen: asigna periféricos a roles internos del sistema operativo */
    chosen {
        zephyr,console = &cdc_acm_uart0;
    };

    /* 2. /aliases: crea "apodos" portables para usar desde C */
    aliases {
        mi-led-usuario = &led0;
    };
};

/* 3. &etiqueta: modifica un nodo que ya existe en el .dts base */
&i2c1 {
    status = "okay";

    /* 4. Nodo hijo con dirección (@44) y propiedad 'compatible' */
    hs3003@44 {
        compatible = "renesas,hs300x";
        reg = <0x44>;
    };
};
```


- **`chosen`** define roles únicos del kernel; por ejemplo, desde qué interfaz se envía a la consola.

- **`aliases`** es el cómo se entienden los periféricos desde la lógica programada en C, sin necesidad de llamar el registro directamente.

- **`&etiqueta`** abre un nodo existente en el silicio, para hacerle cambios o para crear nodos hijo.

- **`compatible`** es el puente entre el DTS y Kconfig, ya que se especifica cuál es el driver adecuado que debe usarse en C para el chip específico que se está programando (lo que permite hacer pequeños cambios en la configuración y tener portabilidad entre marcas).

## 3. Laboratorio

---

- Crea tu carpeta de proyecto **`02-devicetree-overlays`**, con los archivos especificados en la lección 1.

### * **`CMakeLists.txt`**
```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(devicetree_overlays)

target_sources(app PRIVATE src/main.c)
```

### * **`prj.conf`**

Utilizamos la misma configuración de la consola, válida en la lección 1, pero agregamos el driver de los **GPIO** para acceder a los leds de las placas de desarrollo.
```conf
# Subsistema de Logging
CONFIG_LOG=y

# Driver GPIO (habilita el código en C para controlar pines desde el DeviceTree)
CONFIG_GPIO=y

# Consola USB nativa (nRF52840 / Arduino Nano 33 BLE), eliminar si la placa cuenta con chip USB
CONFIG_USB_DEVICE_STACK=y
CONFIG_USB_DEVICE_PRODUCT="Zephyr DT Lab"
CONFIG_USB_DEVICE_INITIALIZE_AT_BOOT=y

# Evita saturar la consola USB con logs del propio driver al arrancar
CONFIG_USB_DRIVER_LOG_LEVEL_OFF=y
CONFIG_USB_DEVICE_LOG_LEVEL_OFF=y
CONFIG_USB_CDC_ACM_LOG_LEVEL_OFF=y
```

### * **`app.overlay`**
Mantenemos la misma estructura de control USB de la lección 1, pero agregamos un alias propio (el que tú desees) para llamarlo desde `main.c` y poder controlarlo. Este debe apuntar a una etiqueta que exista en el archivo **`.dts`** o **`.dtsi`**, la cual puede variar dependiendo de la placa.

> En la placa Arduino Nano 33 BLE el alias apunta a la etiqueta **`&led0`**, mientras que en la STM32 Nucleo-F446RE apunta a **`&green_led_2`**. En la lección 3 veremos cómo mantener compatibilidad multimarca sin necesidad de modificar ningún archivo.

```dts
/ {
	/* Remover en caso de tener placa con chip USB */
	chosen {
		zephyr,console = &cdc_acm_uart0;
	};

	aliases {
		/* Alias personalizado para no escribir números de pin en main.c (este debe existir para un correcto funcionamiento) */
		led-placa = &led0;
		/* led-placa = &green_led_2; ---> Para STM Nucleo */
	};
};

/* Remover en caso de tener placa con chip USB */
&zephyr_udc0 {
	cdc_acm_uart0: cdc_acm_uart0 {
		compatible = "zephyr,cdc-acm-uart";
	};
};
```

### * **`src/main.c`**
Si miras bien la estructura de la lógica, verás que no hay ninguna macro que nombre un registro o número de pin físico (esto se hizo en el **`app.overlay`**); adicionalmente, por defecto Zephyr convierte los guiones **`-`** en guiones bajos **`_`**.

```c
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
```