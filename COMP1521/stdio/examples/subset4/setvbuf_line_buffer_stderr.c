#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <string.h>

#define STDERR 2

int main(void) {
    char buffer[4096];
    int err = cs1521_setvbuf(cs1521_stderr, buffer, cs1521__IOLBF, 4096);
    if (err) {
        cs1521_printf("setvbuf() failed\n");
        return 1;
    }

    /* expect this to be buffered now */
    char msg[] = "hello world!\ngoodbye world!";

    char *calling_fputc = "calling fputc()\n";
    ssize_t nbytes = write(STDERR, calling_fputc, strlen(calling_fputc));
    if (nbytes != strlen(calling_fputc)) {
        cs1521_printf("failed write()");
        return 1;
    }

    for (char *s = msg; *s; s++) {
        int ch = cs1521_fputc(*s, cs1521_stderr);
        if (ch == cs1521_EOF) {
            cs1521_printf("failed fputc()\n");
            return 1;
        }
    }

    nbytes = write(STDERR, calling_fputc, strlen(calling_fputc));
    if (nbytes != strlen(calling_fputc)) {
        cs1521_printf("failed write()");
        return 1;
    }

    int ch = cs1521_fputc('\n', cs1521_stderr);
    if (ch == cs1521_EOF) {
        cs1521_printf("failed fputc()\n");
        return 1;
    }


    char *calling_fclose = "calling fclose()\n";
     nbytes = write(STDERR, calling_fclose, strlen(calling_fclose));
    if (nbytes != strlen(calling_fclose)) {
        cs1521_printf("failed write()");
        return 1;
    }
    
    err = cs1521_fclose(cs1521_stderr);
    if (err) {
        cs1521_printf("failed fclose()\n");
        return 1;
    }

    return 0;
}

