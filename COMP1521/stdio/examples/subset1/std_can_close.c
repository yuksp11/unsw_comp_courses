#include "../../cs1521_stdio.h"

int main(void) {
    int err = cs1521_fclose(cs1521_stdout);
    if (err) {
        cs1521_printf("failed fclose(stdout)\n");
        return 1;
    }

    err = cs1521_fclose(cs1521_stdin);
    if (err) {
        cs1521_printf("failed fclose(stdin)\n");
        return 1;
    }

    err = cs1521_fclose(cs1521_stderr);
    if (err) {
        cs1521_printf("failed fclose(stderr)\n");
        return 1;
    }

    return 0;
}