#include "../../cs1521_stdio.h"
#include <errno.h>
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }
    
    int fd = cs1521_fileno(f);
    if (fd == -1) {
        cs1521_printf("failed fileno(f)\n");
        return 1;
    } 

    int err = close(fd);
    if (err != 0) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    /* expect failure with errno=9 (EBADF as fd is already closed)*/
    err = cs1521_fclose(f);
    if (err == 0) {
        cs1521_printf("fclose succeeded\n");
    } else {
        cs1521_printf("fclose failed with errno=%d\n", errno);
    }
}