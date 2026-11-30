🤝 Contribuciones y Uso
Este repositorio es de código abierto bajo licencia Apache-2.0 (alineado con Zephyr RTOS). Si encuentras mejoras o deseas aportar overlays para otras placas de desarrollo, los Pull Requests son bienvenidos.


#### C. Archivo `docs/PLANTILLA_NOTAS.md` (Para cada carpeta semanal)
Cada vez que termines un laboratorio, copia este archivo como `README.md` dentro de esa carpeta[cite: 2]:

```markdown
# Laboratorio XX: [Nombre del Tema]

## 1. Objetivo de Ingeniería
[Describe en 2 líneas qué problema industrial resuelve este código]

## 2. Configuración Clave
### Kconfig (`prj.conf`)
* `CONFIG_...=y`: [Por qué se activó esta opción]

### DeviceTree (`app.overlay`)
* Nodo modificado: `&...` [Qué pin o periférico se habilitó y por qué]

## 3. Decisiones de Diseño (`// [WHY]`)
* [Explica por qué elegiste una arquitectura sobre otra. Ej: Por qué usar `k_msgq` en lugar de una variable global]

## 4. Bitácora de Errores y Soluciones
* **Error:** `[Mensaje exacto del compilador o runtime]`
* **Causa:** [Qué estaba mal configurado en el DTS o Kconfig]
* **Solución:** [Cómo se resolvió]

## 5. Portabilidad entre Arquitecturas
* **Cambios realizados para correr en STM32 / ESP32:** [Indica si `main.c` quedó intacto y qué cambió en `boards/*.overlay`]