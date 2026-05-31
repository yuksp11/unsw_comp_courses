
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "list.h"

// static void listAppend(List l, int val);
// static int listLength(List l);

// Worst case time complexity of this solution: O(...)
// List zipList(List l1, int x, List l2, int y) {
//     // TODO

//     List newList = ListNew();
//     // The function returns an empty list if both x and y are zero.
//     if (x == 0 && y == 0) {
//         return newList;
//     // only deal with l1
//     } else if (x != 0 && y == 0) {
//         ListFree(newList);
//         return l1;
//     // only deal with l2
//     } else if (x == 0 && y != 0) {
//         ListFree(newList);
//         return l2;
//     // merge the 2 lists together in the x and y proportions
//     } else {
//         int length1 = listLength(l1);
//         printf("length1: %d\n", length1);
//         int length2 = listLength(l2);
//         printf("length2: %d\n", length2);
//         int lengthCounter1 = 0;
//         int lengthCounter2 = 0;
//         Node curr1 = l1->first;
//         Node curr2 = l2->first;
//         bool l1Done = false;
//         bool l2Done = false;

//         while (l1Done == false || l2Done == false) {
//             if (l1Done == true && l2Done == true) {
//                 return newList;
//             }
//             int counter1 = 0;
//             int counter2 = 0;
            
//             if (l1Done == false) {
//                 if (length1 - lengthCounter1 >= x) {
//                     printf("IF length1 - lengthCounter1: %d\n", length1 - lengthCounter1);
//                     while (counter1 < x) {
//                         printf("entering\n");
//                         printf("Adding: %d\n", curr1->value);
//                         listAppend(newList, curr1->value);
//                         curr1 = curr1->next;
//                         counter1++;
//                         lengthCounter1++;
//                     }
//                     printf("list print: ");
//                     ListShow(newList);
//                 } else { 
//                     printf("ELSE length1 - lengthCounter1: %d\n", length1 - lengthCounter1);
//                     while (curr1 != NULL) {
//                         printf("Entering final while loop for dumping l1\n");
//                         printf("Adding: %d\n", curr1->value);
//                         listAppend(newList, curr1->value);
//                         curr1 = curr1->next;
//                         lengthCounter1++;
//                         l1Done = true;
//                         break;
//                     }
//                     printf("list print: ");
//                     ListShow(newList);
//                     printf("ELSE length1 - lengthCounter1: %d\n", length1 - lengthCounter1);
//                 }
//                 printf("exit l1\n");
//             }
//             if (l2Done == false) {
//                 if (length2 - lengthCounter2 >= y) {
//                     printf("IF length2 - lengthCounter2: %d\n", length2 - lengthCounter2);
//                     while (counter2 < y) {
//                         printf("Adding: %d\n", curr2->value);
//                         listAppend(newList, curr2->value);
//                         curr2 = curr2->next;
//                         counter2++;
//                         lengthCounter2++;
//                     }
//                     printf("list print: ");
//                     ListShow(newList);
//                 } else { 
//                     printf("ELSE length2 - lengthCounter2: %d\n", length2 - lengthCounter2);
//                     while (curr2->next != NULL) {
//                         listAppend(newList, curr2->value);
//                         curr2 = curr2->next;
//                         lengthCounter2++;
//                         l2Done = true;
//                         break;
//                     }
//                     printf("list print: ");
//                     ListShow(newList);
//                     printf("ELSE length2 - lengthCounter2: %d\n", length2 - lengthCounter2);
//                 }
//             }
//         }
//         return newList;
//     }
// }

// // to create a new node to be inserted into the new list
// // and assign its position in the list
// static void listAppend(List l, int val) {
// 	Node n = newNode(val);
//     // empty
//     if (l->first == NULL) {
// 	    l->first = n;
//         l->last = n;
//     // more than 1 node
//     } else {
//         l->last->next = n; 
// 	    l->last = n;
//     } 
// }

// // find the length of a whole list
// static int listLength(List l) {
//     Node curr = l->first;
//     int length = 0;
//     while (curr != NULL) {
//         length++;
//         curr = curr->next;
//     }
//     return length;
// }

static void listAppend(List l, int val);

// Worst case time complexity of this solution: O(n + m)
List zipList(List l1, int x, List l2, int y) {
    List l = ListNew();

    Node curr1 = l1->first;
    Node curr2 = l2->first;
    while (curr1 != NULL && curr2 != NULL && x > 0 && y > 0) {
        int count1 = 0;
        // allowing the max number of numbers to be appending is x
        while (curr1 != NULL && count1 < x) {
            listAppend(l, curr1->value);
            curr1 = curr1->next;
            count1++;
        }

        int count2 = 0;
        while (curr2 != NULL && count2 < y) {
            listAppend(l, curr2->value);
            curr2 = curr2->next;
            count2++;
        }
    }
    // if only only l1 is to be appended
    while (curr1 != NULL && x > 0) {
        listAppend(l, curr1->value);
        curr1 = curr1->next;
    }
    // if only only l2 is to be appended
    while (curr2 != NULL && y > 0) {
        listAppend(l, curr2->value);
        curr2 = curr2->next;
    }

    return l;
}

static void listAppend(List l, int val) {
    Node n = newNode(val);
    if (l->first == NULL) {
        l->first = n;
        l->last = n;
    } else {
        l->last->next = n;
        l->last = n;
    }
}


