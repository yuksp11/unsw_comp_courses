// Print out pi to a certain number of digits
// prints out the first n digits of pi, where n is specified by the user
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

#define MAX_DIGITS 10

int main(void) {
    int digits;
    int pi[MAX_DIGITS] = {3, 1, 4, 1, 5, 9, 2, 6, 5, 3};
    printf("How many digits of pi would you like to print? ");
    scanf("%d", &digits);
    int i = 1;
    if (digits == 1) {
        printf("%d", pi[0]);
    } else if (digits > 1) {
        printf("%d.", pi[0]);
        while (i < digits) {
            printf("%d", pi[i]);
            i++;
        }
        
    }
    printf("\n");
    return 0;
}

