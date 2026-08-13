# Requisitos

## Requisitos funcionales

### RF-01 Arranque

El firmware debe iniciar de forma reproducible y emitir un banner por UART.

### RF-02 Consola

La consola debe recibir líneas, manejar Enter y Backspace, y rechazar líneas demasiado largas.

### RF-03 Tareas

El kernel debe ejecutar al menos cuatro tareas con pilas independientes.

### RF-04 Planificación

Debe existir planificación Round Robin. Una tarea bloqueada o dormida no debe ser seleccionada.

### RF-05 Temporización

Una tarea debe poder suspenderse durante una cantidad definida de ticks.

### RF-06 IPC

Debe existir al menos una cola de mensajes entre tareas.

### RF-07 Shell

La shell debe implementar como mínimo:

- `help`
- `info`
- `ps`
- `uptime`
- `mem`
- `calc`
- `pow`
- `sqrt`
- `jobs`
- `result`
- `benchmark`
- `display`

### RF-08 Matemáticas

El servicio matemático debe soportar:

- suma;
- resta;
- multiplicación;
- división;
- potencia entera;
- raíz cuadrada entera.

### RF-09 Errores matemáticos

Debe detectar, como mínimo:

- división entre cero;
- argumento negativo para raíz real;
- comando inválido;
- argumento faltante;
- trabajo inexistente.

### RF-10 LCD 16x2 I2C

Cuando el LCD esté habilitado debe mostrar, ajustado a dos filas de 16 caracteres:

- estado del kernel;
- operación actual;
- resultado;
- error resumido.

### RF-11 Tolerancia al display

El sistema debe seguir funcionando por UART cuando el display no esté conectado o falle.

### RF-12 Benchmarks

Debe medir al menos:

- cambio de contexto;
- suma;
- multiplicación;
- división;
- potencia;
- raíz.

## Requisitos no funcionales

### RNF-01 Determinismo

Las estructuras del kernel deben usar memoria estática en la primera versión.

### RNF-02 Modularidad

Cada subsistema debe exponer una interfaz pública separada.

### RNF-03 Observabilidad

Los errores deben emitir un código y un mensaje por UART.

### RNF-04 Reproducibilidad

Debe existir un procedimiento documentado para compilar y cargar.

### RNF-05 Seguridad básica

Debe evitarse escribir fuera de buffers mediante límites explícitos.

### RNF-06 Portabilidad parcial

Parser y matemáticas deben poder compilarse y probarse en una computadora anfitriona.

## Criterios de aceptación de la versión 1

1. El banner aparece por UART.
2. `ps` lista al menos cuatro tareas.
3. `calc 25 + 17` devuelve 42.
4. `calc 20 / 0` devuelve error.
5. `pow 2 10` devuelve 1024.
6. `sqrt 144` devuelve 12.
7. Una tarea puede dormir sin bloquear a las demás.
8. Un productor y consumidor intercambian mensajes.
9. El display muestra una operación y resultado.
10. La desconexión del display no impide usar UART.
