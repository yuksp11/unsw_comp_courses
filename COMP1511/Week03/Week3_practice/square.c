// To print a sqaure made entirely out of asterisks
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int size;
    int row = 1;
    printf("Please enter an integer: ");
    scanf("%d", &size);
    while ( row <= size ) {
        int column = 1;
        int asterisk = size;
        while ( column <= size ) {
            if ( row == column || row == asterisk ) {
            printf("*");
            } else {
                printf("-");
            }
            column++;
            asterisk -= 1 ;
        }
        printf("\n");
        row++;
    }
    return 0;
}