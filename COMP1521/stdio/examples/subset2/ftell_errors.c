#include "../../cs1521_stdio.h"
#include <sys/types.h>
#include <sys/stat.h>
#include <unistd.h>
#include <errno.h>
#include <fcntl.h>
#include <string.h>

int main(void) {
    int err = mkfifo("examples/data/fifo", 0660);
    if (err && errno != EEXIST) {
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

    /* expect fail with errno=29 (ESPIPE) (fifo is not seekable, so lseek will fail and so should ftell) */
    long offset = cs1521_ftell(f);
    if (offset == (off_t) -1) {
        cs1521_printf("failed ftell(f) with errno=%d\n", errno);
    } else {
        cs1521_printf("fseek(f)=%d\n", offset);
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    return 0;
}