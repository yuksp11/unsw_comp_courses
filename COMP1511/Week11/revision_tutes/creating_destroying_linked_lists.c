#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    struct node *next;
}

// inserts node at end of the list with value 
struct node *add_node(struct node *head, int val);

// creates a new node with value
struct node *new_node(int val);

int main(int argc, char *argv[]) {



}

// 1->3->5->6->NULL

void add_node(struct node *head, int val) {

    if (head == NULL) {
        head = new_node(val);
    }    
    else {
        struct node *curr = head;
        // come out of the while loop with the curr pointer
        // pointing to the second last node (the one before NULL)
        while (curr->next != NULL) {

            curr = curr->next;
        }
        curr->next = new_node(val);
        
    }

}

struct node *new_node(int val) {
    struct node *new = mallic(sizoeof(struct node));
    new->value = val;
    new->next = NULL;
    return new;
}

struct node *add_at_head(struct node *head, int val) {

    struct node *new = new_node(val);

    if (head == NULL) {
        return new;
    }
    else {
        new->next = head;
        return new;
    }

}

struct node *add_after_second(struct node *head, int val) {

    struct node *new = new_node(val);
    int i = 0;
    // exit the while loop point at the second element
    while (i < 2) {

        i++;
        curr = curr->next;
    }
    struct node *temp = NULL;
    // safely storing whats after the second element
    temp = curr->next;
    curr->next = new;
    new->next = temp;
    // OR WE CAN DO:
    new->next = curr->next;
    curr->next = new;


}
// given an integer
// remove the nth value from the linked list
// if index > length delete last element
struct node *delete_at_nth(struct node *head, int index) {

    // when head is NULL
    // one item in linked list
    // when head is NOT NULL
    // index > length of linked list

    if (head == NULL) {
        return NULL;
    }
    // if there is only one element in the list
    else if(head->next == NULL) {
        free(head);
        return NULL;
    }
    if (index == 0) {
        struct node *new_head = head->next;
        free(head);
        return new_head;
    }


    // there must be at least 2 items in the list
    
    struct node *curr = head;
    int i = 0;
    while (i < (index - 1) && curr != NULL) {
        i++;
        curr = curr->next;
    }
    // we know index > length of linked list.
    // so here we have to delete last element in the linked list.
    if (curr == NULL) {
        // go back and loop again to find the second last element
        struct node *curr2 = head;
        while (curr2->next->next != NULL) {

            curr2 = curr2->next;
        }
        curr = curr2;
    }
    // after this happens, current is at the one before node to be deleted
    // curr->next should be deleted 
    struct node *temp = curr->next->next;
    free(curr->next);
    curr->next = temp;

    return head;

}


