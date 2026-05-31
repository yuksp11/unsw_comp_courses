#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>
#include <string.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    int ch = cs1521_fputc('1', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
        return 1;
    }

    ch = cs1521_fputc('2', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
        return 1;
    }

    char buf[1];
    int err = cs1521_setvbuf(f, buf, cs1521__IOFBF, 1);
    if (err) {
        cs1521_printf("failed setvbuf()\n");
        return 1;
    }

    ch = cs1521_fputc('3', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
        return 1;
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    int fd = open("examples/data/temp.txt", O_RDONLY);
    if (fd == -1) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    char buf2[4] = {0};
    ssize_t nbytes = read(fd, buf2, 3);
    if (nbytes < 0) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    if (strcmp(buf2, "123") != 0) {
        cs1521_printf("read from file returns \"%s\" but expected \"123\"\n", buf2);
        return 1;
    }

    err = close(fd);
    if (err) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    return 0;
}