#include <stdio.h>
#include <string.h>

int main(void) {
    char input;
    while (scanf("%c", &input) != EOF){
        // if the characters are found, it returns a pointer to that char's postion
        // so we are checking if it is not found
        if (strchr("AEIOUaeiou", input) == NULL) {
            printf("%c", input);
        }
    }
    return 0;
}