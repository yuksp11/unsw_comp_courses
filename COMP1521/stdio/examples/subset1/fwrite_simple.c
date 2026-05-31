#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen(\"examples/data/temp.txt\", \"w\")\n");
        return 1;
    }

    char buf[8] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h'};
    size_t nelems = cs1521_fwrite(buf, 1, 8, f);
    
    cs1521_printf("fwrite(buf, 1, 8, f)=%d\n", nelems);

    int err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose(f)\n");
        return 1;
    }

    int fd = open("examples/data/temp.txt", O_RDONLY);
    if (fd < 0) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    char buf2[9] = {0};
    ssize_t nbytes = read(fd, buf2, 8);
    
    if (nbytes < 0) {
        cs1521_printf("read() failed\n");
        return 1;
    }

    cs1521_printf("examples/data/temp.txt contents=\"%s\"\n", buf2);

    err = close(fd);
    if (err) {
        cs1521_printf("close() failed\n");
        return 1;
    }

    return 0;
}