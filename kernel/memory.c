#include "memory.h"
#include <stdint.h>

/*   Configuração do heap   */

#define HEAP_START 0x80400000UL
#define HEAP_SIZE (8 * 1024 * 1024) // 8 MB
#define ALIGN8(size) (((size) + 7) & ~7ULL)

#define MIN_SPLIT_SIZE 8

typedef struct block
{
    uint64_t size;
    int free;
    struct block *next;
} block_t;

static uint8_t *heap_base = (uint8_t *)HEAP_START;
static uint8_t *heap_end = (uint8_t *)(HEAP_START + HEAP_SIZE);

static block_t *free_list = 0;

void memory_init(void)
{
    free_list = (block_t *)heap_base;

    free_list->size = HEAP_SIZE - sizeof(block_t);
    free_list->free = 1;
    free_list->next = 0;
}

static void split_block(block_t *block, uint64_t size)
{
    uint64_t remaining_size = block->size - size;

    if (remaining_size <= sizeof(block_t) + MIN_SPLIT_SIZE)
        return;

    block_t *new_block = (block_t *)((uint8_t *)block + sizeof(block_t) + size);

    new_block->size = remaining_size - sizeof(block_t);
    new_block->free = 1;
    new_block->next = block->next;

    block->size = size;
    block->next = new_block;
}

static void coalesce_blocks(void)
{
    block_t *current = free_list;

    while (current && current->next)
    {
        if (current->free && current->next->free)
        {
            current->size += sizeof(block_t) + current->next->size;

            current->next = current->next->next;
        }
        else
        {
            current = current->next;
        }
    }
}

void *kmalloc(uint64_t size)
{
    if (size == 0)
        return 0;

    size = ALIGN8(size);

    block_t *current = free_list;

    while (current)
    {
        if (current->free && current->size >= size)
        {
            split_block(current, size);

            current->free = 0;

            return (void *)((uint8_t *)current + sizeof(block_t));
        }

        current = current->next;
    }

    return 0;
}

/*   Free mínimo   */

void kfree(void *ptr)
{
    if (!ptr)
        return;

    if ((uint8_t *)ptr < heap_base || (uint8_t *)ptr >= heap_end)
        return;

    block_t *block = (block_t *)((uint8_t *)ptr - sizeof(block_t));

    block->free = 1;

    coalesce_blocks();
}

uint64_t memory_used(void)
{
    uint64_t used = 0;
    block_t *current = free_list;

    while (current)
    {
        if (!current->free)
            used += current->size;

        current = current->next;
    }

    return used;
}

uint64_t memory_free(void)
{
    uint64_t free_memory = 0;
    block_t *current = free_list;

    while (current)
    {
        if (current->free)
            free_memory += current->size;

        current = current->next;
    }

    return free_memory;
}

uint64_t memory_total(void)
{
    return HEAP_SIZE;
}