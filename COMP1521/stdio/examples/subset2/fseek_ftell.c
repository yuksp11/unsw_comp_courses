#include "../../cs1521_stdio.h"
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    long offset = cs1521_ftell(f);
    cs1521_printf("ftell(f)=%d\n", offset);

    int seek_err = cs1521_fseek(f, 10, SEEK_SET);
    if (seek_err == -1) {
        cs1521_printf("failed fseek(f, 10, SEEK_SET)\n");
        return 1;
    } else {
        cs1521_printf("fseek(f, 10, SEEK_SET)=%d\n", seek_err);
    }

    offset = cs1521_ftell(f);
    cs1521_printf("ftell(f)=%d\n", offset);  

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}