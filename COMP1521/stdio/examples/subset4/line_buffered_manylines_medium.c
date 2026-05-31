#include "../../cs1521_stdio.h"
#include <string.h>

int main(void) {
    char medium1[cs1521_BUFSIZ + 100] = {0};
    for (int i = 0; i < cs1521_BUFSIZ + 100 - 1; i++) {
        medium1[i] = 'a';
    }

    medium1[cs1521_BUFSIZ + 100 - 2] = '\n';

    char medium[cs1521_BUFSIZ * 3] = {0};
    strcat(medium, medium1);
    strcat(medium, medium1);

    /* two syscalls per line */
    int err = cs1521_fputs(medium, cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    return 0;
}