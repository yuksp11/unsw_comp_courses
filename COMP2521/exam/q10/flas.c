
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "list.h"

// The function takes a list and returns a 
// pointer to the node at the start of the longest
// ascending sublist in the list.

List flas(List l) {
    // TODO
    if (l == NULL) {
        return NULL;
    }
    // maxlength storing
    int max = 1;
    // the length of the max ascending sublist while 
    // traversing
    int loopLenMax = 1;
    List maxNode;
    List prev = l;
    List temp =  prev;;
    List curr = l->next;

    while (curr->next != NULL) {
        
        if (curr->value > prev->value) {
            maxNode = temp; // store the pointer to the max node
            loopLenMax++;
        } else {
            temp = curr;
            if (max < loopLenMax) {
                max = loopLenMax;
            }
            loopLenMax = 1;
        }
        curr = curr->next;
        prev = prev->next;
    }
    if (max < loopLenMax) {
        max = loopLenMax;
    }
    
    return maxNode;
}

