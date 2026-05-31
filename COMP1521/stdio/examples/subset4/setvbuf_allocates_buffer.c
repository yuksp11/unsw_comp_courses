#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    int err = cs1521_setvbuf(f, NULL, cs1521__IOFBF, 0);
    if (err == -1) {
        cs1521_printf("failed setvbuf()\n");
        return 1;
    }

    /* should be of cs1521_BUFSIZ */
    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        cs1521_fputc('a', f);
    }

    /* only one write should occur, right now */
    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    /* expect all a */
    int fd = open("examples/data/temp.txt", O_RDONLY);
    if (fd == -1) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    char buf[cs1521_BUFSIZ];
    ssize_t nbytes = read(fd, buf, cs1521_BUFSIZ);
    if (nbytes != cs1521_BUFSIZ) {
        cs1521_printf("read() failed\n");
        return 1;
    }

    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        if (buf[i] != 'a') {
            cs1521_printf("expected 'a' but output file contained '%c'\n", buf[i]);
            return 1;
        }
    }

    err = close(fd);
    if (err) {
        cs1521_printf("close() failed\n");
        return 1;
    }

    return 0;
}