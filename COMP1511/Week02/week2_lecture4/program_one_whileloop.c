#include <stdio.h>

int main(void) {
    // read an integer n
    // and loop n times
    int n;

    int sentinal = 1;
    while (sentinal == 1) {
        printf("Enter n: ");
        scanf("%d", &n);
        
        if (n % 2 == 0) { // if n is divisible by 2 and leaves no remainder,
            printf("Even\n"); // it is an even number
        } else {
            printf("Odd\n");
        }
        if (n == 0) {
            printf("Good-bye\n");
            sentinal = 0;
        
        }
    }

    return 0;
}