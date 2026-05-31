/*
Battle Royale - Implementation File
A linked list example that tracks players in a game.
We want to be able to maintain the list
as well as remove players as they are knocked out.
We also want to be able to display who is currently
still in the game.
*/

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include "battle_royale.h"

// Structs
struct player {
    struct player *next;
    char name[MAX_NAME_LENGTH];
};

// Allocate memory for a player node
// Populate that node with new_name and new_next
// Return a pointer to the allocated memory
struct player *create_player(char new_name[MAX_NAME_LENGTH], struct player *new_next) {
    struct player *new_player = malloc(sizeof (struct player));
    new_player->next = new_next;
    strcpy(new_player->name, new_name);
    return new_player;
}

// Takes the head of the list
// Prints out everyone who is in the list
int print_players(struct player *head) {
    struct player *current = head;
    int num_players = 0;
    while (current != NULL) { // I'm looking at a valid player
        printf("%s\n", current->name);
        num_players++;
        current = current->next;
    }
    return num_players;
}

struct player *print_before(struct player *player_list,
                            struct player *after) {
    // loop until you see the after pointer
    struct player *curr = player_list;
    struct player *prev = NULL;
    while (curr != after) {
        prev = curr;
        curr = curr->next;
    }
    if (prev != NULL) {
        // element exists, print its name
        printf("%s\n", prev->name);
    }
    return prev;
}

// Print out the names stored in the list in reverse order
// This is a procedural programming implementation
void reverse_print(struct player *player_list) {
    struct player *end = NULL;
    int finished = 0;
    // Loop once for each name in the list
    while (!finished) {
        // tracks backwards in a list
        end = print_before(player_list, end);
        if (end == NULL) {
            finished = 1;
        }
    }
}

// Print out the names stored in the list in reverse order
// This is a recursive programming implementation
void rev_print_rec(struct player *player_list) {
    if (player_list != NULL) {
        // there are element(s)
        rev_print_rec(player_list->next);
        printf("%s\n", player_list->name);
    }
}


// Inserts into a list (head) alphabetically.
// Assumes the list is already in alphabetical order
// Returns the head of the list (it may have changed)
struct player *insert_alpha(struct player *head, char new_name[MAX_NAME_LENGTH]) {
    // loop through and find the insertion point
    struct player *current = head;
    struct player *previous = NULL;
    while (current != NULL && strcmp(current->name, new_name) < 0) {
        // go past any names that are earlier than us alphabetically
        previous = current;
        current = current->next;
    } // current is now the first player in the list with a name "higher or equal"
      // than new_name
      // previous is now the last player in the list with a name "lower"
      // than new_name

    if (previous == NULL) {
        // Inserting at the head of a list
        // also works for an empty list (head == NULL)
        head = create_player(new_name, head);
    } else {
        // Inserting further down the list
        previous->next = create_player(new_name, previous->next);
    }

    return head;
}

// Loop through list looking for a match of
// player's name to rem_name
// Remove and free that node (if it exists)
// Return the possibly-changed head of the list
// Note: head only changes if we remove the first player
struct player *remove_player(struct player *head,
                             char rem_name[MAX_NAME_LENGTH]) {
    // Loop through and stop with curr->name == rem_name
    struct player *curr = head;
    struct player *prev = NULL;
    while (curr != NULL && strcmp(rem_name, curr->name) != 0) {
        prev = curr;
        curr = curr->next;
    }

    if (curr != NULL) {
        // curr now points at a player whose name matches rem_name
        if (prev == NULL) { // (head == curr) also works
            // removing the head of the list
            head = curr->next;
        } else {
            // removing an element somewhere other than the head
            prev->next = curr->next;
        }
        free(curr);
    }
    // or curr is NULL if it has reached the end of the list

    return head;
}

// Ask the user for a player's name to remove.
// Remove that node and return the head of the list (may have changed)
struct player *remove_by_name(struct player *head) {
    printf("Who's just been knocked out?\n");
    char input[MAX_NAME_LENGTH];
    fgets(input, MAX_NAME_LENGTH, stdin);
    // fgets will store the \n that we type in in the input string
    // if we find a \n at the end of input, remove it from the string
    if (input[strlen(input) - 1] == '\n') {
        input[strlen(input) - 1] = '\0';
    }
    head = remove_player(head, input);
    return head;
}

// Free all elements of the list starting at head
void free_list(struct player *head) {
    struct player *curr = head;
    while (curr != NULL) {
        struct player *free_node = curr;
        curr = curr->next;
        free(free_node);
    }
}

