#include "../../cs1521_stdio.h"

int main(void) {
    char buf[16] = {0};
    char *err = cs1521_fgets(buf, 16, cs1521_stdin);

    if (err == NULL) {
        cs1521_printf("failed fgets(buf, 16, stdin)\n");
        return 1;
    }

    if (err != buf) {
        cs1521_printf("fgets(buf, 16, stdin) != buf\n");
    } else {
        cs1521_printf("fgets(buf, 16, stdin) == buf\n");
    }

    cs1521_printf("buf=\"%s\"\n", buf);

    return 0;
}