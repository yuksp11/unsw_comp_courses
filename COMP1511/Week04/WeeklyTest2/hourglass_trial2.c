// Print an Hourglass
// enter an integer n
// prints an nxn pattern containing an hourglass
// hourglass will contain positive integers that decrease from the middle
// , all surrounded by hyphens "-"
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int size;
    printf("Please enter a size: ");
    scanf("%d", &size);
    
    int row = 1; 
    int num1 = 0;
    int counter = size;
    int i = 1;
    int column;


    while ( row <= size ) { 
        column = 1;
        i = 1;
        while ( column <= size ) { 
            if (  row >= 2 && row >= (column + 1) && column < (counter - i) ) {
                printf("%d", num1);
            } else {
                printf("-");
            }
            column++;              
        }
        printf("\n"); 
        row += 1; 
        i++;
        num1++;
    }
    return 0; 
}

