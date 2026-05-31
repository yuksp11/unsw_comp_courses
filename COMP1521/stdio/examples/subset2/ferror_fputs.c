#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    int error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    /* expect errno=9 (EBADF bad file descriptor) */
    int err = cs1521_fputs("hi", f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs(\"hi\", f) with errno=%d\n", errno);
    } else {
        cs1521_printf("successful fputs()\n");
    }

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}