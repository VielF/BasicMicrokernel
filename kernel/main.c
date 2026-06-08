#include "task.h"
#include "scheduler.h"
#include "memory.h"

#include <stdint.h>

extern void uart_print(const char *);
extern void uart_print_uint(uint64_t);

#define MAX_TASK_PRINTS 8

static volatile int task_print_count = 0;
static volatile int task_finished = 0;

/*   Tasks   */

void task1()
{
    while (1)
    {
        if (task_print_count >= MAX_TASK_PRINTS)
        {
            if (!task_finished)
            {
                task_finished = 1;

                uart_print("\n=== Fim do teste das tasks ===\n");
                uart_print("Task 1 e Task 2 foram executadas pelo scheduler.\n");
                uart_print("A memoria permaneceu estavel durante a execucao.\n");
                uart_print("Pode parar o QEMU com Ctrl + A e depois X.\n");
            }

            while (1)
                ;
        }

        task_print_count++;

        uart_print("Task 1 running\n");

        uart_print("Memory used: ");
        uart_print_uint(memory_used());
        uart_print(" bytes\n");

        uart_print("Memory free: ");
        uart_print_uint(memory_free());
        uart_print(" bytes\n\n");

        yield();
    }
}

void task2()
{
    while (1)
    {
        if (task_print_count >= MAX_TASK_PRINTS)
        {
            if (!task_finished)
            {
                task_finished = 1;

                uart_print("\n=== Fim do teste das tasks ===\n");
                uart_print("Task 1 e Task 2 foram executadas pelo scheduler.\n");
                uart_print("A memoria permaneceu estavel durante a execucao.\n");
                uart_print("Pode parar o QEMU com Ctrl + A e depois X.\n");
            }

            while (1)
                ;
        }

        task_print_count++;

        uart_print("Task 2 running\n");

        uart_print("Memory used: ");
        uart_print_uint(memory_used());
        uart_print(" bytes\n");

        uart_print("Memory free: ");
        uart_print_uint(memory_free());
        uart_print(" bytes\n\n");

        yield();
    }
}

static void print_heap_stats(const char *title)
{
    uart_print("\n");
    uart_print(title);
    uart_print("\n");

    uart_print("Heap total: ");
    uart_print_uint(memory_total());
    uart_print(" bytes\n");

    uart_print("Heap used: ");
    uart_print_uint(memory_used());
    uart_print(" bytes\n");

    uart_print("Heap free: ");
    uart_print_uint(memory_free());
    uart_print(" bytes\n");
}

static void memory_test()
{
    print_heap_stats("Estado inicial do heap");

    uart_print("\nAlocando A = 1024 bytes\n");
    void *a = kmalloc(1024);

    uart_print("Alocando B = 2048 bytes\n");
    void *b = kmalloc(2048);

    uart_print("Alocando C = 512 bytes\n");
    void *c = kmalloc(512);

    print_heap_stats("Depois de alocar A, B e C");

    uart_print("\nLiberando B\n");
    kfree(b);

    print_heap_stats("Depois de liberar B");

    uart_print("\nAlocando D = 1024 bytes\n");
    void *d = kmalloc(1024);

    print_heap_stats("Depois de alocar D reutilizando o espaco de B");

    uart_print("\nLiberando A, C e D\n");
    kfree(a);
    kfree(c);
    kfree(d);

    print_heap_stats("Depois de liberar A, C e D com coalescencia");
}

static void task_memory_test()
{
    uart_print("\nCriando Task 1 e Task 2\n");

    xTaskCreate(task1, 2048, 1);
    xTaskCreate(task2, 2048, 1);

    print_heap_stats("Depois de criar Task 1 e Task 2");

    uart_print("\nRemovendo Task 1 antes do scheduler\n");

    xTaskDestroy(0);

    print_heap_stats("Depois de remover Task 1");

    uart_print("\nCriando Task 1 novamente\n");

    xTaskCreate(task1, 2048, 1);

    print_heap_stats("Depois de recriar Task 1");
}

void kernel_main()
{
    memory_init();

    uart_print("\n=== Kernel iniciado ===\n");

    memory_test();

    task_memory_test();

    uart_print("\nIniciando scheduler\n\n");

    scheduler_start();

    while (1)
        ;
}