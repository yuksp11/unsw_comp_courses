#include "../../cs1521_stdio.h"

int main(void) {
    cs1521_FILE *f = cs1521_fopen("examples/data/skull.txt", "r");
    if (f == NULL) {
        cs1521_printf("failed fopen()\n");
        return 1;
    }

    cs1521_wchar_t c = cs1521_fgetwc(f);
    cs1521_printf("cs1521_fgetwc(f)=0x%x\n", c);

    return 0;
}