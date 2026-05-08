#include <unistd.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include "my_malloc.h"

#define ALIGNMENT 8
#define MIN_SPLIT_SIZE 16

typedef struct block_header {
    size_t size;
    int is_free;
    struct block_header *next;
    struct block_header *prev;
} block_header;

#define HEADER_SIZE sizeof(block_header)
#define FOOTER_SIZE sizeof(size_t)

static block_header *head = NULL;
static block_header *tail = NULL;

static size_t total_heap_size = 0;
static size_t current_payload = 0;
static size_t peak_payload = 0;

static size_t align8(size_t size)
{
    return (size + (ALIGNMENT - 1)) & ~(ALIGNMENT - 1);
}

static size_t total_block_size(size_t payload_size)
{
    return HEADER_SIZE + payload_size + FOOTER_SIZE;
}

static void write_footer(block_header *block)
{
    char *footer_addr = (char *)block + HEADER_SIZE + block->size;
    *((size_t *)footer_addr) = block->size;
}

static void update_payload_on_alloc(size_t size)
{
    current_payload += size;

    if (current_payload > peak_payload) {
        peak_payload = current_payload;
    }
}

static void split_block(block_header *block, size_t requested_size)
{
    size_t old_size = block->size;

    if (old_size < requested_size + HEADER_SIZE + FOOTER_SIZE + MIN_SPLIT_SIZE) {
        return;
    }

    char *new_block_addr = (char *)block + HEADER_SIZE + requested_size + FOOTER_SIZE;
    block_header *new_block = (block_header *)new_block_addr;

    new_block->size = old_size - requested_size - HEADER_SIZE - FOOTER_SIZE;
    new_block->is_free = 1;

    new_block->next = block->next;
    new_block->prev = block;

    if (block->next != NULL) {
        block->next->prev = new_block;
    }

    block->next = new_block;

    if (tail == block) {
        tail = new_block;
    }

    block->size = requested_size;

    write_footer(block);
    write_footer(new_block);
}

static block_header *coalesce(block_header *block)
{
    if (block->next != NULL && block->next->is_free) {
        block_header *next_block = block->next;

        block->size = block->size + HEADER_SIZE + FOOTER_SIZE + next_block->size;
        block->next = next_block->next;

        if (next_block->next != NULL) {
            next_block->next->prev = block;
        }

        if (tail == next_block) {
            tail = block;
        }

        write_footer(block);
    }

    if (block->prev != NULL && block->prev->is_free) {
        block_header *prev_block = block->prev;

        prev_block->size = prev_block->size + HEADER_SIZE + FOOTER_SIZE + block->size;
        prev_block->next = block->next;

        if (block->next != NULL) {
            block->next->prev = prev_block;
        }

        if (tail == block) {
            tail = prev_block;
        }

        write_footer(prev_block);

        block = prev_block;
    }

    return block;
}

void *my_malloc(size_t size)
{
    if (size == 0) {
        return NULL;
    }

    size_t aligned_size = align8(size);

    block_header *current = head;

    while (current != NULL) {
        if (current->is_free && current->size >= aligned_size) {
            split_block(current, aligned_size);

            current->is_free = 0;
            update_payload_on_alloc(current->size);

            write_footer(current);

            return (void *)(current + 1);
        }

        current = current->next;
    }

    size_t total_size = total_block_size(aligned_size);

    block_header *new_block = sbrk(total_size);

    if (new_block == (void *) -1) {
        return NULL;
    }

    total_heap_size += total_size;

    new_block->size = aligned_size;
    new_block->is_free = 0;
    new_block->next = NULL;
    new_block->prev = tail;

    update_payload_on_alloc(new_block->size);

    if (head == NULL) {
        head = new_block;
    }

    if (tail != NULL) {
        tail->next = new_block;
    }

    tail = new_block;

    write_footer(new_block);

    return (void *)(new_block + 1);
}

void my_free(void *ptr)
{
    if (ptr == NULL) {
        return;
    }

    block_header *block = (block_header *)ptr - 1;

    if (!block->is_free) {
        current_payload -= block->size;
    }

    block->is_free = 1;
    write_footer(block);

    coalesce(block);
}

void *my_realloc(void *ptr, size_t size)
{
    if (ptr == NULL) {
        return my_malloc(size);
    }

    if (size == 0) {
        my_free(ptr);
        return NULL;
    }

    block_header *old_block = (block_header *)ptr - 1;
    size_t aligned_size = align8(size);

    if (old_block->size >= aligned_size) {
        size_t old_size = old_block->size;

        split_block(old_block, aligned_size);

        if (old_block->size < old_size) {
            current_payload -= (old_size - old_block->size);
        }

        return ptr;
    }

    void *new_ptr = my_malloc(size);

    if (new_ptr == NULL) {
        return NULL;
    }

    memcpy(new_ptr, ptr, old_block->size);
    my_free(ptr);

    return new_ptr;
}

void my_print_heap(void)
{
    block_header *current = head;
    int index = 0;

    printf("\nHeap blocks:\n");

    while (current != NULL) {
        printf("Block %d | size: %zu | is_free: %d | address: %p\n",
               index,
               current->size,
               current->is_free,
               (void *)current);

        current = current->next;
        index++;
    }

    printf("\n");
}

size_t my_heap_size(void)
{
    return total_heap_size;
}

size_t my_current_payload(void)
{
    return current_payload;
}

size_t my_peak_payload(void)
{
    return peak_payload;
}

double my_memory_utilization(void)
{
    if (total_heap_size == 0) {
        return 0.0;
    }

    return (double)peak_payload / (double)total_heap_size;
}