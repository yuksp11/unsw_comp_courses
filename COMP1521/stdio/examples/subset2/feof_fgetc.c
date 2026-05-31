#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    int err = truncate("examples/data/empty.txt", 0);
    if (err) {
        cs1521_printf("failed truncate()\n");
        return 1;
    }

    cs1521_FILE *f = cs1521_fopen("examples/data/empty.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen\"examples/data/empty.txt\", \"r\"");
        return 1;
    }

    int eof = cs1521_feof(f);
    cs1521_printf("feof(f)=%d\n", eof);

    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    eof = cs1521_feof(f);
    cs1521_printf("feof(f)=%d\n", eof);

    int fd = open("examples/data/empty.txt", O_WRONLY);
    if (fd == -1) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    ssize_t nbyte = write(fd, "abcd", 4);
    if (nbyte != 4) {
        cs1521_printf("failed write()\n");
        return 1;
    }

    err = close(fd);
    if (err) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }
    
    return 0;
}