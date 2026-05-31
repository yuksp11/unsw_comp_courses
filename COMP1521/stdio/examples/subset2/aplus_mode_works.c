#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    /* succeeds to open non-existent file */
    cs1521_FILE *f = cs1521_fopen("examples/data/aplus_mode_works.txt", "a+");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/aplus_mode_works.txt\", \"a+\")\n");
        return 1;
    }

    /* can read from it */
    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    int err = cs1521_fseek(f, 0, SEEK_SET);

    if (err) {
        cs1521_printf("failed to fseek()\n");
        return 1;
    }

    /* can write to it */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)='%c'\n", ch);

    /* can read what I wrote */

    err = cs1521_fseek(f, 0, SEEK_SET);

    if (err) {
        cs1521_printf("failed to fseek()\n");
        return 1;
    }

    ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    /* no matter how you try, all writes go to the end of the file */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)=%d\n", ch);


    err = cs1521_fseek(f, 0, SEEK_SET);
    if (err) {
        cs1521_printf("failed to fseek()\n");
        return 1;
    }

    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)=%d\n", ch);

    /* can close it */
    err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        return 1;
    }

    /* file should contain the correct data */
    int fd = open("examples/data/aplus_mode_works.txt", O_RDONLY);
    if (fd == -1) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    int buf[4] = {0};

    ssize_t nbytes = read(fd, buf, 3);
    if (nbytes < 0) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    cs1521_printf("buf=\"%s\"\n", buf);

    return 0;
}