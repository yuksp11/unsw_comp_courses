/*  Battle Royale - Header File
    A linked list example that tracks players in a game.
    We want to be able to maintain the list
    as well as remove players as they are knocked out.
    We also want to be able to display who is currently
    still in the game.
    
    Marc Chee (cs1511@cse.unsw.edu.au) April 1st 2021
*/

#define MAX_NAME_LENGTH 100

// Create a player by allocating memory,
// populating their data then returning a pointer to them
struct player *create_player(char new_name[MAX_NAME_LENGTH], struct player *new_next);

// Loop through and display the players
// One per line in the terminal
// Returns the number of players that it printed out
int print_players(struct player *head);

// Print out the names stored in the list in reverse order
// This is a procedural programming implementation
void reverse_print(struct player *player_list);

// Print out the names stored in the list in reverse order
// This is a recursive programming implementation
void rev_print_rec(struct player *player_list);

// Insert into a list alphabetically
// Returns the head of the list (even if it has changed)
struct player *insert_alpha(struct player *head, char new_name[MAX_NAME_LENGTH]);

// Find the player that matches rem_name in the list starting at head
// Remove and free that player, return the head (it may have changed)
struct player *remove_player(struct player *head, char rem_name[MAX_NAME_LENGTH]);

// Ask for input from the user to remove a player.
// Return the head of the list (it may have changed)
struct player *remove_by_name(struct player *head);

// Free all the players in the given list
void free_list(struct player *head);