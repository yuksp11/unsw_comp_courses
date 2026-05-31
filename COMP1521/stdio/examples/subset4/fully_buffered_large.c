#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_setvbuf(cs1521_stdout, NULL, cs1521__IOFBF, 0);
    if (err) {
        cs1521_printf("failed to set stdout fully buffered\n");
        return 1;
    }

    /* large: BUFSIZ*10 - 1*/
    char large[cs1521_BUFSIZ * 10] = {0};
    for (int i = 0; i < cs1521_BUFSIZ * 10 - 1; i++) {
        large[i] = 'a';
    }

    /* this causes 9 syscalls, with a leftover BUFSIZ -1 bytes of data in the internal buffer */
    err = cs1521_fputs(large, cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs\n");
        return 1;
    }

    err = cs1521_fflush(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fflush\n");
        return 1;
    }

    return 0;
}