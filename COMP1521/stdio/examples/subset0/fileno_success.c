#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <string.h>

int main(void) {
    cs1521_FILE *f =cs1521_fopen("examples/data/mips.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/mips.txt\", \"r\")\n");
        return 1;
    }

    int fd = cs1521_fileno(f);
    if (fd == -1) {
        cs1521_printf("failed cs1521_fileno(f)\n");
        return 1;
    }

    char buf[1024] = {0};
    ssize_t err = read(fd, buf, 1024);
    if (err < 0) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    cs1521_printf("%s", buf);

    return 0;
}