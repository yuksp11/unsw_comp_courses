#include "../../cs1521_stdio.h"
#include <unistd.h>

int main(void) {
    /* succeeds to open non-existent file */
    cs1521_FILE *f = cs1521_fopen("examples/data/w_mode_works.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/w_mode_works.txt\", \"w\")\n");
        return 1;
    }

    /* make sure we remove this not to break future autotests */
    int err = unlink("examples/data/w_mode_works.txt");
    if (err) {
        cs1521_printf("unlink failed\n");
        return 1;
    }

    /* cannot read from it */
    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    /* can write to it */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)=%d\n", ch);

    /* can close it */
    err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        return 1;
    }

    return 0;
}