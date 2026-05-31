#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/temp.txt\", \"w\")\n");
        return 1;
    }

    int error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    char buf[1024] = {0};
    size_t nelems = cs1521_fread(buf, 1, 1024, f);

    cs1521_printf("fread(buf, 1, 1024, f)=%d\n", nelems);
    cs1521_printf("buf=\"%s\"\n", buf);

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);
    cs1521_printf("errno=%d\n", errno);

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}