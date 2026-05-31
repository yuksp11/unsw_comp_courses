#include <stdio.h>

int main(void) {
    // getchar returns an int which will contain either
    // the ASCII code of the character read or EOF
    // EOF = -1

    int last_ch = 0;
    int ch = getchar(); //give me a byte
    while (ch != EOF) {

        //if character different to last character
        if (ch != EOF) {
            putchar(ch);
        }

        last_ch = ch;
        ch = getchar();
    }
    return 0;
}