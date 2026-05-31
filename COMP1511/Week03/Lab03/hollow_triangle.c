// Draw a Hollow Triangle
// Reads an integer n from input
// Prints a pattern of asterisks forming a hollow triangle
// Assume n is greater than 3
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int size; 
    printf("Enter size: ");
    scanf("%d", &size);
    int row = 0; // ---
    while (row < size) {
        // print a line of 'row +1' asterisks
        int column = 0;       
        while (column < row + 1) {  // after first * it leaves this while loop 0 < 1
            if (row < 2) { // printing first 2 rows as per normal
                printf("*");
            } else if (column == 0 || column == row) { // for the middle rows, printing first star
                printf("*");                           // and last star (diagonal) when (row,column) coordinates
            } else if (row == size - 1) { // for printing last row at the bottom,
                printf("*");              // minus 1 cos row = 0  initially
            } else {
                printf(" ");
            }
                                    // for the second row, column = 0(resets), row = 2(increment)
            column++;               // runs 2 times therefore, 2 * on second line
        }                           // row always + 1
        printf("\n"); // next line after every row
        row = row + 1;
    }
    
    return 0;
}