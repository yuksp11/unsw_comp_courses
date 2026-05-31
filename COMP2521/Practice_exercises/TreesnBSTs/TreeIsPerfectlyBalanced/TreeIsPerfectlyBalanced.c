
#include <stdlib.h>

#include "tree.h"

static int TreeSize(Tree t);

// Your task is to write a function, TreeIsPerfectlyBalanced, 
// that determines whether a given tree is perfectly balanced. 
// A tree is perfectly balanced if, for every node, the difference
// in size (i.e., number of nodes) between its left and right 
// subtrees does not exceed 1. The function should return true if 
// the tree is perfectly balanced, and false otherwise.

bool TreeIsPerfectlyBalanced(Tree t) {
	// TODO
	// tree empty
	if (t == NULL) {
		return true;
	} 
	// number of nodes in the left subtree
	int leftSize = TreeSize(t->left);
	// number of nodes in the right subtree
	int rightSize = TreeSize(t->right);

	// if it is perfectly height balanced for now
	if (abs(leftSize - rightSize) <= 1) {
	
		return TreeIsPerfectlyBalanced(t->left) &&
		       TreeIsPerfectlyBalanced(t->right);
	// if not height balanced because exceeds 1, immediately return false
	} else {
		return false;
	}
}


// function to find the number of nodes in a tree
static int TreeSize(Tree t) {
	if (t == NULL) {
		return 0;
	} else {
		return 1 + TreeSize(t->left) + TreeSize(t->right);
	}
}

