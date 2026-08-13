# Registro de decisiones

## ADR-001 Plataforma

Decisión: RP2040, preferentemente Raspberry Pi Pico.

Motivo: permite trabajar con Cortex-M0+, interrupciones, tareas, PIO, periféricos y dos núcleos, manteniendo una complejidad manejable.

Estado: aceptada.

## ADR-014 Propiedad y guarda de pilas

Decisión: `task_create` recibe memoria estática propiedad del llamador, exige un
mínimo inicial de 64 palabras de 32 bits y coloca `0xDEADBEEF` en la palabra de
menor dirección como guarda básica. El TCB conserva el rango y permite consultar
la integridad de la guarda. Una tarea recién creada queda suspendida hasta que se
prepare su frame de contexto.

Motivo: evita heap y separa la reserva de memoria de la futura construcción del
contexto. El mínimo es una política conservadora inicial del proyecto, no una
garantía de suficiencia para todas las funciones; se ajustará con mediciones de
uso de pila.

Estado: aceptada; pendiente de validar la dirección de crecimiento y el frame
inicial durante F2-03 con la documentación oficial de Cortex-M0+.

## ADR-002 Entorno

Decisión: CMake y Pico SDK en la fase inicial.

Motivo: reduce riesgo de bring-up y permite concentrarse primero en conceptos del kernel. Los módulos se diseñarán para minimizar dependencia directa del SDK.

Estado: aceptada.

## ADR-003 Lenguaje

Decisión: C11 y Assembly ARM Thumb únicamente donde sea necesario.

Estado: aceptada.

## ADR-004 Consola

Decisión: UART será la interfaz principal.

Motivo: es la ruta de diagnóstico más simple y no depende del display.

Estado: aceptada.

## ADR-005 Display

Decisión: salida gráfica SPI mediante una interfaz abstracta. El controlador físico se definirá cuando se confirme el módulo disponible.

Estado: pendiente de hardware.

## ADR-006 Planificador

Decisión: Round Robin para la primera versión.

Estado: aceptada.

## ADR-007 Memoria

Decisión: memoria estática, pilas y colas de tamaño fijo, sin heap en la versión 1.

Estado: aceptada.

## ADR-008 Núcleos

Decisión: usar solo el núcleo 0 en la versión 1.

Estado: aceptada.

## ADR-009 Matemáticas

Decisión: enteros primero. Potencia con exponenciación rápida. Raíz cuadrada entera. Punto fijo como extensión.

Estado: aceptada.

## ADR-010 Framebuffer

Decisión: no usar framebuffer completo en la versión 1.

Motivo: reducir consumo de SRAM y complejidad.

Estado: aceptada.

## ADR-011 Configuración UART inicial

Decisión: usar UART0 a 115200 baudios, formato 8N1, GP0 como TX y GP1 como RX.
La consola se configura directamente con las API `hardware_uart` y
`hardware_gpio` del Pico SDK; la salida stdio por USB permanece deshabilitada.

Motivo: establece una ruta de diagnóstico explícita, simple e independiente de
USB y del display. Los pines pueden cambiarse más adelante mediante una decisión
documentada si el hardware final lo requiere.

Fuentes: documentación oficial de las API `hardware_uart` y `hardware_gpio` del
Pico SDK, enlazada desde `design/SOURCES.md`.

Estado: aceptada para la fase de bring-up; pendiente de validación en hardware.

## ADR-012 Base temporal inicial

Decisión: definir un tick del kernel de 1 milisegundo y exponer inicialmente un
contador relativo de 32 bits mediante `kernel_tick_now()`. La implementación de
bring-up obtiene el tiempo monotónico con `get_absolute_time()` y
`to_ms_since_boot()` de Pico SDK. La resta sin signo permite comparaciones de
intervalos a través del desbordamiento natural del contador.

Motivo: permite validar la base temporal antes de acoplarla al scheduler o a una
interrupción periódica. No introduce punto flotante, heap ni dependencias con el
segundo núcleo.

Fuente: API oficial `pico_time`, declaraciones verificadas en
`src/common/pico_time/include/pico/time.h` de Pico SDK 2.2.0.

Estado: aceptada para bring-up; pendiente de medición en hardware.

## ADR-013 Tabla inicial de tareas

Decisión: reservar estáticamente ocho TCB para la versión 1. Cada posición tiene
un identificador estable igual a su índice y `TASK_UNUSED` representa una ranura
libre. El módulo expone consultas de solo lectura para capacidad, cantidad activa
y TCB por índice.

Motivo: evita heap, establece límites explícitos y permite que diagnóstico y
scheduler observen el mismo modelo sin exponer escritura directa sobre la tabla.

Estado: aceptada.
