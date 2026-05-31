#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fputs("i love mips\n", cs1521_stderr);

    if (err) {
        cs1521_printf("failed fputs(\"i love mips\\n\", stderr)\n");
        return 1;
    }

    return 0;
}