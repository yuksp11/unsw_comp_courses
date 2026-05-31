#include "../../cs1521_stdio.h"
#include <string.h>
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    int err = cs1521_setvbuf(f, NULL, cs1521__IONBF, 0);
    if (err) {
        cs1521_printf("setvbuf() failed\n");
        return 1;
    }

    int ch = cs1521_fputc('a', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
        return 1;
    }

    ch = cs1521_fputc('b', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
        return 1;
    }

    ch = cs1521_fputc('c', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("fputc() failed\n");
        return 1;
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("fclose() failed\n");
        return 1;
    }

    int fd = open("examples/data/temp.txt", O_RDONLY);
    if (fd == -1) {
        cs1521_printf("open() failed\n");
        return 1;
    }

    char buf[4] = {0};
    ssize_t nbytes = read(fd, buf, 3);
    if (nbytes != 3) {
        cs1521_printf("read() failed\n");
        return 1;
    }

    char goodbuf[] = "abc";
    if (strcmp(buf, goodbuf) != 0) {
        cs1521_printf("expected \"abc\" but file had \"%s\", buf\n");
        return 1;
    }

    err = close(fd);
    if (err) {
        cs1521_printf("close() failed\n");
        return 1;
    }

    return 0;
}