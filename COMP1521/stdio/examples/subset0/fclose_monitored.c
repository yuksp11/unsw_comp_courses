#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("fopen(\"examples/data/mips.txt\", \"r\") failed\n");
        return 1;
    }

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("fclose failed\n");
        return 1;
    }

    return 0;
}