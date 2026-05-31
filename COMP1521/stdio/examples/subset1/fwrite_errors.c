#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    char buf[4] = {'a', 'b', 'c', 'd'};
    size_t nelems = cs1521_fwrite(buf, 1, 4, f);
    
    /* expect errno=9 (EBADF, bad file descriptor) */
    cs1521_printf("fwrite(buf, 1, 4, f)=%d\n", nelems);
    if (nelems == 0) {
        cs1521_printf("failed with errno=%d\n", errno);
    }

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}