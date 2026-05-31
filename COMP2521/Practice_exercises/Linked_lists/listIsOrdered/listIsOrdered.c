
#include "list.h"

// Your task is to write a function, listIsOrdered, that 
// determines whether a linked list is sorted in either ascending
// or descending order. It should return true if the list is 
// sorted in ascending or descending order, and false otherwise. 
// Your function should not modify the list. An empty list is 
// considered to be sorted.

bool listIsOrdered(List l) {
	// TODO
	// empty list
	// check for ascending, if ascending is false
	// change it to false and check for descending 
	bool ascending;
	bool descending;
	if (l->head == NULL) {
		return true;
	} 

	Node curr;
	// checking if list is sorted in ascending order
	for (curr = l->head; curr->next != NULL; curr = curr->next) {
		// if ascending order, true
		if (curr->value <= curr->next->value) {
			ascending = true;
		} else { // if not, break and check descending 
			ascending = false;
			break;
		}
	}
	// checking for descending
	for (curr = l->head; curr->next != NULL; curr = curr->next) {
		// if descending order, true
		if (curr->value >= curr->next->value) {
			descending = true;
		} else { // if not, break and check descending 
			descending = false;
			break;
		}
	}

	// if either are true, return true
	if (ascending || descending) {
		return true;
	}
	return false;
}

