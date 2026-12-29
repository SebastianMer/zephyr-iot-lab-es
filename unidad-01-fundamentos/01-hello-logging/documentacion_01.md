**EXPLICACION ARQUITECTURA ZEPHYR**

1. **Zephyr** es un sistema operativo en tiempo real para microcontroladores, con licencia apache 2.0.

2. El **DeviceTree** y el **Overlay** es la descripcion del hardware (Silicio o placa de desarrollo).

3. **Kconfig** habilita los driver relacionados a los modulos de hardware para la compilacion.

4. **main.c** es unica y exclusivamente la logica que se ejecuta en el MCU.

5. **west** es quien sincroniza los sdks de los fabricantes (HAL) con el sdk de zephyr que junto a cmake y ninja realizan la compilacion segun el hardware(Devicetree y overlay) y segun los drivers (kconfig).


**REQUERIMIENTOS EN CARPETA**
Como recomendación, todos los proyectos deben ir dentro de la carpeta zephyrproject para evitar problemas con el entorno de python y west.

NOMBRE_PROYECTO/
├── CMakeLists.txt       <-- 1. El pegamento de compilación
├── prj.conf             <-- 2. Configuración del Kernel (Kconfig)
├── app.overlay          <-- 3. Ajuste de hardware (ej. consola USB)
└── src/
    └── main.c           <-- 4. Lógica en C

**PASO A PASO**

1. Configuracion del CMakeLists.txt.
2. Configuración del prj.conf.
3. Configuración app.overlay (**Solo para dispositivos sin IC para comunicación USB**).
4. Logica en el main.c
5. En una terminal ubicar el archivo activador del entorno venv de python y escribir la ruta completa, en su mayoria se ubica en:

**C:\zephyrproject\.venv\Scripts\Activate.ps1**   

Tu terminal debe mostrar un **(.venv)** antes de la ruta en la que te encuentras ubicado.

6. Ubica la terminal que ya debe estar en el entorno venv de python en la carpeta de tu proyecto.

7. Luego de esto escribe el comando west para compilar tu MCU.

**west build -p -b [Tu MCU con el nombre habilitado en zephyr]**

https://docs.zephyrproject.org/latest/boards/index.html# (URL con board autorizadas).

8. Para la mayoría de las placas de desarrollo (como ESP32, STM32 Nucleo o kits con depurador integrado), para subir el programa basta con ejecutar:

**west flash**

### Requisitos de flasheo para Arduino Nano 33 BLE Sense Rev2 (Windows)

Esta placa utiliza el bootloader **SAM-BA** (ubicado de `0x0` a `0x10000`), por lo que requiere la versión de **`bossac` parcheada por Arduino (`1.9.1-arduino2`)** — la versión estándar de ShumaTech arroja error `SAM-BA operation failed`.

*. **Instala `arduino-cli` y el core de la placa** (descarga automáticamente el `bossac.exe` compatible):
   winget install ArduinoSA.CLI
   arduino-cli core install arduino:mbed_nano

*. **Subir programa:**
bossac -p COM5 -i -e -w -v -R build\zephyr\zephyr.bin

(En Linux/macOS cambia COMx por /dev/ttyACM0 o /dev/cu.usbmodemXXXX según corresponda).

9. Abrir el monitor serial en la terminal del entorno de python, recomendamos usar la terminal de arduino, para ver los colores diferenciados de los niveles (`INF`, `WRN`, `DBG`, `ERR`).


**arduino-cli monitor -p COMX -c baudrate=115200**

(El bauderate por defecto es de 115200, si lo configuraste a otra velocidad en el app.overlay debes colocar ese bauderate)