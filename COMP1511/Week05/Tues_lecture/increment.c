#include <stdio.h>

void increment_int(int n);
void increment_ptr(int *n);

int main(void) {
    int i = 100;
    // create a pointer called ip that points at i
    // it stores the address of i
    int *ip = &i;
    increment_int(i);
    printf("i, %d, hasn't changed.\n", i);
    increment_ptr(ip);
    printf("i, %d, has now changed.\n", i);

    return 0;
}


// This function will have no effect!
// It only modifies it's own variable `n`,
void increment_int(int n) {
    n = n + 1;
}


// This function will affect whatever n is pointing at
void increment_ptr(int *n) {
    *n = *n + 1;
}