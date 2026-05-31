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

    medium[cs1521_BUFSIZ - 2] = '\n';

    /* this (just) causes two writes */
    err = cs1521_fputs(medium, cs1521_stdout);
    if (err) { 
        cs1521_printf("failed fputs()\n");
        return 1;
    }

}