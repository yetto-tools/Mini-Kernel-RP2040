# Dependencias externas

Este ZIP contiene el proyecto, la documentación y los scripts de preparación, pero no incluye el Pico SDK completo.

## Requeridas

- Git.
- CMake 3.13 o superior.
- Compilador ARM GNU para `arm-none-eabi`.
- Python 3.
- Pico SDK.
- Una Raspberry Pi Pico o placa RP2040 compatible.
- Cable USB de datos.
- Terminal serial.

## Variables esperadas

```text
PICO_SDK_PATH
```

Debe apuntar al directorio local del Pico SDK.

## Display

El controlador del display SPI queda pendiente hasta confirmar el modelo físico:

- ST7735;
- ST7789;
- ILI9341;
- otro.

No se debe implementar un driver específico sin confirmar el controlador.
