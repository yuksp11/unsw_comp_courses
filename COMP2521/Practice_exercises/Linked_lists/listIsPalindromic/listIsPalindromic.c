
#include "list.h"

// Your task is to write a function, listIsPalindromic, 
// that determines whether the sequence of values in a 
// given doubly linked list is palindromic. A sequence 
// of values is palindromic if it reads the same backwards 
// as forwards. For example, the sequence [1, 2, 3, 2, 1] is 
// palindromic, whereas the sequence [1, 2, 3, 4] is not. The 
// function should return true if the sequence of values in 
// the linked list is palindromic, and false otherwise. Your 
// function should not modify the list.

bool listIsPalindromic(List l) {
	
	// 2 pointes to nodes; one pointing to the first, other to the last
	Node curr1 = l->first;
	Node curr2 = l->last;

	while (curr1 != NULL) {	
		// if they are not equal, not palindromic
		if (curr1->value != curr2->value) {
			return false;
		}
		curr1 = curr1->next; // looping from first to last
		curr2 = curr2->prev; // looping backwards from last to first
	}
	return true;
}
