#include "../../cs1521_stdio.h"
#include <errno.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/temp.txt\", \"w\")\n");
        return 1;
    }

    int error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    /* expect fail with errno=9 (EBADF bad file descriptor) */
    char buf[64];
    char *err = cs1521_fgets(buf, 64, f);
    if (err == NULL) {
        cs1521_printf("failed fgets(buf, 64, f)\n");
        cs1521_printf("failed with errno=%d\n", errno);
    } else {
        cs1521_printf("fgets(buf, 64, f) != NULL\n");
    }

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    int fclose_err = cs1521_fclose(f);
    if (fclose_err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    f = cs1521_fopen("examples/data/grail.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/grail.txt\", \"r\")\n");
        return 1;
    }

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    /* expect fail with errno=22 (EINVAL as per spec) */
    err = cs1521_fgets(buf, 0, f);
    if (err == NULL) {
        cs1521_printf("failed fgets(buf, 0, f)\n");
        cs1521_printf("failed with errno=%d\n", errno);
    } else {
        cs1521_printf("fgets(buf, 0, f) != NULL\n");
    }

    error = cs1521_ferror(f);
    cs1521_printf("ferror(f)=%d\n", error);

    fclose_err = cs1521_fclose(f);
    if (fclose_err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }
    
    return 0;
}