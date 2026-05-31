#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 100

struct print_player {
    struct player *next;
    char name[MAX_NAME_LENGTH];
};

struct player *create_player(char new_name[MAX_NAME_LENGTH],
struct player *new_next);
void print_players(struct player *head);
struct player *insert_player_alphabetically(struct player *head, char new_name[]);
struct player *remove_player(struct player *head, char rem_name[]);
struct player *read_name_and_remove(struct player *head);
void free_players(struct player *head);


int main(void) {
    struct player *n;
    // the pointer points to the first thing in the list
    struct player *head = NULL;
    head = insert_player_alphabetically(head, "Marc");
    head = insert_player_alphabetically(head, "Chicken");
    head = insert_player_alphabetically(head, "Shrey");
    head = insert_player_alphabetically(head, "Anosua");
    print_players(head);
    //head = remove_player(head, "Zoe");
    while (head->next)!= NULL) {
        head = remove_by_name(head);
        printf("------------------------\n");
        print_players(head);   
    }
    // printing out the last player in the list
    printf("The winner is %s\n", head->name);
    free_players(head);
    return 0;
}

// read a player from stdin and remove them from list
// return possibly new list head
struct player *read_name_and_remove(struct player *head) {
    char input[MAX_NAME_LENGTH];
    printf("Name of player to remove: ");
    // fgets asks for input on a new line
    fgets(r_name, MAX_NAME_LENGTH, stdin);
    // to solve the new line issue
    // strlen() calculates the length of the string, 
    // not including '/0'
    // -1 because doesnt count the new line
    int name_characters = strlen(r_name) - 1;
    // to stop the string early, identifying the end of the string
    // instead of going onto the new line
    r_name[name_characters] = '\0';
    remove_player(head, r_name);
}
// function that removes a specific player from the list
// can be from the middle of the list too
// remove player matching rem_name from list pointed to by head
// return possibly new head of the list
// list head is different only when we remove first player
struct player *remove_player(struct player *head, char rem_name[]) {
    struct player *p = head;
    // before is always is always pointing to the element before
    // so when p is pointing to the first element in the list,
    // before is NULL
    struct player *before = NULL;
    // get to the end of the list
    // find the player matching the player we want to remove
    while (p != NULL && strcmp(p->name, rem_name) != 0) {
        before = p;
        p = p->next;
    }
    // checks if the player name sent is within the list of players
    if (p == NULL) {
        printf("warning: '%s' not in list\n", rem_name);
        return head;
    }
    struct player *n = p->next;
    free(p);
    if (before == NULL) {
        return n;
    } else {
        before->next = n;
        return head;
    }  
}

// a function to insert a new player after another player
struct player *insert_after(struct player *after, char new_name[]){
    if (after == NULL) {
        return create_player(new_name, NULL);
    } else {
        struct player *new_player = create_player(new_name, after->next);
        after->next = new_player;
        return after;
    }
}


// function that inserts a new player in 
// alphabetical order to the existing players as well
struct player *insert_player_alphabetically(struct player *head, char new_name[MAX_NAME_LENGTH]) {
    // loop through to find the intersection point
    struct player *current = head;
    struct player *previous = NULL;
    while (current != NULL && strcmp(current->name, new_name) < 0) {
        // go past any names that are earlier than us alphanetically
        previous = current;
        current = current->next;
    }
    // current is now the first player in the list with a name "higher or equal"
    // than new_name
    // previous is now the last player in the list with a name "lower"
    // than new_name
    if (previous == NULL) {
        // Inserting at the head of a list
        // also works for an empty list (head == NULL)
        head = create_player(new_name, head);
    } else {
        // Inserting further down the list
        previous->next = creat_player(new_name, previous->next);
    }
    return head;
}
// this is the code to print any size list
void print_players(struct player *list_head) {
    struct player *p = list_head;
    // when p is NULL, the loop stops
    // all items before p printed
    while (p != NULL) {
        // when enters loop, p is not NULL
        // ensuring that we are not using a NULL pointer
        // executes under each list element
        printf("%s\n", p -> name);
        // all list items printed
        p = p->next;
    } 
}

// function that frees all elements in a list 
void free_players(struct player *list_head) {
    struct player *p = list_head;
    while (p != NULL) {
        // all list items before p freed
        struct player *n = p->next;
        free(p);
        p = n;
        // all list items freed
    }
}

struct player *create_player(char new_name[MAX_NAME_LENGTH],
struct player *new_next) {
    // sizeof is how many bytes does a struct node need
    struct player *new_node = malloc(sizeof (struct player));
    new_node -> next = new_next;
    strncpy(new_node -> name, new_name, MAX_NAME_LENGTH);

    return new_node;
}