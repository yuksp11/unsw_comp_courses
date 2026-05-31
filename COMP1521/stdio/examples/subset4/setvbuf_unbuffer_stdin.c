#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_setvbuf(cs1521_stdin, NULL, cs1521__IONBF, 0);
    if (err) {
        cs1521_printf("setvbuf() failed\n");
        return 1;
    }

    int ch = cs1521_fgetc(cs1521_stdin);
    if (ch != 'a') {
        cs1521_printf("fgetc(stdin)=%d but expected 'a'\n");
        return 0;
    }

    ch = cs1521_fgetc(cs1521_stdin);
    if (ch != 'b') {
        cs1521_printf("fgetc(stdin)=%d but expected 'a'\n");
        return 0;
    }

    ch = cs1521_fgetc(cs1521_stdin);
    if (ch != 'c') {
        cs1521_printf("fgetc(stdin)=%d but expected 'a'\n");
        return 0;
    }

    return 0;
}