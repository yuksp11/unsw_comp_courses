#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    /* succeeds to open non-existent file */
    cs1521_FILE *f = cs1521_fopen("examples/data/wplus_mode_works.txt", "w+");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/wplus_mode_works.txt\", \"w+\")\n");
        return 1;
    }

    /* can read from it */
    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    int err = cs1521_fseek(f, 0, SEEK_SET);

    if (err) {
        cs1521_printf("failed to fseek()\n");
        return 1;
    }

    /* can write to it */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)='%c'\n", ch);

    /* can read what I wrote */

    err = cs1521_fseek(f, 0, SEEK_SET);

    if (err) {
        cs1521_printf("failed to fseek()\n");
        return 1;
    }

    ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    /* can close it */
    err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        return 1;
    }

    return 0;
}