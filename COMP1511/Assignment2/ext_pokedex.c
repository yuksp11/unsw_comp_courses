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
#include <ctype.h>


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
    Pokedex prev_state;
    Pokedex head_of_sub;
    struct dexnode *next;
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

/*
struct sub_pokedex {
    struct pokedex *head;
    struct pokedex *next;
};
*/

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
int search_substring_in_name(char pokemon_name[], char substr[]);
int match_the_rest(int index, char pokemon_name[], char substr[]);
Pokedex initial_copied_pokedex(Pokedex pokedex);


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
    pokedex->prev_state = NULL;
    pokedex->head_of_sub = NULL;
    pokedex->next = NULL;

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

// to search for keywords in the form on substrings
// in the names of the pokemon.
// to be called in the search_pokemon function

int search_substring_in_name(char pokemon_name[], char substr[]) {

    // 0 means no match found
    // 1 means match found
    int match = 0;
    int i = 0;
    // finding the length of the pokemon name
    // so that we can loop for the while name string
    int length_of_pokemon_name = strlen(pokemon_name);

    // only focus on the first letter of the given substring
    int first_letter = substr[0];

    while (i < length_of_pokemon_name) {
        int pokemon_name_ascii = pokemon_name[i];
        int pokemon_name_ascii_lower = tolower(pokemon_name[i]);
        int pokemon_name_ascii_upper = toupper(pokemon_name[i]);

        // looping through every character in the name string
        // to find if any of the characters match the first letter of the 
        // given substring.
        // converting the characters to upper/lower case to match them
        if ((pokemon_name_ascii == first_letter) || 
            (pokemon_name_ascii_lower == first_letter) ||
            (pokemon_name_ascii_upper == first_letter)) {
            
            // if they match, go ahead and check if the rest of the substring
            // actually matches as a whole with the name string
            match = match_the_rest(i, pokemon_name, substr);
            if (match == 1) {
                // match found so leave while loop
                break;
            }

        }
        i++;
        
    } 
    return match;   
}

// this function will be called in the search_substring_in_name
// function. function will be called only when it has been detected that 
// the substring's first character matches with any of the 
// characters in the pokemon name string.

int match_the_rest(int index, char pokemon_name[], char substr[]) {

    // since a match has so far been found
    // setting the
    int match = 1;
    int i = 0;
    // index to start looping for the pokemon name
    int j = index;
    int length_of_substr = strlen(substr);

    while (i < length_of_substr) {
        int pokemon_name_ascii = pokemon_name[j];
        int substr_ascii = substr[i];
        int substr_ascii_lower = tolower(substr[i]);
        int substr_ascii_upper = toupper(substr[i]);

        if ((substr_ascii == pokemon_name_ascii) || 
            (substr_ascii_lower == pokemon_name_ascii) ||
            (substr_ascii_upper == pokemon_name_ascii)) {

            i++;
            j++;
            match = 1;
        } else  {
            // once one not matched, breaking from the while loop
            match = 0;
            break;
        }
    }

    return match;
}

