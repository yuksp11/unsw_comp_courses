// square 3
// ***
// ***
// *** 

#include <stdio.h>

int main(void) {  // read an integer n
    // print an n x n square of x asterisks
    int n;
    printf("How many asterisks? ");
    scanf("%d", &n);

    int row = 0; // ---
    while (row < n) {

        int column = 0;        //  |
        while (column < n) {   //  |
            printf("*");       //  |
            column = column + 1;
        }
        printf("\n");
        row = row + 1;
    }
    printf("\n");

    return 0;
}
