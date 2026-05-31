
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"
#include "Stack.h"

static bool doHasCycle(Graph g, Vertex v, Vertex prev, bool *visited);

// Your task is to write a function, hasCycle, 
// that determines whether or not the given graph contains
// a cycle. It should return true if the graph contains
// a cycle, and false otherwise.

bool hasCycle(Graph g) {
	// TODO
	int nV = GraphNumVertices(g);
	bool *visited = calloc(nV, sizeof(bool));
	// if any vertex is not visited to start off
	// but when visited, creates a cycle,
	// free the bool visited array and 
	// return true
	for (int v = 0; v < nV; v++) {
		if (!visited[v] && doHasCycle(g, v, v, visited)) {
			free(visited);
			return true;
		}
	}
	free(visited);
	return false;
}

// modifying DFS recursion to find cycles
// returns true if it contains a cycle and false otherwise
static bool doHasCycle(Graph g, Vertex v, Vertex prev, bool *visited) {
	int nV = GraphNumVertices(g);
	visited[v] = true; // setting the first vertex to be visited
	for (int w = 0; w < nV; w++) {
		// if the 2 vertices are adjacent
		if (GraphIsAdjacent(g, v, w)) {
			if (!visited[w]) {
				// if not visited, check if adding it to the
				// visited array creates a cycle
				if (doHasCycle(g, w, v, visited)) {
					return true;
				}
			// if landed on the same vertex again, cycle confirmed
			} else if (w != prev) {
				return true;
			}
		}
	}
	return false;
}