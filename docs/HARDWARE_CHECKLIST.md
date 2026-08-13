# Lista de hardware

## Obligatorio

- Raspberry Pi Pico o placa con RP2040.
- Cable USB de datos.
- Computadora con Windows o Linux.
- Protoboard y cables.

## Recomendado

- Adaptador USB-UART de 3.3 V.
- Analizador lógico.
- LED y resistencia para pruebas.
- LCD de caracteres 16x2 con interfaz I2C.

## Precauciones

- El RP2040 trabaja con lógica de 3.3 V.
- No aplicar 5 V directamente a GPIO.
- Verificar alimentación y tierra común.
- Confirmar el controlador del display antes de cablearlo.
- Confirmar el expansor y la dirección I2C del módulo antes de implementarlo.
- No conectar SDA o SCL al RP2040 si el módulo mantiene pull-ups a 5 V; usar
  niveles de 3.3 V compatibles o un conversor de nivel bidireccional.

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
