#include "task.h"
#include "memory.h"
#include <stdint.h>

TCB tasks[MAX_TASKS];
int task_count = 0;

void xTaskCreate(void (*task)(void),
                 uint32_t stack_size,
                 int priority)
{
    if (task_count >= MAX_TASKS)
        return;

    if (stack_size == 0)
        stack_size = DEFAULT_STACK_SIZE;

    TCB *t = &tasks[task_count];

    t->stack = (uint8_t *)kmalloc(stack_size);

    if (!t->stack)
        return;

    uint64_t *sp = (uint64_t *)(t->stack + stack_size);

    for (int i = 0; i < 31; i++)
        t->regs[i] = 0;

    /* Configurar contexto inicial */

    t->regs[0] = (uint64_t)task; // ra
    t->regs[1] = (uint64_t)sp;   // sp

    t->entry = task;
    t->priority = priority;

    task_count++;
}

void xTaskDestroy(int index)
{
    if (index < 0 || index >= task_count)
        return;

    if (tasks[index].stack)
    {
        kfree(tasks[index].stack);
        tasks[index].stack = 0;
    }

    for (int i = index; i < task_count - 1; i++)
    {
        for (int j = 0; j < 31; j++)
            tasks[i].regs[j] = tasks[i + 1].regs[j];

        tasks[i].entry = tasks[i + 1].entry;
        tasks[i].priority = tasks[i + 1].priority;
        tasks[i].stack = tasks[i + 1].stack;
    }

    task_count--;
}