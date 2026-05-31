#include <stdio.h>
#include <string.h>

#define SIZE 100

// ./strings_revision hello
// argv[0]            argv[1]  


int strings_equal(char *str1, char *str2) {

    int i = 0;
    // assume that the 2 strings are equal
    while (str1[i] != '\0' && str2[i] != '\0') {

        // when i find a counter example
        if (str1[i] != str2[i]) {

           return 0; 
        }
        i++;   
    }
    // for the case when
    // abc'\0' -> leaves the while loop when '\0' reached
    // abcd'\0'
    if (str1[i] != str2[i]) {
        return 0;
    }

    return 1;
}

int main(int argc, char *argv[]) {

    if (argc < 2) {
        printf("Usage: %s argv|getchar|fgets ...\n", argv[0]);
        return 1;
    }


    // read the first argv, and ..


    // if it says argv, print out every argument
    if (strings_equal(argv[1], "argv") == 1) {
        int i = 0;
        // argc: number of arguments provided to our program
        while (i < argc) {
            printf("%d: %s\n", i, argv[i]);
            i++;
        }

    }

    // if it says getchar, scan in and print out each
    // letter we type.
    // getchar only gets one character at a time
    // getchar waits until u press enter to send all ur input to the program
    if (strings_equal(argv[1], "getchar") == 1) {
        // int c = getchar();
        // the %d will be the ascii code
        int c;
        c = getchar();
        // so we dont count the new line
        // or:
        // while ((c = getchar()) != EOF)
        // removing the bottom and the above getchar line too
        while (c != EOF && c != '\n') {
            printf("%c has code %d\n", c, c);
            c = getchar();
        }

    }

    // if it says fgets, scan in a line, and print out it's length.
    // fegts: reads the whole line, up to and including the '\0'
    if (strings_equal(argv[1], "fgets") == 1) {

        char str[SIZE];
        // fgets 3 arguments:
        // (string that we are scanning into, max size of the string, always scanning from stdin)
        // fgets writes the input into the str variable
        fgets(str, SIZE, stdin);
        printf("Scanned in: %s", str);

        // same as strlen(str) bur strlen() counts the '\0'
        int len = 0;
        // len = strlen(str);
        // leaves the while loop when '\0' reached
        // len will only count everything but the '\0'
        while (str[len] != '\0' && str[len] != '\n') {
           len++; 
        }

        printf("Which is %d long.\n", len);


    }

}