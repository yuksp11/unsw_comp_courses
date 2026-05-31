// Print the Absolute Multiple of Two Integers
// Reads 2 integers and prints their absolute multiple
// Given a and b as inputs, it should print the absolute value of a times b
// If this is zero, it should print the word "zero" instead
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int num_1, num_2;
    int multiply;
    int absolute;
    scanf( "%d %d", &num_1, &num_2 );
    multiply = num_1 * num_2;
    if ( multiply < 0 ) {
        absolute = multiply * (-1);
        printf("%d\n", absolute);
    } else if ( multiply == 0) {
        printf("zero\n");  
    } else {
        printf("%d\n", multiply);
    }
    return 0;

}


