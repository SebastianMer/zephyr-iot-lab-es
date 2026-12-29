#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

/* 1. Registramos este archivo en el sistema de logs con nivel máximo DEBUG */
LOG_MODULE_REGISTER(clase_01, LOG_LEVEL_DBG);

int main(void)
{
    int contador = 0;

    /* Pausa breve para dar tiempo a que el PC enumere el puerto USB virtual */
    k_msleep(1500);

    LOG_INF("=== Sistema Zephyr RTOS v4.X Iniciado ===");
    LOG_INF("Placa destino: %s", CONFIG_BOARD);

    while (1) {
        /* Diferentes niveles de severidad en el log */
        LOG_DBG("Ciclo de lectura numero: %d", contador);

        if (contador % 5 == 0) {
            LOG_WRN("Alerta preventiva: han pasado %d segundos", contador);
        }

        if (contador == 12) {
            LOG_ERR("Simulacion de falla critica en sensor!");
        }

        contador++;

        /* Dormimos el hilo principal 1000 ms (¡NO bloquea la CPU, cede el control al RTOS!) */
        k_msleep(1000);
    }

    return 0;
}