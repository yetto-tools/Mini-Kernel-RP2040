# Fuentes técnicas oficiales

Consultar estas fuentes antes de implementar registros, excepciones, periféricos o secuencias de arranque.

## Raspberry Pi

- RP2040 Datasheet:
  https://pip.raspberrypi.com/documents/RP-008371-DS-rp2040-datasheet.pdf

- Pico SDK Documentation:
  https://www.raspberrypi.com/documentation/pico-sdk/

- Pico SDK Hardware APIs:
  https://www.raspberrypi.com/documentation/pico-sdk/hardware.html

- Pico SDK Runtime Infrastructure:
  https://www.raspberrypi.com/documentation/pico-sdk/runtime.html

- Pico SDK, versiones oficiales:
  https://github.com/raspberrypi/pico-sdk/releases

- Arm GNU Toolchain, descargas oficiales:
  https://developer.arm.com/downloads/-/arm-gnu-toolchain-downloads

## Arm

- Cortex-M0+ Devices Generic User Guide:
  https://developer.arm.com/documentation/dui0662/

## Regla de uso

Una decisión que dependa de registros, excepciones, alineamiento, pila o secuencia de arranque debe citar la sección exacta de una fuente oficial dentro del comentario del cambio o en `design/DECISIONS.md`.
