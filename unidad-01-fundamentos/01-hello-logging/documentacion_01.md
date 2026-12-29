# Lección 1: Arquitectura y Primeros Pasos en Zephyr RTOS

## Explicación de la Arquitectura de Zephyr

1. **Zephyr** es un sistema operativo en tiempo real (RTOS) para microcontroladores, con licencia **Apache 2.0**.
2. El **DeviceTree** y el **Overlay** son la descripción del hardware (silicio o placa de desarrollo).
3. **Kconfig** habilita los drivers relacionados con los módulos de hardware para la compilación.
4. **`main.c`** es única y exclusivamente la lógica que se ejecuta en el MCU.
5. **`west`** es quien sincroniza los SDKs de los fabricantes (HAL) con el SDK de Zephyr, y junto a **CMake** y **Ninja** realizan la compilación según el hardware (DeviceTree y overlay) y según los drivers (Kconfig).

---

## Requerimientos de Carpeta

> **Recomendación:** Todos los proyectos deben ir dentro de la carpeta `zephyrproject` para evitar problemas con el entorno de Python y `west`.

```text
NOMBRE_PROYECTO/
├── CMakeLists.txt       # 1. El pegamento de compilación
├── prj.conf             # 2. Configuración del Kernel (Kconfig)
├── app.overlay          # 3. Ajuste de hardware (ej. consola USB)
└── src/
    └── main.c           # 4. Lógica en C