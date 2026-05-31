// Three or Five
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int n;
    int counter = 1;
    printf("Enter number: ");
    scanf("%d", &n);
    while ( counter < n) { 
        if ( counter % 3 == 0 || counter % 5 == 0) {
            printf("%d\n", counter);
        }
        counter++;
    }
    return 0;
}