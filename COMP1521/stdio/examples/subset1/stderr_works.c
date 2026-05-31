#include "../../cs1521_stdio.h"

int main(void) {
    int ch = cs1521_fputc('a', cs1521_stderr);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('a', stderr)");
        return 1;
    }

    int err = cs1521_fclose(cs1521_stderr);
    if (err != 0) {
        cs1521_printf("failed fclose(stderr)\n");
        return 1;
    }

    return 0;
}