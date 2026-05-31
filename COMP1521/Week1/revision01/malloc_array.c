#include <stdio.h>
#include <stdlib.h>

// #include "malloc_array.h"

int *create_array(int size) {
    int *array = malloc(size * sizeof(int));

    printf("Enter array elements: ");
    for (int i = 0; i < size; i++) {
        scanf("%d", &array[i]);
    }

    return array;
}

void print_double(int *array, int size) {
    printf("Array elements doubled:");
    for (int i = 0; i < size; i++) {
        printf(" %d", array[i] * 2);
    }

    printf("\n");
}
