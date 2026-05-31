// header file contains all the functions

#define MAX_NAME_LENGTH 100

typedef struct player *Player;
// replace (struct player *) with Player

// Create a player by allocating memory,
// populating their data then returning a pointer to them
struct player *create_player(char new_name[MAX_NAME_LENGTH], struct player *new_next);

// Loop through and display the players
// One per line in the terminal
// Returns the number of players that it printed out
int print_players(struct player *head);

// Insert into a list alphabetically
// Returns the head of the list (even if it has changed)
struct player *insert_alpha(struct player *head, char new_name[MAX_NAME_LENGTH]);

// Find the player that matches rem_name in the list starting at head
// Remove and free that player, return the head (it may have changed)
struct player *remove_player(struct player *head, char rem_name[MAX_NAME_LENGTH]);

// Ask for input from the user to remove a player.
// Return the head of the list (it may have changed)
struct player *read_name_and_remove(struct player *head);

// Free all the players in the given list
void free_list(struct player *head);

/*
int how_many_players(struct player *head);

void print_winner(struct player *head);

*/