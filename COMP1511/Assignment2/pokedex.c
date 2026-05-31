// Assignment 2 21T2 COMP1511: Pokedex
// pokedex.c
//
// This program was written by YUKTHA SRI PATHI (z5324137)
// on 27 July 2021
//
// Version 1.0.0: Release
// Version 1.0.1: Fixed references to create_new_dexnode in comments and error messages

#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include <string.h>

#include "ext_save.h"

// Note you are not allowed to use the strstr function in this assignment
// There are some techniques we would like you to learn to code
// that this function makes easier.

// ----------------------------------------------
// Add any extra #includes your code needs here.
// ----------------------------------------------

#include "pokedex.h"


// ----------------------------------------------
// Add your own #defines here.
// ----------------------------------------------
#define MAX_POKEMON_TYPES 19

// Note you are not permitted to use arrays in struct pokedex,
// you must use a linked list.
//
// The only exception is that char arrays are permitted for
// search_pokemon and functions it may call, as well as the string
// returned by pokemon_name (from pokemon.h).
//
// You will need to add fields to struct pokedex.
// You may change or delete the head field.
struct pokedex {
    // Points to head of pokedex
    struct dexnode *head;
    // Points to selected dexnode
    struct dexnode *selected;
    // Points to the current dexnode when going through
    // the linked list.
    struct dexnode *curr;
    // Pointer that temporarily points to a node
    // can be used for free-ing etc.
    struct dexnode *temp;
};


// You don't have to use the provided struct dexnode, you are free to
// make your own struct instead.
//
// If you use the provided struct dexnode, you will need to add fields
// to it to store other information.
struct dexnode {
    Pokemon pokemon;
    struct dexnode *next;
    // field to indicate if a Pokemon has been found
    int find;
};


// ----------------------------------------------
// Add your own structs here.
// ----------------------------------------------




// ----------------------------------------------
// Add prototypes for your own functions here.
// ----------------------------------------------

// Creates a new dexnode struct and returns a pointer to it.
static struct dexnode *create_new_dexnode(Pokemon pokemon);
void print_detail_current_pokemon(Pokedex pokedex, Pokemon pokemon);
static struct dexnode *last_dexnode(Pokedex pokedex);
void print_pokemon_name_in_asterisks(char *name);
static void destroy_dexnode(struct dexnode *node);
void remove_pokemon_while_loop_one(Pokedex pokedex);
void remove_pokemon_while_loop_two(Pokedex pokedex);


// You need to implement the following functions in their stages.
// In other words, replace the lines calling fprintf & exit with your code.
// You can find descriptions of what each function should do in pokedex.h


// Creates a new Pokedex, and returns a pointer to it.
// Note: you will need to modify this function.
Pokedex new_pokedex(void) {
    // Malloc memory for a new Pokedex, and check that the memory
    // allocation succeeded.
    Pokedex pokedex = malloc(sizeof(struct pokedex));
    assert(pokedex != NULL);

    // Set the head of the linked list to be NULL.
    // (i.e. set the Pokedex to be empty)
    pokedex->head = NULL;

    pokedex->selected = NULL;
    pokedex->curr = NULL;

    return pokedex;
}

// Create a new dexnode struct and returns a pointer to it.
//
// This function should allocate memory for a dexnode, set its pokemon
// pointer to point to the specified pokemon, and return a pointer to
// the allocated memory.
static struct dexnode *create_new_dexnode(Pokemon pokemon) {

    struct dexnode *new_dexnode = malloc(sizeof(struct dexnode));
    new_dexnode->pokemon = pokemon;
    new_dexnode->next = NULL;
    // initialising find variable to be found
    new_dexnode->find = 1;

    return new_dexnode;
}

// prints out the details that will be sent
// into the detail_current_pokemon function

