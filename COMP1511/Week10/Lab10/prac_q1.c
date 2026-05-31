// Array Hurdle 1
// By Yuktha Sri Pathi (z5324137)

#include <stdio.h>
#define TEST_ARRAY_SIZE 100

// Return the maximum sum of a row in the 2D array.
int max_row_sum(int array[TEST_ARRAY_SIZE][TEST_ARRAY_SIZE], int side_length) {

    int max_sum = 0;

    int row = 0;
    while (row < side_length) {
        // reset row_sum after counting each row
        int row_sum = 0;
        int column = 0;
        while (column < side_length) {
            row_sum = row_sum + array[row][column];
            
            // if the newly calculated row_sum is greater than the max_sum variable
            // update the max_sum variable.
            if (row_sum > max_sum) {
                max_sum = row_sum;
            }
            
            column++;
        }
        
        row++;
    }


    return max_sum;
}

// This is a simple main function which could be used
// to test your max_row_sum function.
// It will not be marked.

int main(void) {
    int test_array[TEST_ARRAY_SIZE][TEST_ARRAY_SIZE] = {
        { 1,    2,    3,    4 },
        { 1,   11,  111,  111 },
        { 1,    1,    1,    1 },
        { 22,  22,    2,    2 }
    };

    int result;

    result = max_row_sum(test_array, 1);
    printf("Max row sum in 1x1 array: %d\n", result);

    result = max_row_sum(test_array, 2);
    printf("Max row sum in 2x2 array: %d\n", result);

    result = max_row_sum(test_array, 3);
    printf("Max row sum in 3x3 array: %d\n", result);

    result = max_row_sum(test_array, 4);
    printf("Max row sum in 4x4 array: %d\n", result);

    return 0;
}
