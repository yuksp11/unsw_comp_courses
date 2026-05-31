#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <assert.h>

int main(int argc, char *argv[]) {
    assert(argc == 3);
    char *value1 = getenv(argv[1]);
    char *value2 = getenv(argv[2]);
    int val1, val2;
    if (value1 != NULL) {
        val1 = atoi(value1);
    } else {
        val1 = 42;
    }
    if (value2 != NULL) {
        val2 = atoi(value2);
    } else {
        val2 = 42;
    }
    
    int diff = abs(val1 - val2);

    if (diff < 10) {
        printf("1\n");
    } else {
        printf("0\n");
    }

    return 0;
}