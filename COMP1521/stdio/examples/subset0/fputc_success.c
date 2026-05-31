#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");

    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/temp.txt\", \"w\")\n");
        return 1;
    }

    int ch = cs1521_fputc('a', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('a', f)\n");
        return 1;
    } else {
        cs1521_printf("fputc('a', f) returned '%c'\n", ch);
    }

    ch = cs1521_fputc(0xFF000000 | ((unsigned char) 'b'), f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('a', f)\n");
        return 1;
    } else {
        cs1521_printf("fputc(0xFF000000 | ((unsigned char) 'b'), f) returned '%c'\n", ch);
    }

    ch = cs1521_fputc('c', f);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc('a', f)\n");
        return 1;
    } else {
        cs1521_printf("fputc('c', f) returned '%c'\n", ch);
    }

    int err = cs1521_fclose(f);
    if (err != 0) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    int fd = open("examples/data/temp.txt", O_RDONLY, 0644);
    if (fd < 0) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    char buf[1024] = {0};
    ssize_t nbytes = read(fd, buf, 1024);
    if (nbytes < 0) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    cs1521_printf("temp.txt now contains \"%s\"\n", buf);

    err = close(fd);
    if (err < 0) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    return 0;
}