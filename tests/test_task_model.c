#include "kernel/task.h"

#include <assert.h>
#include <stddef.h>

static void test_entry(void *argument)
{
    (void)argument;
}

int main(void)
{
    size_t index;

    task_system_init();

    assert(task_capacity() == TASK_MAX_COUNT);
    assert(task_count() == 0U);
    assert(task_get_by_index(TASK_MAX_COUNT) == NULL);

    for (index = 0U; index < task_capacity(); ++index) {
        const task_control_block_t *task = task_get_by_index(index);

        assert(task != NULL);
        assert(task->id == (uint16_t)index);
        assert(task->state == TASK_UNUSED);
        assert(task->sp == NULL);
        assert(task->stack_base == NULL);
        assert(task->stack_words == 0U);
        assert(task->wake_tick == 0U);
        assert(task->runtime_ticks == 0U);
        assert(task->name == NULL);
        assert(task->entry == NULL);
        assert(task->argument == NULL);
    }

    {
        uint32_t short_stack[TASK_MIN_STACK_WORDS - 1U];

        assert(task_create("", test_entry, NULL, short_stack,
                           TASK_MIN_STACK_WORDS - 1U) ==
               TASK_CREATE_ERR_INVALID_ARGUMENT);
        assert(task_create("short", test_entry, NULL, short_stack,
                           TASK_MIN_STACK_WORDS - 1U) ==
               TASK_CREATE_ERR_STACK_TOO_SMALL);
        assert(task_create("null-entry", NULL, NULL, short_stack,
                           TASK_MIN_STACK_WORDS - 1U) ==
               TASK_CREATE_ERR_INVALID_ARGUMENT);
    }

    {
        uint32_t stacks[TASK_MAX_COUNT][TASK_MIN_STACK_WORDS];

        for (index = 0U; index < TASK_MAX_COUNT; ++index) {
            const int id = task_create("test", test_entry, &stacks[index][1],
                                       stacks[index], TASK_MIN_STACK_WORDS);
            const task_control_block_t *task;

            assert(id == (int)index);
            task = task_get_by_index(index);
            assert(task != NULL);
            assert(task->state == TASK_READY);
            assert(task->stack_base == stacks[index]);
            assert(((uintptr_t)task->sp & (uintptr_t)0x7U) == 0U);
            assert(task->sp >= &stacks[index][1]);
            assert(task->sp + TASK_INITIAL_FRAME_WORDS <=
                   &stacks[index][TASK_MIN_STACK_WORDS]);
            assert(task->sp[8] ==
                   (uint32_t)(uintptr_t)&stacks[index][1]);
            assert(task->sp[14] == (uint32_t)(uintptr_t)test_entry);
            assert(task->sp[15] == TASK_INITIAL_XPSR);
            assert(task->entry == test_entry);
            assert(task->argument == &stacks[index][1]);
            assert(task_stack_guard_ok((uint16_t)index) == 1);
        }

        assert(task_count() == TASK_MAX_COUNT);
        assert(task_create("overflow", test_entry, NULL, stacks[0],
                           TASK_MIN_STACK_WORDS) == TASK_CREATE_ERR_CAPACITY);
        assert(task_stack_guard_ok(TASK_INVALID_ID) == 0);

        stacks[0][0] = 0U;
        assert(task_stack_guard_ok(0U) == 0);
    }

    return 0;
}
