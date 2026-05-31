#include <stdio.h>

#define ARRAY_LEN 5

int array[ARRAY_LEN] = {4, 73, 12, 55, 9};

int main(void) {
    for (int i = 0; i < ARRAY_LEN; i++){
        printf("%d", array[i]);
        putchar(' ');
    } 
    putchar('\n');
    return 0;
}