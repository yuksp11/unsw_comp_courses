// COMP2521 22T2 Assignment 1

#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Set.h"

void testSetInsert(void);

void testSetSize(void);

void testSetContains(void);

void testSetShow(void);

void testSetUnion(void);

void testSetIntersection(void);

void testSetDifference(void);

void testSetEquals(void);

void testSetSubset(void);

void testSetFloor(void);

void testSetCeiling(void);

void testSetCursor(void);

int main(int argc, char *argv[]) {

	testSetInsert();
	
	testSetSize();
	
	testSetContains();
	
	testSetShow();
	
	testSetUnion();
	
	testSetIntersection();
	
	testSetDifference();
	
	testSetEquals();
	
	testSetSubset();
	
	testSetFloor();
	
	testSetCeiling();
	
	testSetCursor();

}

void testSetInsert(void) {
	// NOTE: SetInsert can't be tested on its own unless we have direct
	//       access to the internal representation of the ADT, so you
	//       may want to #include "SetStructs.h" and then access
	//       s->tree
	printf("entering first test function\n");
	Set s = SetNew();
	// printf("inserting 5 in set\n");
	SetInsert(s, 5);
	// printf("inserting 2 in set\n");
	SetInsert(s, 2);
	// printf("inserting 8 in set\n");
	SetInsert(s, 8);
	// printf("inserting 4 in set\n");
	SetInsert(s, 4);
	// printf("setsize value: %d\n", SetSize(s));
	assert(SetSize(s) == 4);

	SetFree(s);
	printf("leaving first test function\n");
}

void testSetSize(void) {
	Set s = SetNew();
	assert(SetSize(s) == 0);
	SetInsert(s, 5);
	SetInsert(s, 2);
	SetInsert(s, 8);
	SetInsert(s, 4);
	assert(SetSize(s) == 4);
	SetInsert(s, 7);
	SetInsert(s, 2);
	assert(SetSize(s) == 5);

	SetFree(s);
}


void testSetContains(void) {
	Set s = SetNew();
	SetInsert(s, 5);
	SetInsert(s, 2);
	SetInsert(s, 8);
	SetInsert(s, 4);
	assert(SetContains(s, 2));
	assert(SetContains(s, 4));
	assert(SetContains(s, 5));
	assert(SetContains(s, 8));
	assert(!SetContains(s, 3));

	SetFree(s);
}

void testSetShow(void) {
	// SetShow can't be tested with assert, since it prints to stdout.
	// Therefore, it must be manually checked.

	Set s = SetNew();
	
	SetInsert(s, 5);
	SetInsert(s, 2);
	SetInsert(s, 8);
	SetInsert(s, 4);
	printf("testSetShow:\n");
	SetShow(s);
	printf("\n");

	SetFree(s);
}


void testSetUnion(void) {
	Set a = SetNew();
	SetInsert(a, 5);
	SetInsert(a, 2);
	SetInsert(a, 8);
	SetInsert(a, 4);

	Set b = SetNew();
	SetInsert(b, 3);
	SetInsert(b, 8);
	SetInsert(b, 7);
	SetInsert(b, 5);

	Set c = SetUnion(a, b);
	assert(SetContains(c, 2));
	assert(SetContains(c, 3));
	assert(SetContains(c, 4));
	assert(SetContains(c, 5));
	assert(SetContains(c, 7));
	assert(SetContains(c, 8));
	printf("testSetUnion:\n");
	SetShow(c);
	printf("\n");
	assert(SetSize(c) == 6);

	SetFree(a);
	SetFree(b);
	SetFree(c);
}

void testSetIntersection(void) {
	Set a = SetNew();
	SetInsert(a, 5);
	SetInsert(a, 2);
	SetInsert(a, 8);
	SetInsert(a, 4);

	Set b = SetNew();
	SetInsert(b, 3);
	SetInsert(b, 8);
	SetInsert(b, 7);
	SetInsert(b, 5);

	Set c = SetIntersection(a, b);
	printf("printing after SetIntersection:");
	SetShow(c);
	printf("\n");
	assert(SetContains(c, 5));
	assert(SetContains(c, 8));
	assert(!SetContains(c, 2));
	assert(!SetContains(c, 3));
	assert(!SetContains(c, 4));
	assert(!SetContains(c, 7));
	assert(SetSize(c) == 2);

	SetFree(a);
	SetFree(b);
	SetFree(c);
}

