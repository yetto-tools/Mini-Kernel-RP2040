# Lista de hardware

## Obligatorio

- Raspberry Pi Pico o placa con RP2040.
- Cable USB de datos.
- Computadora con Windows o Linux.
- Protoboard y cables.

## Recomendado

- Adaptador USB-UART de 3.3 V.
- Analizador lógico.
- Depurador SWD compatible.
- LED y resistencia para pruebas.
- Display SPI, modelo por confirmar.

## Precauciones

- El RP2040 trabaja con lógica de 3.3 V.
- No aplicar 5 V directamente a GPIO.
- Verificar alimentación y tierra común.
- Confirmar el controlador del display antes de cablearlo.

## Cableado UART de bring-up

Configuración: UART0, 115200 baudios, 8 bits, sin paridad y 1 bit de parada.

| Raspberry Pi Pico | Adaptador USB-UART de 3.3 V |
|---|---|
| GP0 / UART0 TX | RX |
| GP1 / UART0 RX | TX |
| GND | GND |

No conectar una salida UART de 5 V a los GPIO del RP2040. La alimentación de la
placa puede mantenerse por USB; el adaptador solo necesita compartir tierra y
las señales RX/TX para esta prueba.
