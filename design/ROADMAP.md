# Hoja de ruta

El backlog operativo, sus estados y criterios de salida se mantienen en
`TASKS.md`. Las fases se ejecutan en orden; una fase solo se considera cerrada
cuando existe evidencia de sus pruebas.

## Fase 0: preparación

- Crear repositorio.
- Configurar Pico SDK.
- Configurar CMake.
- Documentar placa y conexiones.
- Definir método de carga y UART.

Salida: firmware vacío compilable.

## Fase 1: bring-up y temporizador

- Banner por UART.
- GPIO de prueba.
- Temporizador básico.
- Registro de fallos.

Salida: `MiniKernel boot OK`.

## Fase 2: tareas cooperativas

- TCB.
- Pilas.
- Estados.
- `yield`.
- Round Robin cooperativo.

Salida: tres tareas alternan voluntariamente.

## Fase 3: planificación preventiva

- Tick periódico.
- PendSV o mecanismo equivalente.
- Guardado y restauración de contexto.
- Tareas dormidas.
- Medición de cambios de contexto.

Salida: las tareas cambian sin llamar manualmente a `yield`.

## Fase 4: IPC

- Buffer circular UART.
- Colas.
- Semáforos.
- Timeouts.

Salida: productor y consumidor funcionales.

## Fase 5: shell

- Lectura de línea.
- Tokenización.
- Tabla de comandos.
- `help`, `info`, `ps`, `uptime`, `mem`.

Salida: monitor interactivo por UART.

## Fase 6: servicio matemático

- Modelo de trabajos.
- Operaciones básicas.
- Potencia rápida.
- Raíz.
- Códigos de error.
- Benchmarks.

Salida: comandos matemáticos sin bloquear la shell.

## Fase 7: LCD 16x2 I2C

- Confirmar expansor, dirección y niveles eléctricos.
- I2C.
- Interfaz de display.
- Escritura por filas y columnas.
- Tarea display.
- Pantallas de estado.

Salida: estado y resultados visibles en el LCD.

## Fase 8: integración y entrega

- Pruebas.
- Métricas.
- Diagramas.
- Video o demostración.
- Informe técnico.

## Extensiones futuras

- Prioridades.
- Scheduler con prioridades.
- Segundo núcleo.
- Punto fijo.
- Scripts.
- RAM filesystem.
- LCD 16×2 I2C como salida alternativa.
- PIO.
