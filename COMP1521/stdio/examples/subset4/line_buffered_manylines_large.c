#include "../../cs1521_stdio.h"
#include <string.h>

int main(void) {
    char large1[cs1521_BUFSIZ * 10 + 100] = {0};
    for (int i = 0; i < cs1521_BUFSIZ * 10 + 100 - 1; i++) {
        large1[i] = 'a';
    }

    large1[cs1521_BUFSIZ * 10 + 100 - 2] = '\n';

    char large[cs1521_BUFSIZ * 10 * 4] = {0};
    strcat(large, large1);
    strcat(large, large1);
    strcat(large, large1);

    /* eleven syscalls per line */
    int err = cs1521_fputs(large, cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    return 0;
}