#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 20

struct student {
    char name[MAX_NAME_LENGTH];
    int zid;
    double ass1_mark;
};

void print_student_pointer(struct student *s);
struct student *create_student(char name[MAX_NAME_LENGTH], int zid, double
ass1_mark);

int main (void) {
    // sizeof finds the respective memory that each type needs
    // so don't have to set a limit
    ////struct student *tom = malloc(sizeof(struct student));
    struct student *tom = create_student("Tom Kunc", 5252525, 71);
    struct student *alvin = create_student("Alvin", 5324576, 65);
    struct student *james = create_student("James", 567311, 79);
    tom -> next = alvin;
    alvin -> next = james;

    // *tom is a struct student
    // *tom = andrew type wise based on the struct.c file
    /*
    tom -> zid = 5252525;
    tom -> ass1_mark = 71;
    strncpy(tom -> name, "Tom Kunc", MAX_NAME_LENGTH);
    */

    print_student_pointer(tom);
    print_student_pointer(alvin);
    print_student_pointer(james);

    free(tom);
    free(alvin);
    free(james);

}

struct student *create_student(char name[MAX_NAME_LENGTH], int zid, double
ass1_mark) {
    struct student *new = malloc(sizeof(struct student));
    new -> zid = zid1;
    new -> ass1_mark = ass1_mark1;
    strncpy(new -> name, name1, MAX_NAME_LENGTH);
    // resetting
    new -> next = NULL;

    return new;
}

void print_student_pointer(struct student *s) {
    printf("%s (%d) got %lf in their ass1.\n", s -> name, s -> zid, s -> ass1_mark);
}