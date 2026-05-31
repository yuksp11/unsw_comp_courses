#include <stdio.h>

int main(void) {
    // getchar returns an int which will contain either
    // the ASCII code of the character read or EOF
    // EOF = -1

    int ch = getchar(); //give me a byte
    while (ch != EOF) {
        printf("'%c' read, ASCII code is %d\n", ch, ch);
        ch = getchar();
    }
    return 0;
}