void print_detail_current_pokemon(Pokedex pokedex, Pokemon pokemon) {

    if (pokedex->selected->find == 0) {

        printf("ID: %03d\n", pokemon_id(pokemon));
        printf("Name: ");
        print_pokemon_name_in_asterisks(pokemon_name(pokemon));
        printf("Height: --\n");
        printf("Weight: --\n");
        printf("Type: --\n");

    } else {
        pokemon_type type1 = pokemon_first_type(pokemon);
        pokemon_type type2 = pokemon_second_type(pokemon);

        printf("ID: %03d\n", pokemon_id(pokemon));
        printf("Name: %s\n", pokemon_name(pokemon));
        printf("Height: %6lf m\n", pokemon_height(pokemon));
        printf("Weight: %6lf kg\n", pokemon_weight(pokemon));

        if (type2 == NONE_TYPE) {
            printf("Type: %s\n", type_code_to_str(type1));
        } else {
            printf("Type: %s %s\n", type_code_to_str(type1),
                                    type_code_to_str(type2));
        }
    }
}

// Function that returns a pointer pointing to the last dexnode
// in the pokedex linked list

static struct dexnode *last_dexnode(Pokedex pokedex) {
    // start the curr pointer pointing to the head
    pokedex->curr = pokedex->head;
    if (pokedex->curr == NULL) {
        return NULL;
    } 
    // leave the loop when NULL is reached
    while (pokedex->curr->next != NULL) {

        pokedex->curr = pokedex->curr->next;
    }
    return (pokedex->curr);
}

// Function that prints the name of the pokemon
// replacing the characters in the name 
// with asterisks

void print_pokemon_name_in_asterisks(char *name) {
    int i = 0;
    while (i < strlen(name)) {
        printf("*");
        i++;
    }
    printf("\n");
}
static void destroy_dexnode(struct dexnode *node) {
    destroy_pokemon(node->pokemon);
    free(node);
}

// while loop to find the last pokemon in the pokedex
// setting its next pointer to NULL

void remove_pokemon_while_loop_one(Pokedex pokedex) {
    while (pokedex->curr != NULL) {

        if (pokedex->curr->next == pokedex->selected) {
            // point the last pokemon to the NULL
            pokedex->curr->next = NULL;
        }
        // temp pointer always points to the pokemon
        // right before the curr pointer
        pokedex->curr = pokedex->curr->next;
    }
}

// while loop to link the 2 pokemons before and 
// after the initially selected pokemon

void remove_pokemon_while_loop_two(Pokedex pokedex) {
    while (pokedex->curr != NULL) {

        if (pokedex->curr->next == pokedex->selected) {
            // the pokemon after the pokemon before 
            // the initially selected pokemon
            // will be pointing to the pokemon after 
            // the initially selected pokemon
            pokedex->curr->next = pokedex->selected->next;
        }
        // temp pointer always points to the pokemon
        // right before the curr pointer
        pokedex->curr = pokedex->curr->next;
    }
}

//////////////////////////////////////////////////////////////////////
//                         Stage 1 Functions                        //
//////////////////////////////////////////////////////////////////////

// Add a new Pokemon to the Pokedex.
// Note: you should use the create_new_dexnode function here, and add
// the newly-created dexnode to the end of the linked list of
// dexnodes in the Pokedex.
// 'a'
void add_pokemon(Pokedex pokedex, Pokemon pokemon) {
   
    struct dexnode *current_dexnode = create_new_dexnode(pokemon);
    // begin the linked list
    if (pokedex->head == NULL) {
        pokedex->head = current_dexnode;
        // setting the select pointer and the curr pointer to 
        // both point to the same selected pokemon
        pokedex->selected = pokedex->head;
        pokedex->curr = pokedex->head;
    } else {
        // adding the new pokemon to the end of the linked list
        last_dexnode(pokedex)->next = current_dexnode;
    }
    pokedex->curr->find = 1;
}

// Print out all of the Pokemon in the Pokedex.
void print_pokedex(Pokedex pokedex) {

    pokedex->curr = pokedex->head;
    while (pokedex->curr != NULL) {
        if (pokedex->curr == pokedex->selected) {
            printf("--> #%03d: ", pokemon_id(pokedex->curr->pokemon));

        } else {
            printf("    #%03d: ", pokemon_id(pokedex->curr->pokemon));
        }  
       
        if (pokedex->curr->find == 0) {  
            print_pokemon_name_in_asterisks(pokemon_name(pokedex->curr->pokemon));

        } else {
            printf("%s\n", pokemon_name(pokedex->curr->pokemon));
            
        }  

        pokedex->curr = pokedex->curr->next;
    }
    
}

