#include <stdio.h>

void add_one(int *p);

int main(void) {
    int i = 456;
    
    int *z;
    z = &i;
    add_one(z);

    printf("%d\n", i);
    return 0;
}

// give me a pointer to an int variable
// and I'll add one to it
void add_one(int *p) {
    *p = *p + 1;
}

void add_one_broken(int x) {
    x++;
    return;
}