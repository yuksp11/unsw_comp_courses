#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/uber.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/uber.txt\", \"r\")\n");
        return 1;
    }

    char buf[17] = {0};
    size_t nelems = cs1521_fread(buf, 1, 16, f);


    cs1521_printf("fread(buf, 1, 16, f)=%d\n", nelems);
    cs1521_printf("buf=\"%s\"\n", buf);

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("fclose(f) failed\n");
        return 1;
    }

    return 0;
}