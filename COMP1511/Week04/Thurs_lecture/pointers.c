#include <stdio.h>

int main(void) {
    int i = 456;

    int *p; // the * makes it a pointer

    p = &i; // give me the pointer(address) to i -> &
    *p = 24;
    i = 37;


    printf("%d\n", *p);
    return 0;

}