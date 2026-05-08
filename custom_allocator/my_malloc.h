#ifndef MY_MALLOC_H
#define MY_MALLOC_H

#include <stddef.h>

void *my_malloc(size_t size);
void my_free(void *ptr);
void *my_realloc(void *ptr, size_t size);

void my_print_heap(void);

size_t my_heap_size(void);
size_t my_current_payload(void);
size_t my_peak_payload(void);
double my_memory_utilization(void);

#endif