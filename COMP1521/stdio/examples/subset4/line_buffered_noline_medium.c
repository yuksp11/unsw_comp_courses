#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("hi", cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }


    char medium[cs1521_BUFSIZ] = {0};
    for (int i = 0; i < cs1521_BUFSIZ - 1; i++) {
        medium[i] = 'a';
    }

    /* this causes one write */
    err = cs1521_fputs(medium, cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    /* and the second write */
    err = cs1521_fflush(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fflush\n");
    }
}