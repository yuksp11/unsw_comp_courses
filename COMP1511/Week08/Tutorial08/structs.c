#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_NAME_LENGTH 20

struct student {
    char name[MAX_NAME_LENGTH];
    int zid;
    double ass1_mark;
};

void print_student(struct student s);

int main (void) {
    /*
    int array[10] = {0};
    printf("%d\n", array[4]);
    */

    struct student andrew;
    // andrew.name = "Andrew Taylor";
    strncpy(andrew.name, "Andrew Taylor", MAX_NAME_LENGTH);
    // the naming format is the way how you 
    // access an element in a struct
    andrew.zid = 5151515;
    andrew.ass1_mark = 60.2;

    print_student(andrew);

}

void print_student(struct student s) {
    printf("%s (%d) got %lf in their ass1.\n", s.name, s.zid, s.ass1_mark);
}