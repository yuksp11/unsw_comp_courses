#include <stdlib.h>
#include <stdio.h>
#include "battle_royale.h"

int main(void) {
    struct player *head = NULL;
    head = insert_player_alphabetically(head, "Shrey");
    head = insert_player_alphabetically(head, "Anosua");
    head = insert_player_alphabetically(head, "Zoe");
    head = insert_player_alphabetically(head, "Alvin");
    head = insert_player_alphabetically(head, "Tom");
    head = insert_player_alphabetically(head, "Andrew");

    while (print_players(head) > 1) {
        head = read_name_and_remove(head);
        printf("----------\n");
    }
    printf("is the winner!\n");
    free_list(head);
}