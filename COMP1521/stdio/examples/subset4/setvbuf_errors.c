#include "../../cs1521_stdio.h"
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    char msg[] = "hello world!\n";
    int err = cs1521_fputs(msg, f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputs()\n");
        return 1;
    }

    /* close fd from under stream */
    int fd = cs1521_fileno(f);
    if (fd == -1) {
        cs1521_printf("failed fileno()\n");
        return 1;
    }

    err = close(fd);
    if (err) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    /* perform setvbuf which will fail to flush (or similar - but it should not crash) */
    char buf[4];
    err = cs1521_setvbuf(f, buf, cs1521__IOFBF, 4);
    if (err == -1) {
        cs1521_printf("failed setvbuf()\n");
    } else {
        cs1521_printf("successful setvbuf()\n");
    }

    return 0;
}