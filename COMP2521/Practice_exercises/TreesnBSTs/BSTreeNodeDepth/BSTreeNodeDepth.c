
#include <stdlib.h>

#include "BSTree.h"

// Your task is to write a function, BSTreeNodeDepth, 
// that returns the depth of the node containing the 
// given key in the tree if it exists, or -1 otherwise.

int BSTreeNodeDepth(BSTree t, int key) {
	// tree empty
	if (t == NULL) {
		return -1;
	// if the node(initially root) is the node with the key
	// we are looking for
	} else if (t->value == key) {
		return 0;
	// key val is smaller than root so traverse left subtree
	} else if (key < t->value) {
		int ndl = BSTreeNodeDepth(t->left, key);
		// if there exists no node with that key 
		// in the left subtree, returns -1
		if (ndl == -1) {
			return -1;
		} 
		// if the key exists, add the root depth + depth traversed
		// to get to that node with the same key
		return ndl + 1;
	// traversing right subtree
	} else {
		int ndr =BSTreeNodeDepth(t->right, key);
		// if there exists no node with that key 
		// in the right subtree, returns -1
		if (ndr == -1) {
			return -1;
		}
		return ndr + 1;
	}
}

