# Arquitectura del sistema

## Vista general

```text
┌──────────────────────────────────────────────┐
│ Aplicaciones y tareas de demostración        │
│ shell | math worker | monitor | display      │
├──────────────────────────────────────────────┤
│ API del mini-kernel                          │
│ task | sleep | yield | queue | semaphore     │
├──────────────────────────────────────────────┤
│ Núcleo                                       │
│ scheduler | TCB | timer | context switch     │
├──────────────────────────────────────────────┤
│ Drivers                                      │
│ UART | I2C | GPIO | timer                    │
├──────────────────────────────────────────────┤
│ RP2040 / Cortex-M0+                          │
└──────────────────────────────────────────────┘
```

## Flujo de comando matemático

```text
UART RX
   │
   ▼
Buffer circular
   │
   ▼
Tarea shell
   │ tokeniza y valida
   ▼
Cola de trabajos matemáticos
   │
   ▼
Tarea math worker
   │ calcula
   ▼
Cola de resultados
   ├──────────────► UART
   └──────────────► Tarea display
```

## Módulos

### Kernel

- `task`: creación y estado de tareas.
- `scheduler`: selección de siguiente tarea.
- `context`: guardado y restauración de registros.
- `timer`: ticks y tareas dormidas.
- `queue`: paso de mensajes.
- `semaphore`: sincronización.
- `critical`: secciones críticas.

### Shell

- recepción de caracteres;
- edición mínima;
- tokenización;
- tabla de comandos;
- validación;
- despacho.

### Math service

- operaciones enteras;
- códigos de error;
- cola de trabajos;
- cola de resultados;
- medición de tiempo.

### Display

- interfaz abstracta;
- controlador LCD 16x2 sobre I2C;
- escritura por filas y columnas;
- páginas de estado;
- cola de actualizaciones.

## Modelo de tarea

```c
typedef enum {
    TASK_UNUSED = 0,
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SLEEPING,
    TASK_SUSPENDED,
    TASK_TERMINATED
} task_state_t;

typedef struct {
    uint32_t *sp;
    uint32_t *stack_base;
    uint32_t stack_words;
    uint32_t wake_tick;
    uint32_t runtime_ticks;
    uint16_t id;
    uint8_t priority;
    task_state_t state;
    const char *name;
    task_entry_t entry;
    void *argument;
} task_control_block_t;
```

La versión 1 reserva estáticamente ocho TCB. Cada ranura conserva un identificador
estable de 0 a 7; una ranura libre se representa con `TASK_UNUSED`. La estructura
sigue siendo provisional y cualquier modificación debe registrarse en
`DECISIONS.md`.

La memoria de cada pila pertenece al llamador y debe permanecer válida durante
toda la vida de la tarea. Se requieren al menos 64 palabras de 32 bits. La
primera palabra contiene la guarda `0xDEADBEEF`; el resto se utiliza para el
contexto y la ejecución. `task_create` construye un frame inicial de 16 palabras,
alineado a 8 bytes: `R4-R11` para restauración por software y el frame de
excepción `R0-R3`, `R12`, `LR`, `PC`, `xPSR`. Una tarea creada correctamente
queda en `TASK_READY`.

## Restricciones de memoria

- No mantener una copia dinámica del contenido del LCD en la primera versión.
- No usar heap en la primera versión.
- Pilas estáticas con tamaño definido.
- Colas de capacidad fija.
- Longitud máxima de línea de shell.
- Longitud máxima de nombres y mensajes.
