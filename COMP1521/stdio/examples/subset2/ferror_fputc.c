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

    /* expect fail with errno=9 (EBADF, as fd is readonly)*/
    int ch = cs1521_fputc('a', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('a', f) with errno=%d\n", errno);
    } else {
        cs1521_printf("fputc('a', f) returned '%c'\n", ch);
    }

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    int err = cs1521_fclose(f);
    if (err != 0) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}