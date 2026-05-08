#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include "my_malloc.h"

#define NUM_OPS 100000
#define MAX_PTRS 1000
#define MAX_SIZE 512

static double now_seconds(void)
{
    struct timeval tv;

    gettimeofday(&tv, NULL);

    return tv.tv_sec + tv.tv_usec / 1000000.0;
}

static void benchmark_custom_allocator(void)
{
    void *ptrs[MAX_PTRS] = {0};

    double start = now_seconds();

    for (int i = 0; i < NUM_OPS; i++) {

        int index = rand() % MAX_PTRS;
        size_t size = (rand() % MAX_SIZE) + 1;

        if (ptrs[index] == NULL) {

            ptrs[index] = my_malloc(size);

        } else {

            my_free(ptrs[index]);
            ptrs[index] = NULL;
        }
    }

    for (int i = 0; i < MAX_PTRS; i++) {

        if (ptrs[i] != NULL) {
            my_free(ptrs[i]);
        }
    }

    double end = now_seconds();

    double runtime = end - start;
    double throughput = NUM_OPS / runtime;
    double latency_us = (runtime * 1000000.0) / NUM_OPS;

    printf("===== CUSTOM ALLOCATOR =====\n\n");

    printf("Runtime: %.6f seconds\n", runtime);
    printf("Throughput: %.2f ops/s\n", throughput);
    printf("Latency: %.4f us/op\n", latency_us);

    printf("Heap size: %zu bytes\n", my_heap_size());
    printf("Current payload: %zu bytes\n", my_current_payload());
    printf("Peak payload: %zu bytes\n", my_peak_payload());

    printf("Memory utilization: %.2f%%\n",
           my_memory_utilization() * 100.0);

    printf("\n");
}

static void benchmark_glibc_allocator(void)
{
    void *ptrs[MAX_PTRS] = {0};

    double start = now_seconds();

    for (int i = 0; i < NUM_OPS; i++) {

        int index = rand() % MAX_PTRS;
        size_t size = (rand() % MAX_SIZE) + 1;

        if (ptrs[index] == NULL) {

            ptrs[index] = malloc(size);

        } else {

            free(ptrs[index]);
            ptrs[index] = NULL;
        }
    }

    for (int i = 0; i < MAX_PTRS; i++) {

        if (ptrs[i] != NULL) {
            free(ptrs[i]);
        }
    }

    double end = now_seconds();

    double runtime = end - start;
    double throughput = NUM_OPS / runtime;
    double latency_us = (runtime * 1000000.0) / NUM_OPS;

    printf("===== GLIBC MALLOC =====\n\n");

    printf("Runtime: %.6f seconds\n", runtime);
    printf("Throughput: %.2f ops/s\n", throughput);
    printf("Latency: %.4f us/op\n", latency_us);

    printf("\n");
}

int main(void)
{
    printf("===== BENCHMARK STARTED =====\n\n");

    srand(42);
    benchmark_custom_allocator();

    srand(42);
    benchmark_glibc_allocator();

    printf("===== BENCHMARK FINISHED =====\n");

    return 0;
}