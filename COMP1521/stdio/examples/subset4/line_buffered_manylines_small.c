#include "../../cs1521_stdio.h"

int main(void) {
    char *manysmall = "a\nb\nc\nd\n";

    /* one syscall for each line  (4) */
    int err = cs1521_fputs(manysmall, cs1521_stdout);

    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    return 0;
}