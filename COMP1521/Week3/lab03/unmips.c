#include <stdio.h>

int main(void) {
    //       MIPS program in `unmips.s`

    char current[73] = {0};
    char next[73] = {0};

    // The first line will consist of 70 characters, each either a 0 or 1
    scanf("%70s", &current[1]);

    int rows, pattern;
    // The second line will be a positive integer less than 1000.
    scanf("%d", &rows);
    // The third line will be an integer greater than or equal to 0 
    // and less than 1000.
    scanf("%d", &pattern);

    for (int i = 0; i < rows; i++) {
        for (int j = 1; j <= 70; j++){
            // finding right, mid and left neighbours
            // left = 1 if neighbour is '1'
            int left = current[j - 1] == '1';

            int mid = current[j] == '1';

            int right = current[j + 1] == '1';
            // combine into a 3-bit index (0-7)
            int index = left * 4 + mid * 2 + right;

            int shifted = pattern;
            for (int k = 0; k < index; k++) {
                shifted =  shifted/2;
            }
            // print @ if bit is 1, space if 0
            if (shifted % 2 == 1) {
                next[j] = '1';
                printf("@");
            } else {
                next[j] = '0';
                printf(" ");
            }
        }
        printf("\n");
        // copy next row into current
        for (int j = 1; j <= 70; j++) {
            current[j] = next[j];
        }
    }

    return 0;
}
