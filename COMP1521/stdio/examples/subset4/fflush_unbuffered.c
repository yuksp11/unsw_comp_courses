#include "../../cs1521_stdio.h"
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");

    int err = cs1521_setvbuf(f, NULL, cs1521__IONBF, 0);
    if (err) {
        cs1521_printf("failed setvbuf()\n");
    }

    err = cs1521_fputc('a', f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    err = cs1521_fflush(f);
    if (err) {
        cs1521_printf("failed fflush()\n");
        return 1;
    }
    
    err = cs1521_fputc('b', f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    err = cs1521_fputc('c', f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    err = cs1521_fflush(f);
    if (err) {
        cs1521_printf("failed fflush()\n");
        return 1;
    }

    err = cs1521_fputc('d', f);
    if (err == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }

    err = cs1521_fclose(f);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    int fd = open("examples/data/temp.txt", O_RDONLY);
    if (fd == -1) {
        cs1521_printf("failed open()\n");
    }

    char buf[5] = {0};
    ssize_t nbytes = read(fd, buf, 4);
    if (nbytes < 0) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    if (strcmp(buf, "abcd") != 0) {
        cs1521_printf("expected \"abcd\", but file contains \"%s\"\n", buf);
        return 1;
    }

    err = close(fd);
    if (err) {
        cs1521_printf("failed close()\n");
        return 1;
    }

    return 0;
}