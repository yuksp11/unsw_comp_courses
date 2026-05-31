#include "../../cs1521_stdio.h"

int main(void) {
    for (int i = 0; i < cs1521_BUFSIZ; i++) {
        int ch = cs1521_fgetc(cs1521_stdin);
        if (ch != (i % 10) + '0') {
            cs1521_printf("fgetc(stdin)='%c' but expected '%c'\n",
                          ch, (i % 10) + '0');
            return 1;
        }
    }

    return 0;
}