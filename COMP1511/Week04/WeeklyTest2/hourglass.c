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
    int counter = size + 1;
    int column;
    while (row <= size){
        column = 1;
         while (column <= size){  // checking beginning & ending
            if (row >= 2 && column >= row && column <= (counter - row)) {
                printf("%d", num1); // for top half of hourglass
            }
             else if (row > (counter/2) && column <= row && column >= (counter - row)) {
                if (size-row == 0) { // printing 3,2,1
                    printf("-"); 
                }
                else {
                    printf("%d", size-row);  // bottom half of hourglass
                }
             }
              else {
                printf("-");    
              }
                 column++;
        }
           printf("\n");
           row += 1;
           num1++;
    }
    return 0;
}

