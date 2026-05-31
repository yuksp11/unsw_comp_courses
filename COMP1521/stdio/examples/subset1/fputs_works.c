#include "../../cs1521_stdio.h"
#include <fcntl.h>
#include <unistd.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/test.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/test.txt\", \"r\")\n");
        return 1;
    }

    int err = cs1521_fputs("hello world!", f);

    if (err) {
        cs1521_printf("failed fputs(\"hello world!\", f)\n");
        return 1;
    }

    err = cs1521_fclose(f);

    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    char buf[64] = {0};
    int fd = open("examples/data/test.txt", O_RDONLY);

    if (fd == -1) {
        cs1521_printf("open() failed\n");
        return 1;
    }

    ssize_t read_err = read(fd, buf, 64);
    if (read_err < 0) {
        cs1521_printf("read() failed\n");
        return 1;
    }

    cs1521_printf("buf=\"%s\"\n", buf);
    err = close(fd);

    if (err) {
        cs1521_printf("close() failed\n");
        return 1;
    }

    return 0;
}
