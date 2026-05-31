#include <stdio.h>
#include <string.h>

int main(void) {

    #define STRING_MAX 256

    char filename[STRING_MAX];
    while (scanf("%s", filename) != EOF) {
        
        for (int i = 0; i < strlen(filename); i++) {
            if (filename[i] == '.') {
                filename[i] = '\0';
                printf("%s\n", filename);
                break;
            }
        }

    }


}
