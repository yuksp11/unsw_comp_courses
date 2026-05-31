
#include "list.h"

static void swap(Node *ptr1, Node *ptr2);

// Your task is to write a function, reverseDLList, 
// that reverses a given doubly linked list. You should 
// not change the values in any nodes or create any new 
// nodes - instead, you should rearrange the nodes of the given list.
void reverseDLList(List l) {
	Node curr = l->first;
	while (curr != NULL) {
		// swap the pointers to the prev node and the next node
		swap(&(curr->prev), &(curr->next));
		// loop backwards
		curr = curr->prev;
	}
	// swapping the pointers of the first and the last nodes
	swap(&(l->first), &(l->last));
}

// func to swap the pointers between 2 consecutive nodes
// *ptr1 came first then *ptr2
static void swap(Node *ptr1, Node *ptr2) {
	Node temp = *ptr1;
	*ptr1 = *ptr2;
	*ptr2 = temp;
}