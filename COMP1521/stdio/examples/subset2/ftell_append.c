#include "../../cs1521_stdio.h"
#include <string.h>
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "a");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    long offset = cs1521_ftell(f);
    cs1521_printf("ftell(f)=%d\n", offset);

    int ch = cs1521_fputc('a', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc(f)\n");
        return 1;
    }

    offset = cs1521_ftell(f);
    cs1521_printf("ftell(f)=%d\n", offset);  

    int err = cs1521_fseek(f, 0, SEEK_SET);
    if (err) {
        cs1521_printf("fseek failed\n");
        return 1;
    }

    offset = cs1521_ftell(f);
    cs1521_printf("ftell(f)=%d\n", offset);  

    char buf[10000];
    memset(buf, 50, 10000);
    ssize_t nbytes = cs1521_fwrite(buf, 1, 10000, f);
    if (nbytes != 10000) {
        cs1521_printf("failed fwrite()\n");
        return 1;
    }

    ch = cs1521_fputc('a', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc(f)\n");
        return 1;
    }

    offset = cs1521_ftell(f);
    cs1521_printf("ftell(f)=%d\n", offset);  

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}