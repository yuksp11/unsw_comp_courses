
#include "list.h"

// Your task is to write a function, listDeleteLargest, 
// that deletes the largest value from a given list and 
// returns the value that was deleted. If the largest value 
// occurs multiple times in the list, delete only the first
// instance. You should not change the values in any nodes 
// or create any new nodes. Your program must not have any 
// memory leaks. You can assume that the given list is not empty.

int listDeleteLargest(List l) {
	int largest = l->head->value;
	Node curr;
	for (curr = l->head; curr->next != NULL; curr = curr->next) {
		if (curr->next->value > largest) {
			largest = curr->next->value;
		}
	}
	// if the largest is at the head
	if (largest == l->head->value) {
		Node temp = l->head;
		l->head = l->head->next;
		free(temp);
	// if the largest is anywhere in between
	} else {
		Node toDelete;
		for (curr = l->head; curr->next != NULL; curr = curr->next) {
			if (curr->next->value == largest) {
				toDelete = curr->next;
				curr->next = toDelete->next;
				free(toDelete);
				break;
			}
		}
	}
		
	
	return (largest);
}