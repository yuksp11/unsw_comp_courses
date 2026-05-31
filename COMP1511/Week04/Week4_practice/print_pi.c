// Prints the first n digits of pi, where n is specified 
// by the user

#include <stdio.h>

#define MAX_DIGITS 10

int main(void) {
    int pi[MAX_DIGITS] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    int num_digits;
    int i = 0; 
    printf("How many digits of pi would you like to print? ");
    scanf("%d", &num_digits);
    
    if (num_digits == 1) {
        printf("%d", pi[i]);
    } else if (num_digits > 1) {
        printf("%d.", pi[i]);
        while ((i+1) < num_digits) { // whatever you start from
            printf("%d", pi[i+1]); // have the same starting point here as well
            i++;
        }
    }
    printf("\n");
    return 0;
}


    