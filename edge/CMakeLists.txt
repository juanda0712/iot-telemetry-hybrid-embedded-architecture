cmake_minimum_required(VERSION 3.13)

# 1. Preparar el SDK de la Pico
include(pico_sdk_import.cmake)

project(pico_telemetry_project C CXX ASM)
set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

# 2. DEFINIR LA CONFIGURACIÓN PARA FREERTOS
add_library(freertos_config INTERFACE)
target_include_directories(freertos_config INTERFACE ${CMAKE_CURRENT_LIST_DIR}/include)

# --- CONFIGURACIÓN DEL KERNEL (CRÍTICO) ---
set(FREERTOS_PORT "GCC_RP2040" CACHE STRING "")
set(FREERTOS_HEAP "4" CACHE STRING "") # <--- ESTO INDICA QUE USE heap_4.c

# 3. Añadir el Kernel de FreeRTOS
set(FREERTOS_KERNEL_PATH "${CMAKE_CURRENT_LIST_DIR}/FreeRTOS-Kernel")
add_subdirectory(${FREERTOS_KERNEL_PATH} FreeRTOS-Kernel)

# 4. Crear el ejecutable
add_executable(pico_telemetry
    src/main.c
)

# 5. Enlazar todo
target_link_libraries(pico_telemetry 
    pico_stdlib 
    freertos_kernel  # Esto ahora incluirá automáticamente heap_4.c
    freertos_config
)

# Habilitar salida por USB
pico_enable_stdio_usb(pico_telemetry 1)
pico_enable_stdio_uart(pico_telemetry 0)

pico_add_extra_outputs(pico_telemetry)