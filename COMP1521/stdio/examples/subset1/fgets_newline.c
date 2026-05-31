#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/random.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/random.txt\", \"r\")\n");
        return 1;
    }

    char buf[32] = {0};
    char *err = cs1521_fgets(buf, 32, f);

    if (err == NULL) {
        cs1521_printf("failed or eof fgets(buf, 32, f)\n");
        return 1;
    }

    if (err != buf) {
        cs1521_printf("fgets(buf, 32, f) != buf\n");
    } else {
        cs1521_printf("fgets(buf, 32, f) == buf\n");
    }

    cs1521_printf("buf=\"%s\"\n", buf);

    int fclose_err = cs1521_fclose(f);
    if (fclose_err) {
        cs1521_printf("fclose(f) failed\n");
        return 1;
    }

    return 0;
}