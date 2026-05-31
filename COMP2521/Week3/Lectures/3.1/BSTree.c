// This file contains the ADT implementation, that's how it is built
// Hidden away from the user
#include <stdlib.h>
#include <stdio.h>

#include "BSTree.h"

typedef struct Node {
    int data;
    Tree left;
    Tree right;
   // Tree left, right; 
} Node;          

// declaring extra functions made
void TreePrintR(Tree t, int depth);
        
Tree TreeCreate(Item it) {
    Tree root = malloc(sizeof(struct Node));
    // initialise the values in the tree
    root->data = it;
    root->left = NULL;
    root->left = NULL;
    return root;
}
void TreeDestroy(Tree t) {
    // Postoder is useful in deleting a tree: want to have totally 
    // explored all the subtrees before deleting the node. 
    // once freed cannot be used anymore.
    


    r
}
Tree TreeInsert(Tree t, Item it) {
    /*
    if Tree is empty:
        return new root node containing item
    else if item < Tree's node value:
        Tree's left child = TreeInsert(Tree's left child, item)
    else if item > Tree's node value:
        Tree's right child = TreeInsert(Tree's right child, item)
    else:
        return Tree (avoid duplicates)
    */
    if (t == NULL) {
    return TreeCreate(it);
    } else if (it < t->data ) {
        t->left = TreeInsert(t->left, it);
    } else if (it > t->data) {
        t->right = TreeInsert(t->right, it);
    }
    return t;
}
void TreePrint(Tree t) {
    /*
    // Preorder: Visit root, then left subtree, then right subtree

    //this is to print out and check if NULL occurs (for debugging purposes)
    // 'nil' means NULL
    // printf("Tree node data: %p\n", t);
    if (t != NULL) {
        printf("%d\n", t->data);
        // since left is called first, explores the left first
        // starts unwinding once reached the extreme bottom left
        TreePrint(t->left);
        TreePrint(t->right);
    }
    */
    TreePrintR(t, 0);
    
}

// display Tree sideways
void TreePrintR(Tree t, int depth) {
    if (t != NULL) {
        TreePrintR(t->left, depth + 1);
        // if no depth, print no TABS
        // if there is depth, print depth number of TABS
        for (int i = 0; i < depth; i++) {
            printf("\t");
        }
        printf("%d\n", t->data);
        // because its recursive, have to keep passing depths increments
        
        TreePrintR(t->right, depth + 1);
    }
}
