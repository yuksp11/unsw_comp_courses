#include <stdio.h>

int main(void) {  // read an integer n
    // print an n x n triangle of x asterisks
    int n;
    printf("How many asterisks? ");
    scanf("%d", &n);

    int row = 0; // ---
    while (row < n) {
        // print a line of 'row +1' asterisks
        int column = 0;       
        while (column < row + 1) {  
            printf("*");       
            column++;
        }
        printf("\n");
        row = row + 1;
    }
    printf("\n");

    return 0;
}