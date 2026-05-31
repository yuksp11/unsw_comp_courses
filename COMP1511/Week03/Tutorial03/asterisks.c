#include <stdio.h>

int main(void) { 
    int integer, counter = 1;
    printf("Please enter an integer: ");
    scanf("%d", &integer);
    while (counter <= integer ) {
        printf("*\n");
        counter += 1;
    }
     return 0;
}
    
    