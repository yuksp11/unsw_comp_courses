#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_printf("calling fputs()\n");

    int err = cs1521_fputs("hello world!", cs1521_stdout);
    if (err) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    cs1521_printf("calling fflush()\n");

    err = cs1521_fflush(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fflush()\n");
        return 1;
    }

    cs1521_printf("calling fputc()\n");

    err = cs1521_fputc('\n', cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    cs1521_printf("calling fflush()\n");

    err = cs1521_fflush(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fflush()\n");
        return 1;
    }

    return 0;
}