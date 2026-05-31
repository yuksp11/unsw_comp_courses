#include "../../cs1521_stdio.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>

int main(void) {
    int err = mkfifo("examples/data/fifo", 0660);
    if (err) {
        cs1521_printf("failed mkfifo\n");
        return 1;
    }

    /* open nonblocking to avoid later blocking fopen */
    int read_fd = open("examples/data/fifo", O_RDONLY | O_NONBLOCK);
    if (read_fd == -1) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    cs1521_FILE *f = cs1521_fopen("examples/data/fifo", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/fifo\", \"w\")\n");
        return 1;
    }

    /* expect fail with errno=29 (ESPIPE) (fifo is not seekable) */
    int seek_err = cs1521_fseek(f, 10, SEEK_SET);
    if (seek_err == -1) {
        cs1521_printf("failed fseek(f, 10, SEEK_SET) with errno=%d\n", errno);
    } else {
        cs1521_printf("fseek(f, 10, SEEK_SET) succeeded\n");
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    f = cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/fifo\", \"r\")\n");
        return 1;
    }

    /* expect fail with errno=22 (EINVAL) (negative offset)*/
    seek_err = cs1521_fseek(f, -2, SEEK_CUR);
    if (seek_err == (off_t) -1) {
        cs1521_printf("failed fseek(f, -2, SEEK_CUR) with errno=%d\n", errno);
    } else {
        cs1521_printf("fseek(f, -2, SEEK_CUR) succeeded\n");
    }

    /* expect fail with errno=22 (EINVAL) (bad whence)*/
    seek_err = cs1521_fseek(f, 10, 1521);
    if (seek_err == (off_t) -1) {
        cs1521_printf("failed fseek(f, 10, 1521) with errno=%d\n", errno);
    } else {
        cs1521_printf("fseek(f, 10, 1521) succeeded\n");
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }
}