Pokedex initial_copied_pokedex(Pokedex pokedex) {

    Pokedex initial_pokedex = new_pokedex();
    pokedex->curr = pokedex->head; 

    while (pokedex->curr != NULL) {

        add_pokemon(initial_pokedex, pokedex->curr->pokemon);

        pokedex->curr= pokedex->curr->next;
    }
    return initial_pokedex;
}
/*

    if (pokedex->head == NULL) {
        return NULL;
    }
    struct dexnode *new_head = create_new_dexnode(pokedex->head->pokemon);

    // new_prev keeps track of the previous node before the new one
    struct dexnode *new_prev = new_head;
    // old_curr keeps track of the data from the old linked list we want to copy
    struct dexnode *old_curr = pokedex->head->next;

    while (old_curr != NULL) {
        struct dexnode *new = create_new_dexnode(old_curr->pokemon);
        new_prev->next = new;
        new_prev = new_prev->next;
        old_curr = old_curr->next;
    }
    return new_head;

*/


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
        // printf("entering if statement..\n");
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
        // printf("entering second if statement..\n");
        pokedex->curr->find = 0;

    } else {
        pokedex->curr = pokedex->head;
        if (pokedex->selected != NULL && pokedex->selected != pokedex->head) {
            while (pokedex->selected != pokedex->curr->next) {
                // printf("entering while loop..\n");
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
            // printf("entering third if condition..\n");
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
        // seems to be working fine..
        if (pokedex->selected == pokedex->head && 
            pokedex->selected->next == NULL) {
            temp = pokedex->head;
            pokedex->head = NULL;
            pokedex->selected = NULL;
            pokedex->curr = NULL;
        }
        // If the currently selected pokemon is the head of the pokedex
        // remove the initial the pokemon from the head of the pokedex.
        // seems to be working fine..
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
    
    char pokedex_string[10000] = {};
    
    while (pokedex->curr != NULL) {
        // char each_pokemon_string[10000] = {};

        pokemon_type type1 = pokemon_first_type(pokedex->curr->pokemon);
        pokemon_type type2 = pokemon_second_type(pokedex->curr->pokemon);

        sprintf(pokedex_string, "%03d %s %6lf %6lf", 
        pokemon_id(pokedex->curr->pokemon), pokemon_name(pokedex->curr->pokemon), 
        pokemon_height(pokedex->curr->pokemon), pokemon_weight(pokedex->curr->pokemon));
        
        if (type2 == NONE_TYPE) {
            sprintf(pokedex_string, "%s", type_code_to_str(type1));
        } else {
            sprintf(pokedex_string, "%s %s", type_code_to_str(type1),
                                             type_code_to_str(type2));
        }
       
        // each pokemon information is seprated by a new line

        sprintf(pokedex_string, "\n");
            
        pokedex->curr = pokedex->curr->next;
    }
    //sprintf(pokedex_string, '\0');

    save_string(filename, pokedex_string);
    
}

/*
 * Loads a pokedex from a text file
 * Use the functions in ext_save.h to load the text from a file
 */
Pokedex load_pokedex(char* filename) {
    
    char pokedex_string[10000] = {};
    pokedex_string = load_string(filename);

    // pokedex_string = load_string(filename);
    Pokedex pokedex_loaded = new_pokedex();

    while (pokedex_string != '\0') {

        strncat(pokedex_loaded, pokedex_string, 10000);

    }


    return pokedex_loaded;
}

//////////////////////////////////////////////////////////////////////
//                     Stage 5 Extension Functions                  //
//////////////////////////////////////////////////////////////////////

// Create a new Pokedex which contains only the Pokemon of a specified
// type from the original Pokedex.
Pokedex get_pokemon_of_type(Pokedex pokedex, pokemon_type type) {
    
    // Pokedex initial_pokedex = initial_copied_pokedex(pokedex);
    
    Pokedex sub_pokedex = new_pokedex();
    sub_pokedex->head = NULL;
    

    Pokedex pokedex_of_same_types = new_pokedex();
    pokedex->curr = pokedex->head; 

    while (pokedex->curr != NULL) {
        if ((type == pokemon_first_type(pokedex->curr->pokemon) || 
            type == pokemon_second_type(pokedex->curr->pokemon)) &&
            pokedex->curr->find == 1) {

            add_pokemon(pokedex_of_same_types, pokedex->curr->pokemon);

        }
        pokedex->curr= pokedex->curr->next;
    }

    sub_pokedex = pokedex_of_same_types;
    pokedex_of_same_types->next = pokedex->prev_state;
    pokedex->head_of_sub = pokedex_of_same_types->next;
    

    return sub_pokedex;
}

// Create a new Pokedex which contains only the Pokemon that have
// previously been 'found' from the original Pokedex.

Pokedex get_found_pokemon(Pokedex pokedex) {
    
    // Pokedex initial_pokedex = initial_copied_pokedex(pokedex);

    
    Pokedex sub_pokedex = new_pokedex();
    sub_pokedex->head = NULL;
    

    Pokedex pokedex_of_found_pokemon = new_pokedex();
    pokedex->curr = pokedex->head; 

    while (pokedex->curr != NULL) {
        if (pokedex->curr->find == 1) {

            add_pokemon(pokedex_of_found_pokemon, pokedex->curr->pokemon);

        }
        pokedex->curr= pokedex->curr->next;
    }

    sub_pokedex = pokedex_of_found_pokemon;
    pokedex_of_found_pokemon->next = pokedex->prev_state; 
    pokedex->head_of_sub = pokedex_of_found_pokemon->next;
       

    return sub_pokedex;

}


// Create a new Pokedex containing only the Pokemon from the original
// Pokedex which have the given string appearing in its name.
Pokedex search_pokemon(Pokedex pokedex, char *text) {
    
    //Pokedex initial_pokedex = initial_copied_pokedex(pokedex);
    
    Pokedex sub_pokedex = new_pokedex();
    sub_pokedex->head = NULL;
    

    Pokedex pokedex_of_searched_pokemon = new_pokedex();
    pokedex->curr = pokedex->head; 


    while (pokedex->curr != NULL) {
        
        if (search_substring_in_name(pokemon_name(pokedex->curr->pokemon), text) == 1
            && pokedex->curr->find == 1) {

            add_pokemon(pokedex_of_searched_pokemon, pokedex->curr->pokemon);

        }
        pokedex->curr= pokedex->curr->next;
    }

    sub_pokedex = pokedex_of_searched_pokemon;
    pokedex_of_searched_pokemon->next = pokedex->prev_state;
    pokedex->head_of_sub = pokedex_of_searched_pokemon->next;
    

    return sub_pokedex;
}

// Free's the current sub-list and returns the original pokedex state, 
// prior to the search
Pokedex end_search(Pokedex sub_pokedex) {

    // Pokedex initial_pokedex = initial_copied_pokedex(sub_pokedex);
    // destroy_pokedex(sub_pokedex);
    
    /*
    if (sub_pokedex->prev_state == NULL) {
        exit(1);
    }
    */
 
    sub_pokedex->prev_state = sub_pokedex->head_of_sub;
    // free(sub_pokedex->head);
    return (sub_pokedex->prev_state);

    
    /*
    struct dexnode *current = sub_pokedex->head;
    destroy_pokedex(sub_pokedex);
    
    struct dexnode *curr = sub_pokedex->head;
    while (curr != NULL) {
    }
    

    if (sub_pokedex->next != NULL) {
        return sub_pokedex->next;
    } else {
        return 0;
    }
    */
    // return NULL;
}

// Add definitions for your own functions here.
