**EXPLICACION ARQUITECTURA ZEPHYR**

1. **Zephyr** es un sistema operativo en tiempo real para microcontroladores, con licencia apache 2.0.

2. El **DeviceTree** y el **Overlay** es la descripcion del hardware (Silicio o placa de desarrollo).

3. **Kconfig** habilita los driver realacionados a los modulos de hardware para la compilacion.

4. **main.c** es unica y esclusivamente la logica que se ejecuta en el MCU.

5. **west** es quien sincroniza los sdks de los fabricants (HAL) con el sdk de zephyr que junto a cmake y ninja realizan la compilacion segun el hardware(Devicetree y overlay) y segun los drivers (kconfig)


