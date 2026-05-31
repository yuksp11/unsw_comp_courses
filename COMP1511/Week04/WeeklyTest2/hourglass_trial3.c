#include <stdio.h>

int main(void) {
    int num;
    printf("Please enter a size: ");
    scanf("%d", &num);
    int i = 0;
    while (i < num) {
        int j = 0;
        if (i < num/2) {
            if (i == 0) {
                while (j < num) {
                    printf("- ");
                    j ++;
                }
                printf("\n");
            }
            else {
                while (j < num) {
                    if (j < i || j >= num - i) {
                        printf("- ");
                    }
                    else {
                        printf("%d ", i);
                    }
                    j ++;
                }
                printf("\n");
            }
        }
        else {
             if (i == num - 1) {
                while (j < num) {
                    printf("- ");
                    j ++;
                }
                printf("\n");
            }
            else {
                while (j < num) {
                    if (j < num - i - 1 || j > i) {
                        printf("- ");
                    }
                    else {
                        printf("%d ", num - i - 1);
                    }
                    j ++;
                }
                printf("\n");
            }
        }
        i ++;
    }
}
