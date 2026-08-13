cmake_minimum_required(VERSION 3.13)

if (NOT DEFINED ENV{PICO_SDK_PATH})
    message(FATAL_ERROR
        "PICO_SDK_PATH no esta configurado. "
        "Ejecuta scripts/bootstrap_windows.ps1 o exporta la ruta del Pico SDK.")
endif()

set(PICO_SDK_IMPORT "$ENV{PICO_SDK_PATH}/external/pico_sdk_import.cmake")
if (NOT EXISTS "${PICO_SDK_IMPORT}")
    message(FATAL_ERROR "No se encontro ${PICO_SDK_IMPORT}")
endif()

include("${PICO_SDK_IMPORT}")

project(rp2040_minikernel C CXX ASM)

set(CMAKE_C_STANDARD 11)
set(CMAKE_CXX_STANDARD 17)

pico_sdk_init()

add_executable(rp2040_minikernel
    src/main.c
    src/kernel/task.c
    src/kernel/scheduler.c
    src/kernel/timer.c
    src/drivers/console.c
    src/shell/shell.c
    src/math/math_service.c
    src/display/display.c
)

target_include_directories(rp2040_minikernel PRIVATE
    src
)

target_link_libraries(rp2040_minikernel PRIVATE
    pico_stdlib
    hardware_gpio
    hardware_uart
)

# La consola del proyecto usa UART explícitamente; USB stdio queda deshabilitado.
pico_enable_stdio_uart(rp2040_minikernel 0)
pico_enable_stdio_usb(rp2040_minikernel 0)
pico_add_extra_outputs(rp2040_minikernel)
