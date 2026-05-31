// exam_q6.c
//
// This program was written by z5555555
// on INSERT-DATE-HERE

#include <stdio.h>
#include <stdlib.h>

// Do not edit this struct. You may use it exactly as
// it is but you cannot make changes to it

// A node in a linked list
struct node {
    int height;
    struct node *next;
};

// ADD ANY FUNCTION DECLARATIONS YOU WISH TO USE HERE
struct node *ordering(struct node *head);

struct node *mountaineer(struct node *head) {
    
    int highest = 0;

    struct node *curr = head;
    // looping to find the highest point.
    while (curr != NULL) {

        if (curr->height > highest) {
            highest = curr->height;
        }

        curr = curr->next;
    }
    struct node *curr2 = head;
    // leave the while loop with the curr pointer pointing
    // to the highest node.
    while (curr2->height != highest) {

        curr2 = curr2->next;
    }
    curr2->next = NULL;

    struct node *ordered_head = ordering(head);
    

    return ordered_head;
}

struct node *ordering(struct node *head) {

    int exit = 0;

    // bigger while loop to find the other disordered elements
    while (exit != 1) {
        struct node *prev = NULL;
        // head changes every time
        struct node *remove_node = head;

        // finding the node that needs to be removed
        // first 2 cases returns as it is inputted, no changes made.
        // leave the while loop with the remove_node pointer pointing to the lesser value
        while (remove_node != NULL && remove_node->next != NULL 
               && remove_node->height <= remove_node->next->height) {

            prev = remove_node;
            remove_node = remove_node->next;

        }
        // if a disordered node was found above, remove it
        if (remove_node != NULL && remove_node->next != NULL) {

            // didnt enter the while loop
            // the very first node is already disordered
            // need to be removed
            if (prev == NULL) {
                // remove_node is the first element of the list
                // setting new head to be the next element in the list
                head = remove_node->next;
            } 
            // disordered node found thru while loop
            else {
                // linking the node before the one u have to remove
                // to the one after the one u want to remove
                prev->next = remove_node->next;
            }
            
            free(remove_node);

        } else {
            // there is no node to remove, 
            // list is not disordered.
            // all ordered
            exit = 1;
        }
    }

    return head;
}


///////////////////////////////////////////////////////////////
//
// YOU DO NOT NEED TO UNDERSTAND CODE BELOW THIS COMMENT
// 
// DO NOT CHANGE CODE BELOW THIS COMMENT
//
// IF YOU THINK YOU NEED TO CHANGE ANYTHING BELOW THIS COMMENT,
// YOU HAVE MISUNDERSTOOD THE QUESTION
//
///////////////////////////////////////////////////////////////

void print_and_free_list(struct node *head) {
    if (head == NULL) {
        printf("\n");
        return;
    }
    printf("%d, ", head->height);
    print_and_free_list(head->next);
    free(head);
}

struct node *make_list(int length, char *argv[]) {
    struct node *head = malloc(sizeof (struct node));
    struct node *n = head;
    int i = 0;
    while (i < length) {
        n->height = strtol(argv[i + 1], NULL, 10);
        if (i < length - 1) {
            // there are more nodes to make
            n->next = malloc(sizeof (struct node));
            n = n->next;
        } else {
            n->next = NULL;
        }
        i++;
    }
    return head;
}

int main(int argc, char *argv[]) {
    struct node *head = make_list(argc - 1, argv);
    struct node *return_path = mountaineer(head);
    printf("Given stopping points: ");
    print_and_free_list(head);

    printf("Return stopping points: ");
    print_and_free_list(return_path);
    return 0;
}
