#include "../../cs1521_stdio.h"
#include <stdint.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/32bit.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/32bit.txt\", \"r\")\n");
        return 1;
    }

    char buf[5] = {0};
    size_t nelems = cs1521_fread(buf, 4, 1, f);
    cs1521_printf("fread(buf, 4, 1, f)=%d\n", nelems);
    uint32_t num = 0;

    for (int i = 0; i < 4; i++) {
        num <<= 8;
        num |= buf[i];
    }

    cs1521_printf("num=%d\n", num);

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}