// Three or Five
// Reads a positive integer n 
// Prints all the positive integers < n divisible by 3 or 5
// Ascending order
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) { 
    int num, counter = 1;
    printf("Enter number: ");
    scanf("%d", &num);
    while (counter < num) {
        
        if ( counter % 3 == 0 || counter % 5 == 0) {
            printf("%d\n", counter);
        }       
         
        counter += 1;
    } 

    return 0;
    }


