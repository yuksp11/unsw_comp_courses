// Draw an X
// Reads an integer n from input
// Prints an n x n pattern of asterisks and dashes 
// In the shape of an "X"
// Assume n is odd and >= 5
// by YUKTHA SRI PATHI (z5324137)

#include <stdio.h>

int main(void) {
    int size; 
    printf("Enter size: ");
    scanf("%d", &size);
    int row = 1; 

    while (row <= size) { // put = sign when you let row = 1, when you let row = 0, dont need the = sign 
        int column = 1; // after each line, col resets to 1 everytime
        int asterisk = size;
        while (column <= size) { // to print each line
            if (row == column || row == asterisk) { // to make the diagonal slope of asterisks down 
                printf("*");
            } else {
                printf("-");
            }
            
            column += 1; // incrementing in the while loop for columns, for the downward sloping asterisks
            asterisk -= 1; // decreasing by 1 less everytime for the upward slopping asterisks
        }
        printf("\n"); // next line after every row
        row += 1; // incrementing in the while loop for rows
    }
    return 0;
}