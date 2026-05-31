#include <stdio.h>

// swap numbers in i and p

int main(void) {
    int i = 456;
    int *p;

    p = &i;

    *p = 24;

    printf("%d\n", i);
    return 0;
}