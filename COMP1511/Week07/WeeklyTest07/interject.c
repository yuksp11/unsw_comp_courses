// COMP1511 Week 7 Test: Interject
// This program was written by YUKTHA SRI PATHI (z5324137)
// on 18 July 2021
// Asked to interject one string into another. 
// This means copying one string and pasting 
// it into the middle of another.
// This program adds interjections to strings.

#include <stdio.h>
#include <string.h>

#define MAX_SIZE 1002

// Modify str so that it contains interject at the given index.

void interject(char *str, char *interject, int index) {
    int old_string[MAX_SIZE];
    // copying the original string into
    // another empty string
    // loop through each character
    int i = 0;
    while (str[i] != '\0') {
        old_string[i] = str[i];
        i++;
    }
    // OR strcpy(old_string, str);
    // adding a null terminating term at 
    // the end of the string
    // because the first while loop ends before the NULL
    old_string[i] = '\0';
    // loop through the original string
    // starting from the index position.
    // loop through the whole interject string
    // from beginning to end
    int j = 0;
    int p = index;
    while (interject[j] != '\0') {
        str[p] = interject[j];
        j++;
        p++;
    }
    // interject already has a '\0' so dont need to add
    // original string starts looping from the 
    // index position + how ever many characters
    // were interjected.
    // the old_string comes in and loops from the 
    // point it was cut off(index)
    int k = index;
    while (old_string[k] != '\0') {
        str[k + j] = old_string[k];
        k++;
    }
    // add a NULL at the end
    // because the last while loop
    // ends before the NULL
    str[k + j] = '\0';
}

// This is a simple main function that you can use to test your interject
// function.
// It will not be marked - only your interject function will be marked.
//
// Note: the autotest does not call this main function!
// It calls your interject function directly.
// Any changes that you make to this function will not affect the autotests.

int main(void) {
    char str1[MAX_SIZE] = "Comp Science";
    printf("%s -> ", str1);
    interject(str1, "uter", 4);
    printf("%s\n", str1);

    char str2[MAX_SIZE] = "Beginnings";
    printf("%s -> ", str2);
    interject(str2, "New ", 0);
    printf("%s\n", str2);

    char str3[MAX_SIZE] = "The End!";
    printf("%s -> ", str3);
    interject(str3, " Is Nigh", 7);
    printf("%s\n", str3);

    char str4[MAX_SIZE] = "UNSW Other Unis";
    printf("%s -> ", str4);
    interject(str4, "> ", 5);
    printf("%s\n", str4);

    return 0;
}