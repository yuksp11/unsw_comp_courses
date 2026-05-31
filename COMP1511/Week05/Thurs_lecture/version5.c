#include <stdio.h>

int main(void) {

    // same as last version except use a char array

    char ascii_codes[] = {'A', 'n', 'd', 'r', 'e', 'w', ' ',
                         'R', 'o', 'c', 'k', 's', '!', '\n', 0};

    int i = 0;
    while (ascii_codes[i] != 0) { //once reaches the last element, leaves the loop
        putchar(ascii_codes[i]);
        i = i + 1;
    }

    return 0;
}