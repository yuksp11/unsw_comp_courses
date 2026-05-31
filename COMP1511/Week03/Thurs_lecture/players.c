
#include <stdio.h>

#define NUM_PLAYERS 4

int main(void) {
    int scores[NUM_PLAYERS] = { 0 };

    // assigning values directly to indexes
    scores[0] = 55;
    scores[1] = 84;
    scores[2] = 32;
    scores[3] = 61;

    // loop through and display all scores
    int i = 0;
    while (i < NUM_PLAYERS ) {
        printf("Player %d has scored %d points.\n", i, scores[i]);
        i++;
    }

    // loop through and find highest scoring player
    int j = 1;
    int highest_player_so_far = 0;
    while (j < NUM_PLAYERS ) {
        if (scores[i] > scores[highest_player_so_far]) {
            highest_player_so_far = j;
        }
        j++;
    }
    printf("Player %d has the highest score of %d.\n",
            highest_player_so_far,score[highest_player_so_far]);


    return 0;

}