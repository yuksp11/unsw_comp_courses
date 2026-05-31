#include <stdio.h>

int main(void) {
    int num;
    int array[36] = {};
    int return_value = scanf("%d", &num);

    while (return_value == 1) {
        array[num] = 1;
        return_value = scanf("%d", &num);
    }
    int i = 0;
    while (i < 36) {
        printf("%d ", array[i]);
        i++;
    }
    printf("\n");
    return 0;
}