
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

static void reach(Graph g, int src, int *visited);

// Your task is to write a function, numReachable, 
// that returns the number of vertices that are reachable 
// from a source vertex in the given graph, including the 
// source vertex itself.

int numReachable(Graph g, int src) {
	// TODO
	int *visited = calloc(GraphNumVertices(g), sizeof(int));
	reach(g, src, visited);
	int counter = 0;
	// counter to find how mnay vertices were marked as
	// visited in the visited array
	for (int i = 0; i < GraphNumVertices(g); i++) {
		if (visited[i] != 0) {
			counter++;
		}
	}
	free(visited);
	return counter;
}

// Using DFS recursive method
// adding to the visited array, all the vertices that has been visited 
// from the current vertice
static void reach(Graph g, int src, int *visited) {
	visited[src] = 1;
	for (int w = 0; w < GraphNumVertices(g); w++) {
		if (GraphIsAdjacent(g, src, w) && !visited[w]) {
			reach(g, w, visited);
		}
	}
}
