#include "../../cs1521_stdio.h"

int main(void) {
    /* succeeds to open existing file */
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    /* can read from it, and does not truncate existing data */
    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)='%c'\n", ch);

    /* cannot write to it */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)=%d\n", ch);

    /* can close it */
    int err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        return 1;
    }

    /* should fail to open non-existent file */
    f = cs1521_fopen("examples/data/nonexistent_file", "r");
    if (f != NULL) {
        cs1521_printf("expected to fail fopen(\"examples/data/nonexistent_file\", \"r\") but succeeded\n");
        return 1;
    }

    return 0;
}