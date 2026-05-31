#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("hi", cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }


    char large[cs1521_BUFSIZ * 10] = {0};
    for (int i = 0; i < cs1521_BUFSIZ * 10 - 1; i++) {
        large[i] = 'a';
    }

    /* this causes 10xwrite */
    err = cs1521_fputs(large, cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    /* and the 11th write */
    err = cs1521_fflush(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fflush\n");
    }
}