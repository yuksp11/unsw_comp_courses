// Are You Perfect
// Reads a positive integer n from input
// Prints all the factors of n, their sum and indicates if n is a perfect number
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) { 
    int num, counter = 1;
    int sum = 0;
    printf("Enter number: ");
    scanf("%d", &num);
    printf("The factors of %d are:\n", num);
    while (counter <= num) {
        
        if (num % counter == 0) {
            printf("%d\n", counter);
            // adds the numbers that are factors into the variable sum
            sum = sum + counter;
        }       
         
        counter += 1;
    } 
    
    printf("Sum of factors = %d\n", sum);
    if (sum % num ==0) {
        printf("%d is a perfect number\n", num);
    } else {
        printf("%d is not a perfect number\n", num);
    }
    return 0;
}
