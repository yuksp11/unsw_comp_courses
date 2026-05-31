#include <stdio.h>

#define N_COLS  3
#define N_ROWS  5

void daily_avg_temp(int daily_temperature[N_COLS][N_ROWS]);

int main(int argc, char **argv) {
    // each row is a different day, every day the temperature is taken 5 times
    int daily_temperature[N_COLS][N_ROWS] = { {19, 21, 25, 27, 23},
                                    {24, 31, 34, 29, 26},
                                    {22, 23, 20, 19, 17} };
    daily_avg_temp(daily_temperature);
}

// print the average temperature each day for the three days we have data for
void daily_avg_temp(int daily_temperature[N_COLS][N_ROWS]) {
    for (int i = 0; i < N_COLS; i++) {
        int sum = 0;
        for (int j = 0; j < N_ROWS; j++) {
            sum += daily_temperature[i][j];
        }
        int avg = sum/N_ROWS;
        printf("Average temperature for day %d = %d\n", i, avg);
    }

}
