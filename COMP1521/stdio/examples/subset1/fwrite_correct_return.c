#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/temp.txt\", \"w\")\n");
        return 1;
    }

    char buf[4] = {'a', 'b', 'c', 'd'};
    size_t nelems = cs1521_fwrite(buf, 4, 1, f);

    cs1521_printf("fwrite(buf, 4, 1, f)=%d\n", nelems);

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}
