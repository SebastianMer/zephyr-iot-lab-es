# Lección 1: Arquitectura y Primeros Pasos en Zephyr RTOS (`01-hello-logging`)

---

## 1. Explicación de la Arquitectura de Zephyr

1. **Zephyr** es un sistema operativo en tiempo real (RTOS) para microcontroladores, con licencia **Apache 2.0**.
2. El **DeviceTree** y el **Overlay** son la descripción del hardware (silicio o placa de desarrollo).
3. **Kconfig** habilita los drivers relacionados con los módulos de hardware para la compilación.
4. **`main.c`** es única y exclusivamente la lógica que se ejecuta en el MCU.
5. **`west`** es quien sincroniza los SDKs de los fabricantes (HAL) con el SDK de Zephyr, y junto a **CMake** y **Ninja** realizan la compilación según el hardware (DeviceTree y overlay) y según los drivers (Kconfig).

---

## 2. Requerimientos y Estructura de Carpeta

> **Recomendación:** Todos los proyectos deben ir dentro de la carpeta `zephyrproject` para evitar problemas con el entorno de Python y `west`.

```text
01-hello-logging/
├── CMakeLists.txt       # 1. El pegamento de compilación
├── prj.conf             # 2. Configuración del Kernel (Kconfig)
├── app.overlay          # 3. Ajuste de hardware (ej. consola USB virtual)
├── README.md            # Documentación y bitácora del laboratorio
└── src/
    └── main.c           # 4. Lógica en C
```

---

## 3. Archivos Base del Proyecto

### `CMakeLists.txt`
```cmake
cmake_minimum_required(VERSION 3.20.0)
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})
project(hello_logging)

target_sources(app PRIVATE src/main.c)
```

### `prj.conf`
```ini
# Subsistema de Logging
CONFIG_LOG=y

# Consola USB nativa (Solo para placas sin conversor USB-Serial como Arduino Nano 33 BLE)
CONFIG_USB_DEVICE_STACK=y
CONFIG_USB_DEVICE_PRODUCT="Zephyr Nano33 Lab"
CONFIG_USB_DEVICE_INITIALIZE_AT_BOOT=y

# Evita saturar la consola USB con logs del propio driver al arrancar
CONFIG_USB_DRIVER_LOG_LEVEL_OFF=y
CONFIG_USB_DEVICE_LOG_LEVEL_OFF=y
CONFIG_USB_CDC_ACM_LOG_LEVEL_OFF=y
```

### `app.overlay`
*(Solo necesario para dispositivos sin IC conversor USB-Serial, como la Arduino Nano 33 BLE Sense Rev2).*
```dts
/ {
    chosen {
        zephyr,console = &cdc_acm_uart0;
    };
};

&zephyr_udc0 {
    cdc_acm_uart0: cdc_acm_uart0 {
        compatible = "zephyr,cdc-acm-uart";
    };
};
```

### `src/main.c`
```c
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_DBG);

int main(void)
{
    int count = 0;

    LOG_INF("Sistema iniciado en Zephyr RTOS!");

    while (1) {
        LOG_INF("Ciclo %d: Todo operando con normalidad", count++);
        LOG_DBG("Mensaje de depuracion");
        LOG_WRN("Ejemplo de advertencia");
        LOG_ERR("Ejemplo de error");
        k_msleep(1000);
    }

    return 0;
}
```

---

## 4. Paso a Paso

1. **Configuración de `CMakeLists.txt`.**
2. **Configuración de `prj.conf`.**
3. **Configuración de `app.overlay`** *(solo para dispositivos sin IC para comunicación USB)*.
4. **Lógica en `src/main.c`.**
5. **Activar el entorno virtual de Python (`venv`):**  
   En una terminal, ubicar el archivo activador del entorno y escribir la ruta completa (generalmente se encuentra en):
   ```powershell
   C:\zephyrproject\.venv\Scripts\Activate.ps1
   ```
   Tu terminal debe mostrar **`(.venv)`** antes de la ruta en la que te encuentras ubicado.

6. **Ubicarse en el proyecto:**  
   Con el entorno `(.venv)` activo, dirígete a la carpeta de tu proyecto.

7. **Compilar el firmware con `west`:**
   ```powershell
   west build -p -b [Tu MCU con el nombre habilitado en zephyr]
   ```
   > Consulta el nombre oficial de tu placa en la [lista de boards autorizadas de Zephyr](https://docs.zephyrproject.org/latest/boards/index.html#).

   Ejemplos validados en este laboratorio:
   * **Arduino Nano 33 BLE Sense Rev2:** `west build -p -b arduino_nano_33_ble/nrf52840/sense`
   * **STM32 Nucleo-F446RE:** `west build -p -b nucleo_f446re` *(sin `app.overlay`)*

8. **Flashear (subir) el programa al MCU:**  
   Para la mayoría de las placas de desarrollo (como ESP32, STM32 Nucleo o kits con depurador integrado), basta con ejecutar:
   ```powershell
   west flash
   ```

   ### Requisitos de flasheo para Arduino Nano 33 BLE Sense Rev2 (Windows)

   Esta placa utiliza el bootloader **SAM-BA** (ubicado de `0x0` a `0x10000`), por lo que requiere la versión de **`bossac` parcheada por Arduino (`1.9.1-arduino2`)** — la versión estándar de ShumaTech arroja error `SAM-BA operation failed`.

   * **Instala `arduino-cli` y el core de la placa** *(descarga automáticamente el `bossac.exe` compatible)*:
     ```powershell
     winget install ArduinoSA.CLI
     arduino-cli core install arduino:mbed_nano
     ```

   * **Agrega la ruta de `bossac` a tu `Path` de usuario** y reinicia la terminal:
     `C:\Users\<TU_USUARIO>\AppData\Local\Arduino15\packages\arduino\tools\bossac\1.9.1-arduino2`

   * **Pon la placa en modo Bootloader** *(doble clic rápido en el botón físico de Reset; el LED naranja empezará a pulsar)* y sube el programa:
     ```powershell
     bossac -p COM5 -i -e -w -v -R build\zephyr\zephyr.bin
     ```
     *(En Linux/macOS cambia `COMx` por `/dev/ttyACM0` o `/dev/cu.usbmodemXXXX` según corresponda).*

9. **Abrir el monitor serial:**  
   En la terminal del entorno de Python, recomendamos usar el monitor de `arduino-cli` para ver los colores diferenciados de los niveles (`INF`, `WRN`, `DBG`, `ERR`):
   ```powershell
   arduino-cli monitor -p COMX -c baudrate=115200
   ```
   *(El baud rate por defecto es `115200`; si lo configuraste a otra velocidad en el `app.overlay`, debes colocar ese baud rate. En placas con USB virtual como la Arduino Nano 33 BLE, la velocidad configurada no afecta la transmisión).*

   > **Alternativa con PlatformIO:** Si usas PlatformIO y quieres ver los colores ANSI, agrega `--raw`:
   > ```powershell
   > pio device monitor -p COMX -b 115200 --raw
   > ```

---

## 5. Notas de Git (`.gitignore`)

Para evitar subir archivos temporales de compilación (`build/`), asegúrate de tener en tu `.gitignore` de la raíz del repositorio:

```text
build/
build_*/
.cache/
.vscode/
.idea/
*.swp
.DS_Store
Thumbs.db
```