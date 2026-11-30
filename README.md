# 1. Crear el README.md principal
@'
# 🚀 Zephyr RTOS v4.X para IoT Industrial (Guía Práctica en Español)

Repositorio abierto de aprendizaje y referencia sobre el desarrollo de firmware embebido industrial utilizando **Zephyr RTOS v4.X**, estructurado bajo una metodología de disección de ejemplos (*Example-Driven Learning*) y portabilidad multi-arquitectura.

## 🎯 Objetivo del Proyecto
Migrar del desarrollo tradicional acoplado al fabricante (Arduino / HAL clásicos) hacia una arquitectura profesional desacoplada mediante **DeviceTree (DTS)**, **Kconfig** y **APIs unificadas de Zephyr**, validando la portabilidad real del código entre distintas familias de microcontroladores.

## 🛠️ Hardware Utilizado
1. **Nordic nRF52840 (ARM Cortex-M4F):** *Arduino Nano 33 BLE Sense Rev2* (`arduino_nano_33_ble/nrf52840/sense`) — Conectividad BLE (Coded PHY), IEEE 802.15.4 / ZigBee, sensores I2C integrados (`bmi270`, `hs3003`) y expansión LoRa vía SPI.
2. **Espressif ESP32 (Xtensa Dual-Core):** *ESP32 DevKit / ESP32-CAM* — Stack TCP/IP, Wi-Fi (STA/AP), MQTT/TLS, interfaces HMI con LVGL y pasarelas (Gateways).
3. **STMicroelectronics STM32 (ARM Cortex-M):** *STM32 Nucleo* — Validación de portabilidad cruzada de periféricos e interrupciones.

---

## 📚 Ruta de Aprendizaje (17 Semanas)

### Unidad 1: Fundamentos, DeviceTree y Abstracción de Hardware
| Semana | Laboratorio | Conceptos Clave | Placas Probadas |
| :--- | :--- | :--- | :--- |
| 01 | `unidad-01-fundamentos/01-hello-logging` | `west`, `CMakeLists.txt`, consola USB CDC-ACM, `LOG_INF` | nRF52840 |
| 02 | `unidad-01-fundamentos/02-devicetree-overlays` | Sintaxis DTS, `/chosen`, `/aliases`, `app.overlay` | nRF52840 |
| 03 | `unidad-01-fundamentos/03-kconfig-drivers` | `prj.conf`, `struct device`, `DEVICE_DT_GET` | nRF52840 |
| 04 | `unidad-01-fundamentos/04-gpio-irq-portabilidad` | GPIO, interrupciones (`gpiote`), PWM, portabilidad | nRF52840, STM32 |

### Unidad 2: Kernel RTOS, Concurrencia, Sensores e Interfaces Gráficas (HMI)
| Semana | Laboratorio | Conceptos Clave | Placas Probadas |
| :--- | :--- | :--- | :--- |
| 05 | `unidad-02-kernel-hmi/05-threads-workqueues` | Hilos (`K_THREAD_DEFINE`), prioridades, `k_work` | nRF52840 |
| 06 | `unidad-02-kernel-hmi/06-sync-mutex-msgq` | `k_mutex`, `k_sem`, colas de mensajes (`k_msgq`) | nRF52840 |
| 07 | `unidad-02-kernel-hmi/07-buses-sensores-i2c-spi` | Sensor API (`bmi270`, `hs3003`), bus SPI maestro | nRF52840 |
| 08 | `unidad-02-kernel-hmi/08-hmi-lvgl-display` | Subsistema Display, LVGL multihilo, dashboard | nRF52840, ESP32 |

### Unidad 3: Conectividad Inalámbrica WPAN y LPWAN (Nordic)
| Semana | Laboratorio | Conceptos Clave | Placas Probadas |
| :--- | :--- | :--- | :--- |
| 09 | `unidad-03-wireless-nordic/09-ble-gap-beacons` | Arquitectura Host/Controller, GAP, Beacons | nRF52840 |
| 10 | `unidad-03-wireless-nordic/10-ble-gatt-telemetria` | Servicios GATT personalizados, Notify, Coded PHY | nRF52840 |
| 11 | `unidad-03-wireless-nordic/11-ble-nus-serial` | Migración SPP a Nordic UART Service (NUS) | nRF52840 |
| 12 | `unidad-03-wireless-nordic/12-ieee802154-zigbee` | Capa MAC 802.15.4, roles y clusters ZigBee | nRF52840 |
| 13 | `unidad-03-wireless-nordic/13-lora-lorawan-spi` | Transceptor SX1262/SX1276 por SPI, LoRaWAN Clase A | nRF52840 |

### Unidad 4: Conectividad IP, Nube y Redes Celulares (5G IoT)
| Semana | Laboratorio | Conceptos Clave | Placas Probadas |
| :--- | :--- | :--- | :--- |
| 14 | `unidad-04-ip-cloud-celular/14-esp32-wifi-sockets` | `subsys/net`, Wi-Fi STA/AP, Sockets BSD | ESP32 |
| 15 | `unidad-04-ip-cloud-celular/15-mqtt-tls-json` | Cliente MQTT, QoS, JSON, seguridad mbedTLS | ESP32 |
| 16 | `unidad-04-ip-cloud-celular/16-modem-celular-ppp` | `subsys/modem`, CMUX, PPP sobre UART (LTE-M/NB-IoT/5G) | ESP32 / nRF |
| 17 | `unidad-04-ip-cloud-celular/17-capstone-gateway-ota` | Gateway multiprotocolo + HMI LVGL + OTA (MCUboot) | nRF52840 + ESP32 |

---

## ⚙️ Cómo Compilar Cualquier Laboratorio
Desde la carpeta raíz del proyecto específico:

```bash
# Ejemplo para Arduino Nano 33 BLE Sense Rev2
west build -b arduino_nano_33_ble/nrf52840/sense -p always

# Flashear la placa
west flash