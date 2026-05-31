#include "../../cs1521_stdio.h"
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    char buf[1024];
    char *fgets_err = cs1521_fgets(buf, 1024, f);
    if (fgets_err == NULL) {
        cs1521_printf("failed fgets\n");
        return 1;
    }

    cs1521_printf("feof(f)=%d\n", cs1521_feof(f));

    fgets_err = cs1521_fgets(buf, 1024, f);
    if (fgets_err != NULL) {
        cs1521_printf("expected EOF but fgets succeeded\n");
        return 1;
    }

    cs1521_printf("feof(f)=%d\n", cs1521_feof(f));

    int err = cs1521_fseek(f, -100, SEEK_SET);
    if (err == 0) {
        cs1521_printf("expected fseek to fail but it succeeded\n");
        return 1;
    }

    cs1521_printf("feof(f)=%d\n", cs1521_feof(f));

    err = cs1521_fseek(f, 100, SEEK_SET);
    if (err) {
        cs1521_printf("fseek() failed\n");
        return 0;
    }

    cs1521_printf("feof(f)=%d\n", cs1521_feof(f));

    fgets_err = cs1521_fgets(buf, 1024, f);
    if (fgets_err != NULL) {
        cs1521_printf("expected EOF but fgets succeeded\n");
        return 1;
    }

    cs1521_printf("feof(f)=%d\n", cs1521_feof(f));

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}