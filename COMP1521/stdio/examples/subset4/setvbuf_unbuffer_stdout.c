#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_setvbuf(cs1521_stdout, NULL, cs1521__IONBF, 0);
    if (err) {
        cs1521_printf("setvbuf() failed\n");
        return 1;
    }

    int ch = cs1521_fputc('a', cs1521_stdout);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
    }

    ch = cs1521_fputc('b', cs1521_stdout);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
    }

    ch = cs1521_fputc('c', cs1521_stdout);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
    }

    return 0;
}