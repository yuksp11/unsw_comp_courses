
#include <stdio.h>

#include "BSTree.h"

// Your task is to write a function, BSTreePostfix, 
// that prints out the values of the given BST in postfix 
// order. The values should be printed out space-separated 
// on a single line. POSTORDER.

void BSTreePostfix(BSTree t) {
	// TODO
	// if tree is empty
	if (t == NULL) {
		return;
	} 
	BSTreePostfix(t->left);
	BSTreePostfix(t->right);
	printf("%d ", t->value);

}

