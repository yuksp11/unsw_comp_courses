// Are You Perfect
// Prints all the factors of n
// Prints their sum
// Prints whether n is a perfect number or not
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int num;
    int counter = 1;
    int sum = 0;
    printf("Enter number: ");
    scanf("%d", &num);
    printf("The factors of %d are:\n", num);
    while ( counter <= num ) {
        if ( num % counter == 0 ) { // checking for factor
            printf("%d\n", counter);
            sum = sum + counter;
        }
        counter++;

    }
    printf("Sum of factors = %d\n", sum);
    if ( sum % num == 0) {
        printf("%d is a perfect number\n", num);
    } else {
        printf("%d is not a perfect number\n", num);
    }
    return 0;
}