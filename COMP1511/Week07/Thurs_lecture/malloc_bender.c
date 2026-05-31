// A demonstration of structs and memory allocation 
// using Element Benders as an example

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100
#define TEAM_SIZE 4

// Structures
struct bender {
    char name[MAX_LENGTH];
    char element[MAX_LENGTH];
    int power;
};

struct team {
    char name[MAX_LENGTH];
    int team_size;
    struct bender *team_members[TEAM_SIZE];
};

// Functions
struct bender *create_bender(char *b_name, char *b_element, int b_power);
void print_team(struct team *print_team);
void free_team(struct team *f_team);

int main(void) {
    struct team *companions = malloc(sizeof(struct team));
    strcpy(companions->name, "My Cabbages!");
    companions->team_size = 0;
    // inside [ ] is the index of the team member in the team
    companions->team_members[companions->team_size] =
        create_bender("Aang", "Air", 10);
    companions->team_size++;
    companions->team_members[companions->team_size] =
        create_bender("Katara", "Water", 6);
    companions->team_size++;

    print_team(companions);

    free_team(companions);
}

// Allocate memory for a bender, populate it with
// the given information, then return a pointer
// to the allocated memory location
// return malloc'ed bender initialized to supplied values
// caller must free the struct
struct bender *create_bender(char *b_name, char *b_element, int b_power) {
    struct bender *new_bender = malloc(sizeof(struct bender));

    strcpy(new_bender->name, b_name);
    strcpy(new_bender->element, b_element);
    new_bender->power = b_power;

    return new_bender;
}

// print_team will print out the details of the team members
// to the terminal. It will not change the team.
void print_team(struct team *print_team) {
    printf("Team name is %s\n", print_team->name);
    int i = 0;
    while (i < print_team->team_size) {
        printf("Team member %s uses the element: %s\n",
               print_team->team_members[i]->name,
               print_team->team_members[i]->element);
        i++;
    }
}

// Free all structs (from the team level)
void free_team(struct team *f_team) {
    // free all the allocations (bender structs) the team points at
    int i = 0;
    while (i < f_team->team_size) {
        // go through the team, free-ing each team member
        free(f_team->team_members[i]);
        i++;
    }
    // then free the team struct itself
    // free something only after using the memory
    free(f_team);
}

