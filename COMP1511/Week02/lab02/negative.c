// a program to get a number from a user
// Don't be so negative
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int x;
    scanf("%d", &x);
    if (x < 0) {
        printf("Don't be so negative!\n");
    } else if (x > 0) {
        printf("You have entered a positive number.\n");
    } else {
        printf("You have entered zero.\n");
    }    
    return 0;
}
