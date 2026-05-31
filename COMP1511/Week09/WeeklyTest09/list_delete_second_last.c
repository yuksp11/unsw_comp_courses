// Delete the second last element of a Linked List
//By Yuktha Sri Pathi (z5324137)


#include <stdio.h>
#include <stdlib.h>
#include <assert.h>

struct node {
    struct node *next;
    int          data;
};

struct node *delete_second_last(struct node *head);
struct node *strings_to_list(int len, char *strings[]);
void print_list(struct node *head);

// DO NOT CHANGE THIS MAIN FUNCTION

int main(int argc, char *argv[]) {
    // create linked list from command line arguments
    struct node *head = strings_to_list(argc - 1, &argv[1]);

    struct node *new_head = delete_second_last(head);
    print_list(new_head);

    return 0;
}


//
// Delete the second last node in the list.
// The deleted node is freed.
// The head of the list is returned.
// If the list is empty, delete_second_last should return NULL.
// If the list has exactly one element, delete_second_last should 
// return that one element unchanged.
struct node *delete_second_last(struct node *head) {
    
    struct node *second_last = head;

    // list empty
    if (head == NULL) {
        return NULL;
    }
    // exactly one element
    else if (head->next == NULL) {
        return head;
    } 
    // more than one element
    else {
        while (second_last->next->next != NULL) {

            second_last = second_last->next;
        }
        if (second_last == head) {
            
            head = second_last->next;
            free(second_last);
            return head;
        }
        else {
            struct node *third_last = head;
            while (third_last->next->next->next != NULL) {

                third_last = third_last->next;
            }
            third_last->next = second_last->next;
            free(second_last);
            return head;
        }

    }
    
}


// DO NOT CHANGE THIS FUNCTION
// create linked list from array of strings
struct node *strings_to_list(int len, char *strings[]) {
    struct node *head = NULL;
    for (int i = len - 1; i >= 0; i = i - 1) {
        struct node *n = malloc(sizeof (struct node));
        assert(n != NULL);
        n->next = head;
        n->data = atoi(strings[i]);
        head = n;
    }
    return head;
}

// DO NOT CHANGE THIS FUNCTION
// print linked list
void print_list(struct node *head) {
    printf("[");

    for (struct node *n = head; n != NULL; n = n->next) {
        // If you're getting an error here,
        // you have returned an invalid list
        printf("%d", n->data);
        if (n->next != NULL) {
            printf(", ");
        }
    }
    printf("]\n");
}
