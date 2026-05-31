#include "../../cs1521_stdio.h"
#include <unistd.h>
#include <fcntl.h>

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/temp.txt", "w");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    int err = cs1521_setvbuf(f, NULL, cs1521__IOFBF, (size_t) -1);
    if (err == -1) {
        cs1521_printf("failed setvbuf()\n");
    } else {
        cs1521_printf("successful setvbuf()\n");
    }

    return 0;
}