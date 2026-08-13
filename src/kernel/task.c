#include "kernel/task.h"

static task_control_block_t task_table[TASK_MAX_COUNT];
static size_t active_task_count;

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
    task->sp = &stack_memory[stack_words];
    task->stack_base = stack_memory;
    task->stack_words = stack_words;
    task->wake_tick = 0U;
    task->runtime_ticks = 0U;
    task->priority = 0U;
    task->state = TASK_SUSPENDED;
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