// Print out the details of the currently selected Pokemon.
void detail_current_pokemon(Pokedex pokedex) {

    print_detail_current_pokemon(pokedex, get_current_pokemon(pokedex));
       
}

// Return the currently selected Pokemon.
Pokemon get_current_pokemon(Pokedex pokedex) {

    return(pokedex->selected->pokemon);
}

// Change the currently selected Pokemon to be the next Pokemon in the Pokedex.
void next_pokemon(Pokedex pokedex) {
    // pokedex->selected->next refers to the last selected pokemon
    // on the list. this is because we cannot go to the 'next pokemon'
    // once we have reached the end of the list
    if (pokedex->selected != NULL && pokedex->selected->next != NULL) {
        pokedex->selected = pokedex->selected->next;
    }
    
}

// Change the currently selected Pokemon to be the previous Pokemon in the Pokedex.
// command: '<'
void prev_pokemon(Pokedex pokedex) {
    // initialising that the curr pointer
    // is initially pointing to the pokedex's head, 
    // meaning the first dexnode in pokedex.
    pokedex->curr = pokedex->head;
    // starts off with the selected pokemon being the initial pokemon
    // the top most on the list (added the earliest).
    // if (not selecting a NULL dexnode && 
    // the selected pokemon is not pointing to the head of the pokedex,
    // meaning the first dexnode in the pokedex)
    // cannot move to the previous pokemon when you are at the head
    if (pokedex->selected != NULL && pokedex->selected != pokedex->head) {
        // leaves the while loop when pokedex->selected == pokedex->curr->next
        // leave the loop when your initial selected pokemon is 
        // equal to the pokedex->curr->next (the pokemon right before)
        while (pokedex->selected != pokedex->curr->next) {
            // moves along the list
            // to find the pokemon right before the pokemon which is
            // previously selected
            pokedex->curr = pokedex->curr->next;
        }
        // the new selected is the pokemon which is right before the
        // previously selected pokemon
        pokedex->selected = pokedex->curr;
    }
}

// Change the currently selected Pokemon to be the Pokemon with the ID `id`.
void jump_pokemon(Pokedex pokedex, int id) {

    pokedex->curr = pokedex->head;   
    // find the pokemon with the id in the parameter
    while (pokedex->selected != NULL && pokemon_id(pokedex->curr->pokemon) != id) {

        // loopin through the list to find the pokemon with the id i want
        pokedex->curr= pokedex->curr->next;
    }
    // the newly selected pokemon is the one with the matching id
    pokedex->selected = pokedex->curr;   
}

//////////////////////////////////////////////////////////////////////
//                         Stage 2 Functions                        //
//////////////////////////////////////////////////////////////////////

// Sets the currently selected pokemon's "found" status
// (1 = True, 0 = False)
// 'f' command
void set_current_pokemon_found(Pokedex pokedex, int found) {

    if (pokedex->selected != NULL) {
        pokedex->selected->find = found;
    }
    
}

// Add a pokemon before the current pokemon.
void insert_pokemon_before_current(Pokedex pokedex, Pokemon pokemon) {

    struct dexnode *current_dexnode = create_new_dexnode(pokemon);
    // begin the linked list
    // when the pokedex is empty
    if (pokedex->head == NULL) {
        pokedex->head = current_dexnode;
        // setting the select pointer and the curr pointer to 
        // both point to the same selected pokemon
        pokedex->selected = pokedex->head;
        pokedex->curr = pokedex->head;
        pokedex->curr->find = 0;
    } else if (pokedex->selected == pokedex->head) { 
        // when have the selected pointer pointing 
        // to the head of the pokedex.
        // use the insert into head logic.
        // this line is linking the new_dexnode's tail
        // to the previous head's head
        current_dexnode->next = pokedex->head;
        pokedex->head = current_dexnode;
        // setting the select pointer and the curr pointer to 
        // both point to the same selected pokemon
        pokedex->selected = pokedex->head;
        pokedex->curr = pokedex->head;
        pokedex->curr->find = 0;

    } else {
        pokedex->curr = pokedex->head;
        if (pokedex->selected != NULL && pokedex->selected != pokedex->head) {
            while (pokedex->selected != pokedex->curr->next) {
                pokedex->curr = pokedex->curr->next;
            }
            // leaves the while loop with the curr pointer pointing to yellow
            // purple arrow
            current_dexnode->next = pokedex->curr->next;
            // yellow arrow
            pokedex->curr->next = current_dexnode;
            // green arrow
            pokedex->selected = current_dexnode;
            
            pokedex->selected->find = 0;
        }
    }
    
}

