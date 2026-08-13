# Contexto del proyecto

## Nombre provisional

MiniKernel RP2040 con shell, servicio matemático y LCD 16x2 I2C.

## Contexto académico

El proyecto está orientado al curso Arquitectura de Computadoras II. Debe demostrar conceptos de:

- Arquitectura ARM Cortex-M0+.
- Registros y pila.
- Interrupciones y excepciones.
- Planificación de tareas.
- Cambio de contexto.
- Concurrencia.
- Entrada y salida.
- Comunicación entre tareas.
- Representación numérica.
- Medición de rendimiento.
- Relación entre C y Assembly.

## Plataforma objetivo

- RP2040, preferentemente Raspberry Pi Pico.
- Un solo núcleo durante la versión 1.
- UART como consola primaria.
- LCD 16x2 I2C opcional como monitor de texto.
- Alimentación y niveles lógicos de 3.3 V.

## Funciones principales

1. Arranque reproducible.
2. Consola UART.
3. Scheduler Round Robin.
4. Tareas independientes.
5. Suspensión y reanudación.
6. Colas y semáforos.
7. Shell de comandos.
8. Servicio matemático.
9. Monitor de procesos.
10. Salida LCD mediante I2C.
11. Benchmarks.

## Operaciones matemáticas

- Suma.
- Resta.
- Multiplicación.
- División.
- Potencia entera.
- Raíz cuadrada entera.
- Punto fijo como extensión.
- Punto flotante únicamente como extensión comparativa.

## Filosofía

El kernel es el centro del proyecto. La pantalla y la calculadora son demostraciones de los servicios del kernel, no sustitutos del kernel.

## Resultado esperado

Un usuario conecta la placa por UART y puede ejecutar comandos como:

```text
kernel> info
kernel> ps
kernel> calc 25 + 17
kernel> pow 2 10
kernel> sqrt 144
kernel> benchmark sqrt 1 1000
kernel> display status
```

El sistema devuelve resultados, mantiene tareas independientes y muestra un resumen en el LCD 16x2.
