// String Equality
// Created by
// Yuktha Sri Pathi (z5324137)
// Created on 25 July 2021

#include <stdio.h>
#include <assert.h>
// You cannot include string.h in this file.


int strings_equal(char *string1, char *string2);

int main(int argc, char *argv[]) {

    // Some simple assert-based tests.
    // You probably want to write some more.
    assert(strings_equal("", "") == 1);
    assert(strings_equal(" ", "") == 0);
    assert(strings_equal("", " ") == 0);
    assert(strings_equal(" ", " ") == 1);
    assert(strings_equal("\n", "\n") == 1);
    assert(strings_equal("This is 17 bytes.", "") == 0);
    assert(strings_equal("", "This is 17 bytes.") == 0);
    assert(strings_equal("This is 17 bytes.", "This is 17 bytes.") == 1);
    assert(strings_equal("Here are 18 bytes!", "This is 17 bytes.") == 0);

    printf("All tests passed.  You are awesome!\n");

    return 0;
}


// Takes two strings, and if they are the same,
// returns 1, or 0 otherwise.

/*
int strings_equal(char *string1, char *string2) {
    while (*string1 == *string2) {
        if (*string1 == '\0' || *string2 == '\0') 
            break;

        string1++;
        string2++;    
    }
    if (*string1 == '\0' && *string2 == '\0') {
        return 1;
    } else {
        return 0;
    } 
}


int strings_equal(char *string1, char *string2) {
    int i = 0;
    int j = 0;
    int first_bigger = 0;
    int first_smaller = 0;
    //int equal = 0;

    while (string1[i] != '\0') {
        first_bigger = 0;
        first_smaller = 1;
        while (string2[j] != '\0') {
            first_bigger = 1;
            first_smaller = 0;
            //equal = 0;
            if (string1[i] == string2[j]) {
                //equal++;
                j++;
                break;
            } else {
                return 0;
            }      
        }
        i++;   
    } 
    
    if (first_bigger == 0 || first_smaller == 0) {
        return 0;
    } else {
        return 1;
    }    
}

// string1[i] == string2[j]
*/

int strings_equal(char *string1, char *string2) {
    int i = 0;
    while (string1[i] == string2[i]) {
        // reach the end of either string
        // length
        if (string1[i] == '\0' || string2[i] == '\0') 
            break;
        i++;
    }
    // if both are null
    // reached the end of both strings
    // indicating that they are both of the same length
    if (string1[i] == '\0' && string2[i] == '\0') {
        return 1;
    } else {
        // for first bigger/smaller first
        return 0;
    } 
}
