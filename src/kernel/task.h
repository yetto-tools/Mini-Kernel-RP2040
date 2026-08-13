#ifndef MINIKERNEL_TASK_H
#define MINIKERNEL_TASK_H

#include <stdint.h>
#include <stddef.h>

#define TASK_MAX_COUNT 8U
#define TASK_INVALID_ID UINT16_MAX
#define TASK_MIN_STACK_WORDS 64U
#define TASK_STACK_GUARD_VALUE UINT32_C(0xDEADBEEF)
#define TASK_INITIAL_FRAME_WORDS 16U
#define TASK_INITIAL_XPSR UINT32_C(0x01000000)

/** Errores negativos devueltos por task_create(). */
typedef enum {
    TASK_CREATE_ERR_INVALID_ARGUMENT = -1,
    TASK_CREATE_ERR_STACK_TOO_SMALL = -2,
    TASK_CREATE_ERR_CAPACITY = -3
} task_create_error_t;

/** Estados observables de una tarea. */
typedef enum {
    TASK_UNUSED = 0,
    TASK_READY,
    TASK_RUNNING,
    TASK_BLOCKED,
    TASK_SLEEPING,
    TASK_SUSPENDED,
    TASK_TERMINATED
} task_state_t;

typedef void (*task_entry_t)(void *argument);

/**
 * Bloque de control de tarea.
 *
 * Los punteros de pila, nombre, entrada y argumento referencian memoria externa;
 * el kernel no adquiere ni libera esa memoria.
 */
typedef struct {
    uint32_t *sp;
    uint32_t *stack_base;
    size_t stack_words;
    uint32_t wake_tick;
    uint32_t runtime_ticks;
    uint16_t id;
    uint8_t priority;
    task_state_t state;
    const char *name;
    task_entry_t entry;
    void *argument;
} task_control_block_t;

/** Restablece las ocho ranuras estáticas al estado TASK_UNUSED. */
void task_system_init(void);

/** Devuelve la cantidad fija de ranuras disponibles. */
size_t task_capacity(void);

/** Devuelve la cantidad de TCB actualmente ocupados. */
size_t task_count(void);

/**
 * Obtiene una vista de solo lectura de una ranura.
 * @return Puntero al TCB o NULL si @p index está fuera de rango.
 */
const task_control_block_t *task_get_by_index(size_t index);

/**
 * Comprueba la palabra de guarda inferior de una tarea ocupada.
 * @return 1 si está intacta; 0 si el ID es inválido, libre o está corrompida.
 */
int task_stack_guard_ok(uint16_t task_id);

/**
 * Crea una tarea usando memoria suministrada por el llamador.
 *
 * @param name Nombre no vacío que debe permanecer válido.
 * @param entry Función de entrada; no debe retornar.
 * @param argument Argumento entregado en R0 al iniciar la tarea.
 * @param stack_memory Base de una pila estática y alineada para uint32_t.
 * @param stack_words Capacidad total, incluida la palabra de guarda.
 * @return ID no negativo o un valor de task_create_error_t.
 */
int task_create(const char *name,
                task_entry_t entry,
                void *argument,
                uint32_t *stack_memory,
                size_t stack_words);

/** Cede voluntariamente el procesador a otra tarea preparada. */
void task_yield(void);

/** Suspende la tarea actual durante @p ticks ticks del kernel. */
void task_sleep(uint32_t ticks);

#endif
