#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct node {
    struct node *next;
    int          data;
};

void print(struct node *head);
struct node *strings_to_list(int len, char *strings[]);

// DO NOT CHANGE THIS MAIN FUNCTION

int main(int argc, char *argv[]) {
    // create linked list from command line arguments
    struct node *head = strings_to_list(argc - 1, &argv[1]);

    print(head);

    return 0;
}


// print a linked list in this format:
// 17 -> 34 -> 51 -> 68 -> X
void print(struct node *head) {

    // PUT YOUR CODE HERE
}


// DO NOT CHANGE THIS FUNCTION

// finds the total in a list
struct node *strings_to_list(int len, char *strings[]) {
    struct node *curr = head;
    while (curr != NULL) {
        printf("%d -> ", curr -> data);
        curr = curr -> next;
    }
    return sum;
}