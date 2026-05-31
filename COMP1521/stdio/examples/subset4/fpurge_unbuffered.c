#include "../../cs1521_stdio.h"

int main(void) {
    int ch = cs1521_fputc('a', cs1521_stderr);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    int err = cs1521_fpurge(cs1521_stderr);
    if (err) {
        cs1521_printf("failed fpurge\n");
        return 1;
    }

    return 0;
}