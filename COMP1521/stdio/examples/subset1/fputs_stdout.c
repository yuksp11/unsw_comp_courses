#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("hello world!\n", cs1521_stdout);

    if (err) {
        cs1521_printf("failed fputs(\"hello world!\\n\", stdout)\n");
        return 1;
    }

    return 0;
}