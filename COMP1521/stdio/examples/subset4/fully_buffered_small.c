#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_setvbuf(cs1521_stdout, NULL, cs1521__IOFBF, 0);
    if (err) {
        cs1521_printf("failed to set stdout fully buffered\n");
        return 1;
    }

    /* small: <BUFSIZ. one syscall */
    err = cs1521_fputs("hello\n", cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs\n");
        return 1;
    }
    
    err = cs1521_fputs("hello\n", cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs\n");
        return 1;
    }   

    /* one write syscall happens now */
    cs1521_fflush(cs1521_stdout);
    return 0;
}