
#include <stdlib.h>

#include "tree.h"

// Your task is to write a function, TreeSumOdds, 
// that returns the sum of all of the odd values in the 
// given tree.

int TreeSumOdds(Tree t) {
	if (t == NULL) {
		return 0;
	// checking if the root node is odd
	} else if (t->value % 2 != 0) {
		return t->value + TreeSumOdds(t->left) + TreeSumOdds(t->right);
	} else {
		return TreeSumOdds(t->left) + TreeSumOdds(t->right);
	}
}

