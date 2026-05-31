#include <stdio.h>

#define SIZE 2048

// take in a string, and print it out without the last word.
// "hello world" -> "hello"
int main(void) {

    char str[SIZE];
    // fgets returns NULL when no input
    while (fgets(str, SIZE, stdin) != NULL) {
    
        // hello world\n\0
        //      ^ end here (the last place where we found a space)

        int last_space = 0;
        int i = 0;
        while (str[i] != '\0') {

            if (str[i] == ' ') {
                // updating the index of the last space in the string
                last_space = i;
            }

            i++;
        }
        // add a '\0' at the last space to indicate where we want to cut off
        str[last_space] = '\0';

        printf("I didn't get all of that, I heard: %s\n", str);
    }



}