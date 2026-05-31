#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    /* succeeds to open existing file */
    cs1521_FILE *f = cs1521_fopen("examples/data/mips.txt", "r+");
    if (f == NULL) {
        cs1521_printf("failed to fopen(\"examples/data/mips.txt\", \"r+\")\n");
        return 1;
    }

    /* can read from it, and does not truncate existing data */
    int ch = cs1521_fgetc(f);
    cs1521_printf("fgetc(f)='%c'\n", ch);

    int err = cs1521_fseek(f, 0, SEEK_SET);

    if (err) {
        cs1521_printf("failed to fseek()\n");
        return 1;
    }

    /* can write to it */
    ch = cs1521_fputc('a', f);
    cs1521_printf("fputc(f)='%c'\n", ch);

    /* can close it */
    err = cs1521_fclose(f);
    if (err){ 
        cs1521_printf("failed to fclose(f)\n");
        return 1;
    }

    /* file should contain the correct data */
    int fd = open("examples/data/mips.txt", O_RDONLY);
    if (fd == -1) {
        cs1521_printf("failed open()\n");
        return 1;
    }

    int buf[13] = {0};

    ssize_t nbytes = read(fd, buf, 12);
    if (nbytes < 0) {
        cs1521_printf("failed read()\n");
        return 1;
    }

    cs1521_printf("buf=\"%s\"\n", buf);

    /* should fail to open non-existent file */
    f = cs1521_fopen("examples/data/nonexistent_file", "r+");
    if (f != NULL) {
        cs1521_printf("expected to fail fopen(\"examples/data/nonexistent_file\", \"r+\") but succeeded\n");
        return 1;
    }

    return 0;
}