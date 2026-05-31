
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

static void findDFS(Graph g, int v, int *visited);

// Your task is to write a function, depthFirstSearch, 
// that performs a depth first search on a graph starting 
// at the given vertex. It should print out the vertices as
// they are visited. If a vertex has multiple neighbours, 
// visit the neighbour with the smallest vertex number first.

// Hint: You are not provided with a stack ADT, so you must use recursion.

void depthFirstSearch(Graph g, int src) {
	// TODO
	// initialising the visited array to all zeros
	// purpose of this array is so that no vertices get visited twice
	int *visited = calloc(GraphNumVertices(g), sizeof(int));
	findDFS(g, src, visited);
	free(visited); // freeing the visited array
	
}

// recursive function to find the DFS path and print it out
// keeps track of visited vertices by using the visited array
static void findDFS(Graph g, int v, int *visited) {
	printf("%d ", v); // starting at the src vertex value
	visited[v] = 1; // setting the starting vertex of value v to be visited
	// looping thru the rest of the vertices in the graph
	for (int w = 0; w < GraphNumVertices(g); w++) {
		// if that vertice w is adj to vertice v to start off && not visited yet
		if (GraphIsAdjacent(g, v, w) && !visited[w]) {
			// visit it and loop thru the rest going deeper
			findDFS(g, w, visited);
		}
	}
}
