#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/numbers.txt", "r");
    char buf1[cs1521_BUFSIZ / 2 + 1];
    char buf2[cs1521_BUFSIZ / 2 + 1];

    char *err = cs1521_fgets(buf1, cs1521_BUFSIZ / 2 + 1, f);
    if (err == NULL) {
        cs1521_printf("failed fgets()\n");
        return 1;
    }

    err = cs1521_fgets(buf2, cs1521_BUFSIZ / 2 + 1, f);
    if (err == NULL) {
        cs1521_printf("failed fgets()\n");
        return 1;
    }

    int fclose_err = cs1521_fclose(f);
    if (fclose_err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}

