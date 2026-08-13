# Compilación, carga y prueba de bring-up

## Dependencias

- Git.
- CMake 3.13 o superior.
- Ninja.
- Python 3.
- Arm GNU Toolchain para el objetivo `arm-none-eabi`.
- Pico SDK.

Las fuentes oficiales de Pico SDK y Arm GNU Toolchain están registradas en
`../design/SOURCES.md`. En Windows, los scripts también reconocen estas instalaciones
locales ignoradas por Git:

```text
.deps/pico-sdk
.deps/arm-gnu-toolchain-15.2.rel1/bin
```

## Windows

Si PowerShell permite scripts locales:

```powershell
.\scripts\bootstrap_windows.ps1
.\scripts\build_windows.ps1
```

Si la política exige scripts firmados, se puede limitar el bypass al proceso:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\scripts\build_windows.ps1
```

Este comando no cambia permanentemente la política del sistema.

## Linux

```bash
source scripts/bootstrap_linux.sh
scripts/build_linux.sh
```

## Artefacto esperado

```text
build-pico/rp2040_minikernel.uf2
```

## Carga mediante BOOTSEL

1. Desconectar la Raspberry Pi Pico.
2. Mantener presionado BOOTSEL mientras se conecta por USB.
3. Copiar `rp2040_minikernel.uf2` a la unidad USB expuesta por la placa.
4. Esperar el reinicio automático.

## Prueba UART

Conectar el adaptador según `HARDWARE_CHECKLIST.md` y abrir el puerto serial a
115200 baudios, 8N1, sin control de flujo. Tras reiniciar la placa se espera:

```text
MiniKernel RP2040
Boot OK
```

La prueba se considera aprobada únicamente al capturar esa salida desde el
hardware. La existencia del UF2 demuestra compilación, no funcionamiento físico.
