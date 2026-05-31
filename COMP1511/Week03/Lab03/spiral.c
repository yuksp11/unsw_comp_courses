// Spiral
// Reads an integer n from standard input
// Prints an nxn pattern of asterisks and dashes in the shape of a spiral
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int size; 
    printf("Enter size: ");
    scanf("%d", &size);
    int row = 1; 

    while (row <= size) {
        int column = 1;
        while (column <= size) {
            if (row == 1 || row == size) { // first and last row full of asterisks
                printf("*"); 
            } else if (column == size ) {
                printf("*");
            } else if (row != 2 && column == 1) {
                printf("*");
            } else if (row == 3 && column != (size - 1) ) {
                printf("*");
            } else if ( row >= 3 && row <= (size - 2) && column == (size - 2) ) {
                printf("*");
            } else if (column >= 3 && column <= (size - 2) && row == (size -2) ) {
                printf("*");
            } else {
                printf("-");
            }
            column++;
        }
        printf("\n");
        row++;    
    }  
    return 0;
}