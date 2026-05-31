// Create a function that sums up each row in an array and stores
// the sum in the last column
/*

x x x _
x x x _
x x x _
x x x _
x x x _

*/

// assuming that the last col is empty
void row_sum(int row, int col, int boxes[row][col]) {

    int i = 0;
    int j = 0;
    int row_sum = 0;


    while (i < row) {
        // Reset the row_sum for each row
        row_sum = 0;
        // Reset the j value to zero
        j = 0;
        // loop until col - 1 because you want to sum only
        // the first 2 columns, reserving the last column 
        // to store the sum of each row
        while (j < (col - 1)) {
            row_sum = row_sum + boxes[[i]][j];

            j++;
        }
        // leaves the while loop when:
        // j = col - 1
        // which is the column index of the last column
        // thus, can store the sum of the row in the last 
        // column index
        boxes[i][j] = row_sum;
        i++;

    }

}

// Function that finds the largest element in a 2D array

int largest_num(int row, int col, int boxes[row][col]) {

    int i = 0
    int j = 0;
    // the very element i start on
    // when i start looping through my array
    // "this is the largest element i have seen so far"
    int largest = boxes[0][0];

    while (i < row) {

        j = 0;
        while (j < row) {
            // check: is this value strictly larger than the largest?
            if (boxes[i][j] > largest) {
                // 'largest' variable always stores the largest number
                largest = boxes[i][j];
            }

            j++;
        }
        i++;
    }
    return largest;

}