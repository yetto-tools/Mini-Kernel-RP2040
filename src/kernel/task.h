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

typedef enum {
    TASK_CREATE_ERR_INVALID_ARGUMENT = -1,
    TASK_CREATE_ERR_STACK_TOO_SMALL = -2,
    TASK_CREATE_ERR_CAPACITY = -3
} task_create_error_t;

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

void task_system_init(void);
size_t task_capacity(void);
size_t task_count(void);
const task_control_block_t *task_get_by_index(size_t index);
int task_stack_guard_ok(uint16_t task_id);
int task_create(const char *name,
                task_entry_t entry,
                void *argument,
                uint32_t *stack_memory,
                size_t stack_words);
void task_yield(void);
void task_sleep(uint32_t ticks);

#endif
