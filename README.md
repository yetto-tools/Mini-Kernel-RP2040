# MiniKernel RP2040

Proyecto académico para Arquitectura de Computadoras II.

## Objetivo

Diseñar e implementar un mini-kernel preventivo para RP2040 con:

- Arranque y configuración de bajo nivel.
- Planificador Round Robin.
- Tareas con pilas independientes.
- Cambio de contexto con excepciones del Cortex-M0+.
- Temporización y suspensión de tareas.
- Comunicación entre tareas mediante colas.
- Shell por UART.
- Servicio matemático con suma, resta, multiplicación, división, potencia y raíz.
- Monitor de procesos y recursos.
- Salida opcional a una pantalla gráfica SPI.
- Benchmarks de latencia, cambios de contexto y operaciones matemáticas.

## Alcance de la primera versión

La versión inicial debe funcionar en un solo núcleo y usar UART como entrada y salida principal. La pantalla SPI será una salida secundaria. No se implementarán inicialmente USB, tarjeta SD, red, sistema de archivos persistente ni interfaz gráfica compleja.

## Estrategia de implementación

1. Usar Pico SDK para compilar, cargar y validar el hardware.
2. Mantener una capa de abstracción para que los componentes del kernel no dependan directamente del SDK.
3. Implementar y probar primero UART, temporización y tareas cooperativas.
4. Añadir cambio de contexto preventivo.
5. Añadir shell, parser, servicio matemático y salida SPI.
6. Sustituir progresivamente componentes del SDK cuando el objetivo académico requiera control bare-metal directo.

## Documentos principales

- `AGENTS.md`: reglas para los agentes de IA.
- `docs/PROJECT_CONTEXT.md`: contexto y alcance.
- `docs/ARCHITECTURE.md`: arquitectura lógica y módulos.
- `docs/REQUIREMENTS.md`: requisitos y criterios de aceptación.
- `docs/ROADMAP.md`: fases y dependencias.
- `docs/DECISIONS.md`: decisiones técnicas iniciales.
- `docs/COMMANDS.md`: diseño de la shell.
- `docs/SOURCES.md`: documentación técnica oficial.
- `docs/BUILD_AND_FLASH.md`: compilación, carga y prueba UART reproducibles.
- `TASKS.md`: backlog inicial.

## Compilación inicial en Windows

```powershell
.\scripts\bootstrap_windows.ps1
.\scripts\build_windows.ps1
```

El resultado esperado es `build-pico/rp2040_minikernel.uf2`. La configuración
local opcional de este repositorio busca Pico SDK y Arm GNU Toolchain dentro de
`.deps`; también acepta un `PICO_SDK_PATH` configurado externamente.

Consulta `docs/BUILD_AND_FLASH.md` para la carga por BOOTSEL y la validación del
banner mediante UART.
