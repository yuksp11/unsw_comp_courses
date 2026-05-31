#include <stdio.h>

#define SIZE 50
#define MAX_CARDS 1024

int read_cards(int deck[MAX_CARDS]);
void shuffle_cards(int deck[MAX_CARDS], int length);
void print_cards(int deck[MAX_CARDS], int length);
void swap_nums(int *p, int *q);

int main(void) {
    int cards[MAX_CARDS] = {0};
    int deck_size = read_cards(cards);
    shuffle_cards(cards, deck_size);
    print_cards(cards, deck_size);
    
    return 0;
}

void shuffle_cards(int deck[MAX_CARDS], int length) {
    int i = 0;
    while (i < length) {
        print_cards(deck, length);
        int j = (i * 3) % length;
        swap_nums(&deck[i], &deck[j]);
        printf("swap %d and %d\n", i, j);
        i++;
    }
}
// given pointers to int variables swap their values
void swap_nums(int *p, int *q) {
    int temp = *q;
    *q = *p;
    *p = temp;

}

// write out the first 'length' cards in deck
void print_cards(int deck[MAX_CARDS], int length) {
    int j = 0;
    while (j < length) {
        printf("%d", deck[j]);
        j++;
    }
    printf("\n");
}

// asks the user how many cards to read_cards
// read that many cards into 'deck'
// and then returns the number of cards
int read_cards(int deck[MAX_CARDS]) {
    printf("How many cards? ");
    int n_cards;
    scanf("%d", &n_cards);

    if (n_cards > MAX_CARDS) {
        printf("can only handle %d cars\n", MAX_CARDS);
        n_cards = MAX_CARDS;
    }

    int i = 0;
    while (i < n_cards) {
        scanf("%d", &deck[i]);
        i++;
    }
    return n_cards;
}