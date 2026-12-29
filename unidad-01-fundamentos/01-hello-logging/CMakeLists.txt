cmake_minimum_required(VERSION 3.20.0)

# Busca la instalación de Zephyr en tu sistema y la carga
find_package(Zephyr REQUIRED HINTS $ENV{ZEPHYR_BASE})

# Define el nombre del proyecto (Debe ser el mismo de tu carpeta)
project(hello_logging)

# Indica qué archivos fuente en C componen tu aplicación
target_sources(app PRIVATE src/main.c)