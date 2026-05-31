#include <stdio.h>

int main(void) {
    // we can put all the ASCII codes in array and
    // then print every array element
    // we need to track the array size (should be a #define)
    int ascii_codes[14] = { 'A', 'n', 'd', 'r', 'e', 'w', ' ',
                           'R', 'o', 'c', 'k', 's', '!', '\n' }; //initialising in one go

    int i = 0;
    while (i < 14) {
        putchar(ascii_codes[i]);
        i = i + 1;
    }

    return 0;
}