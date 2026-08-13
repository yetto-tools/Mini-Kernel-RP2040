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

Estado: reemplazada parcialmente por ADR-015 para la preparación del contexto.

## ADR-015 Frame inicial Cortex-M0+

Decisión: construir 16 palabras desde un tope de pila alineado a 8 bytes. Las
primeras ocho representan `R4-R11`, preservados por software; las siguientes
ocho representan el frame de excepción `R0-R3`, `R12`, `LR`, `PC`, `xPSR`.
`R0` recibe el argumento, `PC` la entrada, `LR` una trampa de retorno y `xPSR`
se inicializa con el bit T (`0x01000000`). La tarea pasa a `TASK_READY`.

Motivo: coincide con el frame básico restaurado por retorno de excepción y deja
los registros preservados preparados para el futuro cambio de contexto.

Fuentes: Arm Cortex-M0+ Devices Generic User Guide, sección "Exception entry and
return"; CMSIS `core_cm0plus.h` incluido en Pico SDK 2.2.0, que define los
valores `EXC_RETURN` para Cortex-M0+.

Estado: aceptada; la restauración real queda pendiente de F2-04/F3.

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

Decisión original: salida gráfica SPI mediante una interfaz abstracta.

Estado: reemplazada por ADR-016.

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

Estado: sin aplicación directa tras seleccionar un LCD de caracteres; se conserva
como antecedente de diseño.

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

## ADR-016 LCD de caracteres

Decisión: usar un LCD de caracteres 16x2 mediante I2C como salida secundaria. La
UART continúa siendo la consola obligatoria y el kernel debe arrancar aunque el
LCD esté ausente. El expansor, la dirección I2C, los pines y la alimentación se
confirmarán físicamente antes de implementar el driver.

Motivo: corresponde al hardware disponible y elimina la necesidad de fuente y
renderizado de píxeles.

Estado: aceptada; detalles eléctricos y del expansor pendientes de inspección.
