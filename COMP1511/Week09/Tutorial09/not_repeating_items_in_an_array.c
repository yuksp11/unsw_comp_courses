#include <stdio.h>

int main () {

    int people[5] = {0}; // 0 means i haven't seen the person yet
    int index = 0;

    // user provides index (assume they will always give a number between 0-4)
    while (scanf("%d", &index) == 1) {
        if (people[index] == 0) { // not seen yet
            printf("Saw person %d\n", index); // print the first occurence of seeing
            people[index] = 1; // marking person as seen
        }
    }

}


