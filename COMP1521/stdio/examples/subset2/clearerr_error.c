#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/temp.txt\", \"w\")\n");
        return 1;
    }

    int error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    /* opened for writing - expect failure with errno=9 (EBADF bad file descriptor)*/
    int ch = cs1521_fgetc(f);
    if (ch != cs1521_EOF) {
        cs1521_printf("fgetc succeeded\n");
    } else {
        cs1521_printf("fgetc failed with errno=%d\n", errno);
    }

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    cs1521_clearerr(f);

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    int err = cs1521_fclose(f);
    if (err != 0) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}


