#include "../../cs1521_stdio.h"
#include <string.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
    }

    /* one read() - right here */
    char buf[5] = {0};
    char *err = cs1521_fgets(buf, 5, f);
    if (err == NULL) {
        cs1521_printf("failed fgets()\n");
        return 1;
    }

    if (strcmp(buf, "i lo") != 0) {
        cs1521_printf("expected buf=\"i lo\" but buf=\"%s\"\n");
        return 1;
    }

    int close_err = cs1521_fclose(f);
    if (close_err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}