include <stdio.h>
#include <stdlib.h>

int rhyming_count(char word1[], char word2[]);
int letter_is_anywhere_in_word(int letter, char word[]);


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
    while (word1[i] != '\0' ) {
        
        if (letter_is_anywhere_in_word(word[i], word2)) {
            r_count++;
        }
        i++;
    }
    return r_count;
}

//return 1 if letter occurs anywhere in word
//return 0, otherwise
//e.g if letter is 'e' and word is "Andrew", returns 1
//or letter is 'k' and word is 'cat' returns 0
int letter_is_anywhere_in_word(int letter, char word[]) {
    int i = 0;
    while (word[i] != '\0') {
        if (word[i] == letter) {
            return 1;
        }
        i++;
    }
    //didn't find letter anywhere in word
    return 0;
}
