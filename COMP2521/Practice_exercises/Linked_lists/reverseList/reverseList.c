
#include "list.h"

// Your task is to write a function, reverseList, that 
// reverses a given singly linked list. You should not 
// change the values in any nodes or create any new nodes 
// - instead, you should rearrange the nodes of the given list.

void listReverse(List l) {
	// TODO
	if (l == NULL) {
		return;
	} 
	Node curr = l->head;
	Node prev = NULL; // acting as the last node initallhy
	// loop through find the last node
	while (curr != NULL) {
		Node temp = curr;
		curr = curr->next;
		temp->next = prev;
		// setting the next node for the next loop
		prev = temp;
	}
	l->head = prev;
}

