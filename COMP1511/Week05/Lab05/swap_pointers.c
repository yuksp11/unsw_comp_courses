// Using pointers and a function to swap number values
// By YUKTHA SRI PATHI (z5324137)
#include <stdio.h>

void swap_pointers(int *a, int *b);

// This is a simple main function which could be used
// to test your swap_pointers function.
// It will not be marked.
// Only your swap_pointers function will be marked.

int main(void) {
    int first = 1;
    int second = 2;
    
    swap_pointers(&first, &second);
    
    printf("%d, %d\n", first, second);
    return 0;
}

// swap the values in two integers, given as pointers
void swap_pointers(int *a, int *b) {
    int temp = *b; //LHS of the eqn is an empty box
    *b = *a;
    *a =  temp;   
}