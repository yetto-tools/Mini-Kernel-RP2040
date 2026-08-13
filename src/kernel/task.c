#include "kernel/task.h"

static task_control_block_t task_table[TASK_MAX_COUNT];
static size_t active_task_count;

enum {
    /*
     * El frame completo crece hacia direcciones menores:
     * [0..7]   R4-R11, restaurados por software.
     * [8..15]  R0-R3, R12, LR, PC y xPSR, restaurados por excepción.
     */
    FRAME_R4 = 0,
    FRAME_R0 = 8,
    FRAME_LR = 13,
    FRAME_PC = 14,
    FRAME_XPSR = 15
};

static void task_return_trap(void)
{
    for (;;) {
        /* Una función de tarea no debe retornar. */
    }
}

static uint32_t *task_build_initial_frame(uint32_t *stack_memory,
                                          size_t stack_words,
                                          task_entry_t entry,
                                          void *argument)
{
    uintptr_t stack_top_address = (uintptr_t)&stack_memory[stack_words];
    uint32_t *frame;
    size_t index;

    stack_top_address &= ~(uintptr_t)0x7U;
    frame = (uint32_t *)stack_top_address - TASK_INITIAL_FRAME_WORDS;

    for (index = FRAME_R4; index < TASK_INITIAL_FRAME_WORDS; ++index) {
        frame[index] = 0U;
    }

    frame[FRAME_R0] = (uint32_t)(uintptr_t)argument;
    frame[FRAME_LR] = (uint32_t)(uintptr_t)task_return_trap;
    frame[FRAME_PC] = (uint32_t)(uintptr_t)entry;
    frame[FRAME_XPSR] = TASK_INITIAL_XPSR;

    return frame;
}

void task_system_init(void)
{
    size_t index;

    active_task_count = 0U;

    for (index = 0U; index < TASK_MAX_COUNT; ++index) {
        task_table[index].sp = NULL;
        task_table[index].stack_base = NULL;
        task_table[index].stack_words = 0U;
        task_table[index].wake_tick = 0U;
        task_table[index].runtime_ticks = 0U;
        task_table[index].id = (uint16_t)index;
        task_table[index].priority = 0U;
        task_table[index].state = TASK_UNUSED;
        task_table[index].name = NULL;
        task_table[index].entry = NULL;
        task_table[index].argument = NULL;
    }
}

size_t task_capacity(void)
{
    return TASK_MAX_COUNT;
}

size_t task_count(void)
{
    return active_task_count;
}

const task_control_block_t *task_get_by_index(size_t index)
{
    if (index >= TASK_MAX_COUNT) {
        return NULL;
    }

    return &task_table[index];
}

int task_stack_guard_ok(uint16_t task_id)
{
    const task_control_block_t *task;

    if (task_id >= TASK_MAX_COUNT) {
        return 0;
    }

    task = &task_table[task_id];
    if (task->state == TASK_UNUSED || task->stack_base == NULL) {
        return 0;
    }

    return task->stack_base[0] == TASK_STACK_GUARD_VALUE;
}

int task_create(const char *name,
                task_entry_t entry,
                void *argument,
                uint32_t *stack_memory,
                size_t stack_words)
{
    size_t index;
    task_control_block_t *task;

    if (name == NULL || name[0] == '\0' || entry == NULL ||
        stack_memory == NULL) {
        return TASK_CREATE_ERR_INVALID_ARGUMENT;
    }

    if (stack_words < TASK_MIN_STACK_WORDS) {
        return TASK_CREATE_ERR_STACK_TOO_SMALL;
    }

    for (index = 0U; index < TASK_MAX_COUNT; ++index) {
        if (task_table[index].state == TASK_UNUSED) {
            break;
        }
    }

    if (index == TASK_MAX_COUNT) {
        return TASK_CREATE_ERR_CAPACITY;
    }

    stack_memory[0] = TASK_STACK_GUARD_VALUE;

    task = &task_table[index];
    task->sp = task_build_initial_frame(stack_memory, stack_words, entry,
                                        argument);
    task->stack_base = stack_memory;
    task->stack_words = stack_words;
    task->wake_tick = 0U;
    task->runtime_ticks = 0U;
    task->priority = 0U;
    task->state = TASK_READY;
    task->name = name;
    task->entry = entry;
    task->argument = argument;

    ++active_task_count;

    return (int)task->id;
}

void task_yield(void)
{
    /* TODO: solicitar cambio de contexto. */
}

void task_sleep(uint32_t ticks)
{
    (void)ticks;
    /* TODO: bloquear la tarea actual hasta el tick indicado. */
}