// Return the total number of Pokemon in the Pokedex.
int count_pokemon_of_type(Pokedex pokedex, char *type) {
    
    pokedex->curr = pokedex->head; 
    int pokemon_type_counter = 0;  
    // find the pokemon with the type in the parameter
    while (pokedex->curr != NULL) {
        if (pokemon_first_type(pokedex->curr->pokemon) == type_str_to_code(type) 
            || pokemon_second_type(pokedex->curr->pokemon) == type_str_to_code(type)) {
            
            pokemon_type_counter++;
            // loopin through the list to find the pokemon with the type i want
        }
        pokedex->curr= pokedex->curr->next;
    } 

    return pokemon_type_counter;
}

//////////////////////////////////////////////////////////////////////
//                         Stage 3 Functions                        //
//////////////////////////////////////////////////////////////////////


// Remove the currently selected Pokemon from the Pokedex.
// Associated Pokemon information should be free'd.
// The cursor (currently-selected pokemon) should then be set to 
// the next successive pokemon. 
// If there is no successive pokemon, the cursor should be reset to
// the first pokemon of the Pokedex.
// If there are no Pokemon in the Pokedex, this function does nothing.
void remove_pokemon(Pokedex pokedex) {
    pokedex->curr = pokedex->head;
    struct dexnode *temp = NULL;

    if (pokedex->head != NULL) {
        // If there is only one pokemon in the pokedex
        // remove only that one selected pokemon
        if (pokedex->selected == pokedex->head && 
            pokedex->selected->next == NULL) {
            temp = pokedex->head;
            pokedex->head = NULL;
            pokedex->selected = NULL;
            pokedex->curr = NULL;
        }
        // If the currently selected pokemon is the head of the pokedex
        // remove the initial the pokemon from the head of the pokedex.
        else if (pokedex->selected == pokedex->head) {
            // storing the selected pointer
            temp = pokedex->selected;
            // Making the new head of the pokedex the pokemon which was
            // next in line to the previous head (which was free'd).
            pokedex->selected = pokedex->selected->next;
            
            // selected is the same as the head
            pokedex->head = pokedex->selected;
        } 
        // If the currently selected pokemon is the tail of the pokedex
        else if (pokedex->selected->next == NULL) {
            temp = pokedex->selected;
            
            // while loop is to find the pokemon before the selected one
            remove_pokemon_while_loop_one(pokedex);
            // assign the new selected at the end
            pokedex->selected = pokedex->head; 
            
    
        }
        // when the selected pokemon in anywhere 
        // but the head or the tail of the pokedex 
        else {
            temp = pokedex->selected;
            
            remove_pokemon_while_loop_two(pokedex);
            pokedex->selected = pokedex->selected->next;
                
        }
        destroy_dexnode(temp);

    }

        
}

// Destroy the given Pokedex and free all associated memory.
// Note: there is no fprintf or exit(1) in this function, as the
// Stage 1 autotests call destroy_pokedex but don't check whether
// the memory has been freed (so this function should do nothing in
// Stage 1, rather than exit).
void destroy_pokedex(Pokedex pokedex) {
    
    while (pokedex->head != NULL) {
        // temporarily storing the head pointer
        pokedex->temp = pokedex->head;
        // looping
        pokedex->head = pokedex->head->next;
        destroy_dexnode(pokedex->temp);
    }
    free(pokedex);
}


