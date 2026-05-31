#include <stdio.h>

int main(void) {
    int ascii = 33;
    while (ascii < 127) {
        printf("In ASCII %d prints as %c\n", ascii, ascii);
        ascii = ascii + 1;
    }
    return 0;
}