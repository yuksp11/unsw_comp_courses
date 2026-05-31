#include <stdio.h>
#include <string.h>

#define MAX_LENGTH 100

struct bender {
    char name[MAX_LENGTH];
    char element[MAX_LENGTH];
    int power;
};

void display_person(struct bender *person);

int main(void) {
    // create a struct variable
    struct bender avatar;

    // create a pointer to the struct variable
    // variable 2 is struct bender *
    struct bender *andrew = &avatar;
    // can also write the above as;
    // struct bender *andrew;
    // andrew = &avatar;

    // given a pointer to a struct
    // use can use . and * to access
    (*andrew).power = 100;

    // but there is a better way
    // -> dereferences the pointer and
    // LHS -> RHS, pointer -> struct
    // accesses a field inside the struct:
    andrew->power = 100;

    strcpy(andrew->name, "Andrew");
    strcpy(andrew->element, "Code");
    display_person(andrew);

    return 0;
}

void display_person(struct bender *person) {
    printf("Name: %s\n", person->name);
    printf("Element: %s\n", person->element);
    printf("Power: %d\n", person->power);
}