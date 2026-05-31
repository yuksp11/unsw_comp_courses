#include "../../cs1521_stdio.h"

int main(void) {
    int ch = cs1521_fputc('a', cs1521_stdout);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('a', stdout)");
        return 1;
    }

    ch = cs1521_fputc('\n', cs1521_stdout);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('\\n', stdout)");
        return 1;
    }

    return 0;
}