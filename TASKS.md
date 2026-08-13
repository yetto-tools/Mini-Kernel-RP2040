# Backlog del MiniKernel RP2040

Estados: `[ ]` pendiente, `[~]` en curso, `[x]` terminado con evidencia y `[!]` bloqueado.

## Fase 0 — Compilación reproducible

Objetivo: producir un firmware mínimo en formato ELF/UF2 usando CMake y Pico SDK.

- [x] F0-01 Crear la estructura modular y el ejecutable CMake.
- [x] F0-02 Detectar Pico SDK mediante `PICO_SDK_PATH` y fallar con un mensaje explícito si falta.
- [x] F0-03 Configurar C11, placa `pico` y generación de ELF/UF2.
- [x] F0-04 Ejecutar una compilación limpia en Windows.
- [x] F0-05 Documentar carga del UF2 y reinicio reproducible.

Criterio de salida: compilación limpia y archivo `rp2040_minikernel.uf2` generado.

Evidencia: Pico SDK 2.2.0, Arm GNU 15.2.1 y CMake generaron
`build-pico/rp2040_minikernel.uf2`. Procedimiento registrado en
`docs/BUILD_AND_FLASH.md`.

## Fase 1 — Arranque, UART y temporizador

Objetivo: obtener observabilidad básica independiente del display.

- [x] F1-01 Implementar UART0 a 115200 baudios, 8N1, GP0 TX y GP1 RX.
- [x] F1-02 Implementar escritura y lectura no bloqueante de consola.
- [x] F1-03 Emitir banner y estado de inicialización con terminación CRLF.
- [x] F1-04 Documentar cableado UART y precauciones de 3.3 V.
- [ ] F1-05 Cargar firmware y capturar evidencia del banner.
- [x] F1-06 Implementar contador de ticks monotónico.
- [ ] F1-07 Verificar temporización en hardware.

Criterio de salida: la placa emite `MiniKernel RP2040` y el tick avanza de forma determinista.

Evidencia parcial: UART, banner y la base temporal compilan; ambos símbolos del
temporizador están presentes en el objeto C y las cadenas esperadas están en el
ELF. La salida física continúa pendiente de F1-05 y la medición temporal de
F1-07; ninguna se considera validada en hardware.

## Fase 2 — Modelo de tareas cooperativas

- [x] F2-01 Definir TCB, estados y tabla estática.
- [x] F2-02 Crear tareas con pilas independientes y guardas.
- [x] F2-03 Preparar el contexto inicial.
- [ ] F2-04 Implementar `yield` y Round Robin cooperativo.
- [ ] F2-05 Demostrar tres tareas alternando sin corrupción de pila.

Criterio de salida: tres tareas alternan voluntariamente y las guardas permanecen intactas.

Evidencia F2-01: `tests/test_task_model.c` compila en host con C11, advertencias
como errores, y termina con código cero. El firmware RP2040 también compila.

Evidencia F2-02: la misma prueba crea las ocho tareas, verifica argumentos
inválidos, pila mínima, capacidad agotada y detección de una guarda alterada.
El estado inicial fue actualizado a `TASK_READY` por F2-03.
La prueba termina con código cero y el firmware RP2040 compila.

Evidencia F2-03: la prueba host verifica alineación de 8 bytes, límites de las 16
palabras del frame, argumento en `R0`, entrada en `PC`, bit Thumb en `xPSR` y
estado `TASK_READY`. Termina con código cero y el firmware RP2040 compila.

## Fase 3 — Cambio de contexto y scheduler preventivo

- [ ] F3-01 Documentar el frame de excepción Cortex-M0+.
- [ ] F3-02 Implementar guardado/restauración de contexto en ARM Thumb.
- [ ] F3-03 Conectar tick, suspensión y reanudación de tareas.
- [ ] F3-04 Implementar Round Robin preventivo.
- [ ] F3-05 Medir costo y ejecutar 10 000 cambios de contexto.

Criterio de salida: las tareas alternan sin `yield`, pueden dormir y no corrompen sus pilas.

## Fase 4 — IPC y sincronización

- [ ] F4-01 Implementar buffer circular de tamaño fijo.
- [ ] F4-02 Implementar colas con bloqueo por vacío/lleno.
- [ ] F4-03 Implementar secciones críticas y semáforos.
- [ ] F4-04 Implementar timeouts deterministas.
- [ ] F4-05 Verificar productor/consumidor sin polling activo.

Criterio de salida: una tarea bloqueada no consume CPU y los timeouts son deterministas.

## Fase 5 — Shell UART

- [ ] F5-01 Implementar recepción y edición de línea con límite explícito.
- [ ] F5-02 Implementar tokenizador y validación de argumentos.
- [ ] F5-03 Implementar tabla de comandos.
- [ ] F5-04 Implementar `help`, `info`, `ps`, `uptime` y `mem`.
- [ ] F5-05 Probar entradas inválidas y líneas demasiado largas.

Criterio de salida: el monitor interactivo responde sin bloquear ni reiniciar el sistema.

## Fase 6 — Servicio matemático

- [ ] F6-01 Definir trabajos, resultados y códigos de error.
- [ ] F6-02 Implementar suma, resta, multiplicación y división validadas.
- [ ] F6-03 Implementar potencia rápida y raíz cuadrada entera.
- [ ] F6-04 Integrar colas de trabajos/resultados y comandos de shell.
- [ ] F6-05 Crear vectores de prueba host y benchmarks.

Criterio de salida: resultados y errores verificados sin operaciones de punto flotante.

## Fase 7 — LCD 16x2 I2C

- [ ] F7-01 Confirmar expansor, dirección I2C y alimentación del módulo.
- [ ] F7-02 Adaptar la interfaz a filas y columnas del LCD 16x2.
- [ ] F7-03 Implementar I2C y el controlador del LCD de caracteres.
- [ ] F7-04 Crear tarea propietaria y cola de actualizaciones.
- [ ] F7-05 Mostrar banner, operación y resultado.
- [ ] F7-06 Verificar que UART funciona con el display desconectado.

Criterio de salida: LCD 16x2 funcional y fallos reportados sin bloquear el kernel.

## Fase 8 — Integración, pruebas y entrega

- [ ] F8-01 Completar pruebas host y de hardware.
- [ ] F8-02 Crear matriz requisito-evidencia.
- [ ] F8-03 Registrar métricas, resultados y límites conocidos.
- [ ] F8-04 Actualizar diagramas, informe y guion de demostración.

Criterio de salida: compilación, carga y prueba reproducibles con evidencia por requisito.
