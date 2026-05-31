// Use structs and pointers to represent Pokemon evolution
// Created by
// Yuktha Sri Pathi (z5324137)
// Created on 25 July 2021

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_SIZE 50

// Do not edit this struct. You may use it exactly as it is
// but you cannot make changes to it
struct pokemon {
    char name[MAX_NAME_SIZE];
    struct pokemon *evolution;
};

// Create a pokemon 
struct pokemon *create_pokemon(char name[MAX_NAME_SIZE]) {
    // allocate memory for a pokemon struct
    struct pokemon *new_pokemon = malloc(sizeof(struct pokemon));
    // copying the input to the destination
    // (struct destination field, the input parameter)
    strncpy(new_pokemon->name, name, MAX_NAME_SIZE); 
    // the evolution pointer pointing at NULL
    new_pokemon->evolution = NULL;
    
    return new_pokemon;
}

// Link a pokemon to another that it evolves into
void evolve_pokemon(struct pokemon *base, struct pokemon *evolution) {
    // base linking to the new evolution using the
    // evolution pointer
    base->evolution = evolution;
    
}

// Print out the evolution of a pokemon
void print_evolution(struct pokemon *p) {
    // made a new variable
    // making a new linked list which i want to print
    struct pokemon *node = p;
    while (node != NULL) {
        // printing the data which the current node is pointing at
        printf("%s\n", node->name);
        // setting the new current to be the next in line
        node = node->evolution;
    }
    
}

// This is a simple main function which could be used
// to test your pokemon functions.
// It will not be marked.
// Only your pokemon functions will be marked.

int main(void) {
    struct pokemon *pikachu = create_pokemon("Pikachu");
    struct pokemon *raichu = create_pokemon("Raichu");
    evolve_pokemon(pikachu, raichu);
    print_evolution(pikachu);
    return 0;
}