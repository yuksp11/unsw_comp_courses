#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    int ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    ch = cs1521_fgetc(f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(f)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(f)='%c'\n", ch);
    }

    int err = cs1521_fclose(f);
    if (err != 0) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}