#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_setvbuf(cs1521_stdout, NULL, cs1521__IOFBF, 0);
    if (err) {
        cs1521_printf("failed to set stdout fully buffered\n");
        return 1;
    }

    /* medium: >BUFSIZ, <BUFSIZ*2. two syscalls */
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

    char big[cs1521_BUFSIZ] = {0};
    for (int i = 0; i < cs1521_BUFSIZ - 1; i++) {
        big[i] = 'a';
    }

    /* one syscall happens now, as we have to flush*/
    err = cs1521_fputs(big, cs1521_stdout);

    /* another write syscall happens now, explicitly flushing the rest of it */
    cs1521_fflush(cs1521_stdout);
    return 0;
}