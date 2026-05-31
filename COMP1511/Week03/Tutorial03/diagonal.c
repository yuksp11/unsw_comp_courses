#include <stdio.h>

int main(void) { 
    int integer;
    printf("Please enter an integer: ");
    scanf("%d", &integer);
    
    int row = 1; 

    while ( row <= integer ) {
        int column = 1;
        while (column <= integer ) {
            if (row == column) {
                printf("*");
            } else {
                printf("-");
            }
            
            column += 1;
        }
        printf("\n");
        row += 1;
    }
     return 0;
}