// Prints out all types of found Pokemon stored in the Pokedex.
// If the pokemon is not found, do not print out its type.
// If multiple pokemon of a single type exist on the Pokedex, the type
// should only be printed once. 
// If the Pokedex is empty, this function does nothing.
// Types should be printed out in the order that they appear in the Pokedex.
// 'y' command
void show_types(Pokedex pokedex) {

    // 0 means there has been no pokemon type repeated
    // pokemon_type == int
    pokemon_type types_in_pokedex[MAX_POKEMON_TYPES] = {0};

    pokedex->curr = pokedex->head;
    while (pokedex->curr != NULL) {
        if (pokedex->curr->find == 1) {
            // type1 is in code
            pokemon_type type1 = pokemon_first_type(pokedex->curr->pokemon);
            
            // if pokemon type not repeated
            if (types_in_pokedex[type1] == 0) {
                printf("%s\n", type_code_to_str(type1));
                // marking the pokemon type as seen
                types_in_pokedex[type1] = 1;
            }
            
            pokemon_type type2 = pokemon_second_type(pokedex->curr->pokemon);

            // The "None"-type should NOT be printed 
            if (type2 != NONE_TYPE && types_in_pokedex[type2] == 0) {
                printf("%s\n", type_code_to_str(type2));
                types_in_pokedex[type2] = 1;
            } 
        }
        pokedex->curr= pokedex->curr->next;
    }
}

// Return the number of Pokemon in the Pokedex that have been found.
// 'c' command
int count_found_pokemon(Pokedex pokedex) {
    
    pokedex->curr = pokedex->head; 
    int found_pokemon_counter = 0;  
    // detects which pokemon is found
    while (pokedex->curr != NULL) {
        if (pokedex->curr->find == 1) {    
            found_pokemon_counter++;
            // looping through the list to find pokemons which are found
        }
        pokedex->curr= pokedex->curr->next;
    }
    return found_pokemon_counter;
}

// Return the total number of Pokemon in the Pokedex.
// whether or not they have been found.
int count_total_pokemon(Pokedex pokedex) {
    
    pokedex->curr = pokedex->head; 
    int total_pokemon_counter = 0;  
    // detects each pokemon
    while (pokedex->curr != NULL) {
        total_pokemon_counter++;
        // looping through the list to count the number of pokemons
        pokedex->curr= pokedex->curr->next;
    }
    return total_pokemon_counter;

}

// NOTE: Make sure you submit ass2_pokedex before completing these.
//////////////////////////////////////////////////////////////////////
//                     Stage 4 Extension Functions                  //
//////////////////////////////////////////////////////////////////////

/*
 * Saves a pokedex to a text file
 * Use the functions in ext_save.h to save the contents to a file
 */
void save_pokedex(Pokedex pokedex, char* filename) {
    fprintf(stderr, "exiting because you have not implemented the save_pokedex function\n");
    exit(1);

}

/*
 * Loads a pokedex from a text file
 * Use the functions in ext_save.h to load the text from a file
 */
Pokedex load_pokedex(char* filename) {
    fprintf(stderr, "exiting because you have not implemented the load_pokedex function\n");
    exit(1);

    return NULL;
}

//////////////////////////////////////////////////////////////////////
//                     Stage 5 Extension Functions                  //
//////////////////////////////////////////////////////////////////////

// Create a new Pokedex which contains only the Pokemon of a specified
// type from the original Pokedex.
Pokedex get_pokemon_of_type(Pokedex pokedex, pokemon_type type) {
    fprintf(stderr, "exiting because you have not implemented the get_pokemon_of_type function\n");
    exit(1);
}

// Create a new Pokedex which contains only the Pokemon that have
// previously been 'found' from the original Pokedex.
Pokedex get_found_pokemon(Pokedex pokedex) {
    fprintf(stderr, "exiting because you have not implemented the get_found_pokemon function\n");
    exit(1);
}

// Create a new Pokedex containing only the Pokemon from the original
// Pokedex which have the given string appearing in its name.
Pokedex search_pokemon(Pokedex pokedex, char *text) {
    fprintf(stderr, "exiting because you have not implemented the search_pokemon function\n");
    exit(1);
}

// Free's the current sub-list and returns the original pokedex state, 
// prior to the search
Pokedex end_search(Pokedex sub_pokedex) {
    fprintf(stderr, "exiting because you have not implemented the end_search function\n");
    exit(1);
}

// Add definitions for your own functions here.
