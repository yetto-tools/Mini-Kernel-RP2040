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

## LCD 16x2 I2C

El LCD de caracteres está confirmado. Antes de implementar el driver falta
inspeccionar el módulo y registrar:

- modelo del expansor I2C, comúnmente pero no necesariamente PCF8574;
- dirección detectada en el bus;
- alimentación requerida;
- nivel de los pull-ups de SDA y SCL;
- asignación de pines entre expansor y LCD.

No se debe asumir dirección ni mapa de bits sin confirmar el módulo físico.