void testSetDifference(void) {
	Set a = SetNew();
	SetInsert(a, 5);
	SetInsert(a, 2);
	SetInsert(a, 8);
	SetInsert(a, 4);

	Set b = SetNew();
	SetInsert(b, 3);
	SetInsert(b, 8);
	SetInsert(b, 7);
	SetInsert(b, 5);

	Set c = SetDifference(a, b);
	printf("printing after SetDifference:");
	SetShow(c);
	printf("\n");
	assert(SetContains(c, 2));
	assert(SetContains(c, 4));
	assert(!SetContains(c, 3));
	printf("SetSize: %d\n", SetSize(c));
	assert(!SetContains(c, 5));
	assert(!SetContains(c, 7));
	assert(!SetContains(c, 8));
	
	assert(SetSize(c) == 2);

	SetFree(a);
	SetFree(b);
	SetFree(c);
}


void testSetEquals(void) {
	Set a = SetNew();
	SetInsert(a, 4);
	SetInsert(a, 2);
	SetInsert(a, 7);
	SetInsert(a, 1);

	Set b = SetNew();
	SetInsert(b, 2);
	SetInsert(b, 4);
	SetInsert(b, 1);
	SetInsert(b, 7);

	Set c = SetNew();
	SetInsert(c, 6);
	SetInsert(c, 8);
	SetInsert(c, 9);
	SetInsert(c, 21);
	SetInsert(c, 27);
	

	// printf("Equals:\n");
	// assert(SetEquals(a, b));
	printf("NOT Equals:\n");
	assert(!SetEquals(a, c)); // difference is everything

	SetFree(a);
	SetFree(b);
	SetFree(c);
}

void testSetSubset(void) {
	Set a = SetNew();
	SetInsert(a, 5);
	SetInsert(a, 3);
	SetInsert(a, 6);

	Set b = SetNew();
	SetInsert(b, 3);
	SetInsert(b, 9);
	SetInsert(b, 5);
	SetInsert(b, 6);

	Set c = SetNew();
	SetInsert(c, 4);
	SetInsert(c, 6);
	SetInsert(c, 3);
	SetInsert(c, 7);
	printf("subset pass!\n");
	assert(SetSubset(a, b));
	assert(!SetSubset(a, c));

	SetFree(a);
	SetFree(b);
	SetFree(c);
}

void testSetFloor(void) {
	Set s = SetNew();
	
	SetInsert(s, 5);
	SetInsert(s, 2);
	SetInsert(s, 8);
	SetInsert(s, 4);
	
	printf("SetFloor(s, 5) is: %d", SetFloor(s, 5));
	printf("\n");
	assert(SetFloor(s, 5) == 5);

	printf("SetFloor(s, 1) is: %d", SetFloor(s, 1));
	printf("\n");
	assert(SetFloor(s, 1) == UNDEFINED);
	
	printf("SetFloor(s, 7) is: %d", SetFloor(s, 7));
	printf("\n");
	assert(SetFloor(s, 7) == 5);
	
	

	SetFree(s);
}

void testSetCeiling(void) {
	Set s = SetNew();
	SetInsert(s, 5);
	SetInsert(s, 2);
	SetInsert(s, 8);
	SetInsert(s, 4);

	printf("SetCeiling(s, 2) is: %d", SetCeiling(s, 2));
	printf("\n");
	assert(SetCeiling(s, 2) == 2);

	printf("SetCeiling(s, 6) is: %d", SetCeiling(s, 6));
	printf("\n");
	assert(SetCeiling(s, 6) == 8);

	printf("SetCeiling(s, 9) is: %d", SetCeiling(s, 9));
	printf("\n");
	assert(SetCeiling(s, 9) == UNDEFINED);

	SetFree(s);
}

void testSetCursor(void) {
	Set s = SetNew();
	SetInsert(s, 5);
	SetInsert(s, 2);
	SetInsert(s, 8);
	SetInsert(s, 4);
	
	SetCursor cur = SetCursorNew(s);
	printf("first: %d\n", SetCursorNext(cur));
	assert(SetCursorNext(cur) == 2);
	printf("second: %d\n", SetCursorNext(cur));
	assert(SetCursorNext(cur) == 4);
	printf("third: %d\n", SetCursorNext(cur));
	assert(SetCursorNext(cur) == 5);
	printf("forth: %d\n", SetCursorNext(cur));
	assert(SetCursorNext(cur) == 8);
	printf("empty: %d\n", SetCursorNext(cur));
	assert(SetCursorNext(cur) == UNDEFINED);
	
	SetFree(s);
	SetCursorFree(cur);
}


