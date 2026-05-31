int minefield_squares_number = SIZE * SIZE;
            hidden_safe_counter = game_won(minefield);
            if (minefield_squares_number - hidden_safe_counter == num_mines) {
                won++;
            }

int game_won(int minefield[SIZE][SIZE]) {
    int i = 0;
    int hidden_safe_counter = 0;
    while (i < SIZE) {
        int j = 0;
        while (j < SIZE) {
            if (minefield[i][j] == HIDDEN_SAFE) {
                hidden_safe_counter++;
            }
            j++;
        }
        i++;
    }
    return hidden_safe_counter;
}