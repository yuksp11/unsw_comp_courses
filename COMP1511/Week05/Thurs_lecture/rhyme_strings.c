include <stdio.h>
#include <stdlib.h>

int rhyming_count(char word1[], char word2[]);



int main(int argc, char *argv[]) {

    if (argc != 3) {
        printf("give me 2 words on command line\n");

        return 1;
    }

    int score = rhyming_count(argv[1], argv[2]);
    printf("Rhyming score is %d\n", score);

    return 0;
}
 
 // given 2 words in char arrays ended with zero
 // rhyming_count returns a count of how many places
 // have the same letter in both words
int rhyming_count(char word1[], char word2[]) {
    int r_count = 0;
    int i = 0;
    while (word1[i] != 0 && word2[i] != 0) {
        // if there is a same letter(ASCII code) at the same position, increment and return it
        if (word1[i] == word2[i]) {
            r_count++;
        }
        i++;
    }
    return r_count;
}
