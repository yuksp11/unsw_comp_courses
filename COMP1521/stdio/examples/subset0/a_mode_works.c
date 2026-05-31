#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    /* succeeds to open non-existent file */
    cs1521_FILE *f = cs1521_fopen("examples/data/a_mode_works.txt", "a");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/a_mode_works.txt\", \"a\")\n");
        return 1;
    }



    /* cannot read from it */
    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)=%d\n", ch);

    /* can write to it */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)=%d\n", ch);

    /* can close it */
    int err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        err = unlink("examples/data/a_mode_works.txt");
        if (err) {
            cs1521_printf("failed unlink()\n");
            return 1;
        }
        return 1;
    }

    /* reopen, and we should be positioned after the first 'a' */
    f = cs1521_fopen("examples/data/a_mode_works.txt", "a");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/a_mode_works.txt\", \"a\")\n");
        err = unlink("examples/data/a_mode_works.txt");
        if (err) {
            cs1521_printf("failed unlink()\n");
            return 1;
        }
        return 1;
    }

    /* can write to it */
    ch = cs1521_fputc('b', f);
    cs1521_printf("fputc(f)=%d\n", ch);

    err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        err = unlink("examples/data/a_mode_works.txt");
        if (err) {
            cs1521_printf("failed unlink()\n");
            return 1;
        }
        return 1;
    }

    /* check it has correct contents "aa" */
    int fd = open("examples/data/a_mode_works.txt", O_RDONLY);

    err = unlink("examples/data/a_mode_works.txt");
    if (err) {
        cs1521_printf("failed unlink()\n");
        return 1;
    }

    if (fd < 0) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    char buf[3] = {0};
    read(fd, buf, 2);
    cs1521_printf("file contents=\"%s\"\n", buf);

    err = close(fd);
    if (err) {
        cs1521_printf("failed close()\n");
        return 1;
    }
    
    return 0;
}