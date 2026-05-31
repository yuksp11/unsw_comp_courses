#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100


// structs are like creating our own variable type
// we need to declare this type before any of the functions that use it
// we declare what a struct is called and what the fields (variables) are
struct bender {
    char name[MAX_LENGTH];
    char element[MAX_LENGTH];
    int power;
};

int main(void) {
    // create a struct variable
    struct bender avatar;
    // use . to access the field of a struct
    // what's on the LHS must be struct
    // RHS is the name
    avatar.power = 10;
    strcpy(avatar.name, "Aang");
    strcpy(avatar.element, "Air");
    printf("%s's element is: %s.\n", avatar.name, avatar.element);

    return 0;
}