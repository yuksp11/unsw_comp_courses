#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("hello\ngoodbye", cs1521_stdout);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    return 0;
}