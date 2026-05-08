#include <stdio.h>
#include "my_malloc.h"

int main()
{
    printf("===== CUSTOM ALLOCATOR TEST =====\n\n");

    /*
     * İlk allocationlar
     */
    void *a = my_malloc(24);
    void *b = my_malloc(32);
    void *c = my_malloc(40);

    printf("Initial heap:\n");
    my_print_heap();

    /*
     * Free + reuse testi
     */
    my_free(b);

    printf("After freeing block b:\n");
    my_print_heap();

    /*
     * Split testi
     */
    void *d = my_malloc(16);

    printf("After allocating block d (split expected):\n");
    my_print_heap();

    /*
     * Coalescing testi
     */
    my_free(c);

    printf("After freeing block c (coalescing expected):\n");
    my_print_heap();

    /*
     * Realloc testi
     */
    int *arr = (int *)my_malloc(5 * sizeof(int));

    for (int i = 0; i < 5; i++) {
        arr[i] = i + 1;
    }

    printf("Original realloc array:\n");

    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    arr = (int *)my_realloc(arr, 10 * sizeof(int));

    printf("After realloc:\n");

    for (int i = 0; i < 5; i++) {
        printf("%d ", arr[i]);
    }

    printf("\n");

    /*
     * Cleanup
     */
    my_free(a);
    my_free(d);
    my_free(arr);

    printf("\nFinal heap state:\n");
    my_print_heap();

    printf("===== TEST FINISHED =====\n");

    return 0;
}