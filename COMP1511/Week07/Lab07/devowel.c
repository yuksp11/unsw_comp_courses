//Devowelling Text
//reads characters from its input
//and writes the same characters to its output,
//except it does not write lower case vowels 
//('a', 'e', 'i', 'o', 'u')
//By Yuktha Sri Pathi (z5324137)

#include <stdio.h>

int is_vowel(int character);

int main(void) {
    // use getchar to read characters
    int character = getchar();

    while (character != EOF) {
        // != 1 refers to when the character is not a lower case vowel
        if (is_vowel(character) != 1) {
            // use putchar to output each character
            putchar(character);
        }
        // to repeat in a loop
        character = getchar();
        
    }
    return 0;
}

// function that returns 1 when the character is a lower case vowel
// and returns 0 otherwise

int is_vowel(int character) {
    // all the possible lower case vowels
    if (character == 'a' || character == 'e' || character == 'i'
                         || character == 'o'|| character == 'u') {
        return 1;
    } else {
        return 0;
    }
}