
#include "list.h"

static void listPrepend(List l, int val);
static bool inList(List l, int val);

// Your task is to write a function, listSetIntersection, 
// that takes two lists representing two sets and returns 
// a new list that represents the intersection of those 
// sets. For example, if the two lists are [4, 3, 1, 7, 6]
// and [3, 2, 5, 1, 6], you should return a list containing 
// the elements 1, 3, and 6. The result list does not have to 
// be ordered in any particular way. Since the input lists 
// represent sets, you can assume they do not contain any 
// duplicate elements. Your function must not modify the input lists.

List listSetIntersection(List s1, List s2) {
	// TODO
	List s3 = newList();
	Node curr; // while looping thru s1
	// looping thru both lists and checking for common elements
	for (curr = s1->head; curr != NULL; curr = curr->next) {
		// if both lists have that common element
		// if s2 contains that same element as s1
		if (inList(s2, curr->value)) {
			listPrepend(s3, curr->value);
		}
		
	}
	return s3;
}

// to create a new node to be inserted into the new list
// and assign its position in the list
static void listPrepend(List l, int val) {
	Node n = newNode(val);
	n->next = l->head;
	l->head = n;
}

// to check if a node with a certain value already exists in the list
// if it does, do not append that new node with its same value
// if it does not, append that new node which has a diff value
static bool inList(List l, int val) {
	for (Node curr = l->head; curr != NULL; curr = curr->next) {
		if (curr->value == val) {
			return true;
		}
	}
	return false;
}
