#include <stdio.h>

// The dimensions of the map
#define MAP_ROWS 10
#define MAP_COLUMNS 10

#define EXPLORED 1
#define UNEXPLORED 0

// Helper Function: Print out the map as a 2D grid
void print_map(int map[MAP_ROWS][MAP_COLUMNS], int t_row, int t_column);

int main(void) {
    int map[MAP_ROWS][MAP_COLUMNS] = {0};

    // Set up tourist roughly in the middle of the map
    int tourist_row = MAP_ROWS/2;
    int tourist_column = MAP_COLUMNS/2;

    print_map(map, tourist_row, tourist_column);

    // Looping for multiple "turns"
    int keep_looping = 1;
    while (keep_looping) {
        // Track where we've been
        map[tourist_row][tourist_column] = EXPLORED;
3
        printf("Type in 2,4,6 or 8 to move in that num-pad direction: ");
        int input = 0;
        int input_result = scanf("%d", &input);
        if (input_result != 1) {
            keep_looping = 0;
        } else {
            // input was a number
            // check which direction to go
            if (input == 8) {
                // up
                tourist_row--;
            } else if (input == 6) {
                // right
                tourist_column++;
            } else if (input == 4) {
                // left
                tourist_column--;
            } else if (input == 2) {
                // down
                tourist_row++;
            } else {
                // invalid or any other number
                keep_looping = 0;
            }
        }

        // Check if we've gone off the map
        // Clamp to legal map positions
        if (tourist_row < 0) {
            // top
            tourist_row = 0;
        } else if (tourist_row >= MAP_ROWS) {
            // bottom
            tourist_row = MAP_ROWS - 1;
        } else if (tourist_column < 0) {
            // left
            tourist_column = 0;
        } else if (tourist_column >= MAP_COLUMNS) {
            // right
            tourist_column = MAP_COLUMNS - 1;
        }

        print_map(map, tourist_row, tourist_column);

        // check to see if current location was already explored
        if (map[tourist_row][tourist_column] == EXPLORED) {
            printf("I have already been here, HOW BORING!\n");
            keep_looping = 0;
        }
    }
    return 0;
}


// Prints the map, by printing the integer value stored in
// each element of the 2-dimensional map array.
// Prints a T instead at the position t_row, t_col
void print_map(int map[MAP_ROWS][MAP_COLUMNS], int t_row, int t_column) {
    int row = 0;
    while (row < MAP_ROWS) {
        int column = 0;
        while (column < MAP_COLUMNS) {
            if(t_row == row && t_column == column) {
                printf("T ");
            } else {
                printf("%d ", map[row][column]);
            }
            column++;
        }
        row++;
        printf("\n");
    }
}
