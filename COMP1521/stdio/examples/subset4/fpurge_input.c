#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");

    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    int err = cs1521_fpurge(f);
    cs1521_printf("fpurge(f)=%d\n", err);

    ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}