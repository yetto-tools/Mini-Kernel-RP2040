# Estrategia de pruebas

## Pruebas en host

Compilar sin Pico SDK:

- tokenizador;
- parser;
- operaciones matemáticas;
- códigos de error;
- colas, si se separan del hardware.

### Modelo estático de tareas en Windows

La prueba actual no depende del Pico SDK. Con el GCC incluido en Qt:

```powershell
New-Item -ItemType Directory -Force build-host
C:\Qt\Tools\mingw1310_64\bin\gcc.exe -std=c11 -Wall -Wextra -Werror -pedantic -Isrc tests\test_task_model.c src\kernel\task.c -o build-host\test_task_model.exe
.\build-host\test_task_model.exe
```

Un código de salida cero verifica la capacidad fija, los identificadores, la
inicialización de los TCB, la creación con memoria estática, los errores de
entrada y la detección de corrupción de la guarda de pila.

## Vectores matemáticos mínimos

| Operación | Entrada | Esperado |
|---|---|---|
| suma | 25, 17 | 42 |
| resta | 50, 8 | 42 |
| multiplicación | 6, 7 | 42 |
| división | 84, 2 | 42 |
| división | 20, 0 | error |
| potencia | 2, 10 | 1024 |
| potencia | 5, 0 | 1 |
| raíz | 144 | 12 |
| raíz | 2 | 1 en versión entera |
| raíz | -9 | error |

## Pruebas de integración

1. Arranque repetido.
2. Shell bajo entradas inválidas.
3. Carga de trabajos consecutivos.
4. Cola llena.
5. Tarea bloqueada.
6. Display desconectado.
7. Ejecución prolongada.
8. Guardas de pila.
