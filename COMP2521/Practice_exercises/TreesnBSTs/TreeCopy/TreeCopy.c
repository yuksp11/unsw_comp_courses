
#include "tree.h"

static Tree newTreeNode(int value);
// int TreeHeight(Tree t);
// Tree copyEntireTree(Tree t);

// Your task is to write a function, TreeCopy, 
// that copies a tree up to a given depth. If the 
// given depth is negative, you should return an empty 
// tree. If the given depth is greater than the height 
// of the tree, you should return a copy of the entire 
// tree. Do NOT modify the given tree.

Tree TreeCopy(Tree t, int depth) {
	// TODO
	// Tree treeCopy = newTreeNode(NULL);
	// If the given depth is negative,
	// you should return an empty tree.
	if (t == NULL || depth < 0) {
		return NULL;
	} 
	// make a new tree node to copy the nodes into
	Tree rootCopy = newTreeNode(t->value);
	// left of the new tree is going to be the same as 
	// that of the old tree's left but depth-- because
	// reaching the required depth by every step
	rootCopy->left = TreeCopy(t->left, depth - 1);
	rootCopy->right = TreeCopy(t->right, depth - 1);

	return rootCopy;

}

static Tree newTreeNode(int value) {
	Tree t = malloc(sizeof(*t));
	if (t == NULL) {
		fprintf(stderr, "Insufficient memory!\n");
		exit(EXIT_FAILURE);
	}
	t->value = value;
	t->left = NULL;
	t->right = NULL;
	return t;
}


// int TreeHeight(Tree t) {
//     if (t == NULL) {
//         return -1;
//     } else {
//         // finding the longest left side path
//         int lh = TreeHeight(t->left);
//         // longest right side path
//         int rh = TreeHeight(t->right);
//         return 1 + ((lh > rh) ? lh : rh);
//     }
// }


// Tree copyEntireTree(Tree t) {
// 	if (t == NULL) {
// 		return NULL;
// 	}
// 	Tree rootCopy = newTreeNode(t->value);
// 	rootCopy->left = copyEntireTree(rootCopy->left);
// 	rootCopy->right = copyEntireTree(rootCopy->right);

// 	return rootCopy;
// }

