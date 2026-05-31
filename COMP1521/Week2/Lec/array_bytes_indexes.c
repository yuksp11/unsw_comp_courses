#include <stdio.h>

#define ARRAY_LEN 5

char array[ARRAY_LEN] = {'h', 'e', 'l', 'l', 'o'};

int main(void) {
    for (int i = 0; i < ARRAY_LEN; i++){
        putchar(array[i]);
    } 
    putchar('\n');
    return 0;
}