#include "../../cs1521_stdio.h"

int main(void) {
    int ch = cs1521_fgetc(cs1521_stdin);

    if (ch == cs1521_EOF) {
        cs1521_printf("failed fgetc(stdin)\n");
        return 1;
    } else {
        cs1521_printf("fgetc(stdin)='%c'\n", ch);
    }

    int err = cs1521_fclose(cs1521_stdin);
    if (err != 0) {
        cs1521_printf("failed fclose(stdin)\n");
        return 1;
    }

    return 0;
}