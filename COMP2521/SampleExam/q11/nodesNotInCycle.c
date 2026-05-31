
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>

#include "Graph.h"

static int doHasCycle(Graph g, Vertex src, Vertex v, int *visited);

// Worst case time complexity of this solution: O(...)
void nodesNotInCycle(Graph g, int notInCycle[]) {
    // TODO
    int *visited = malloc(GraphNumVertices(g) * sizeof(int));
    assert(visited != NULL);

    for (Vertex v = 0; v < GraphNumVertices(g); v++) {
        // initialising visited array to -1 which is not visited
        for (int i = 0; i < GraphNumVertices(g); i++) {
            visited[i] = -1;
        }
        // checking if the same node creates a cycle back to itself
        if (doHasCycle(g, v, v, visited)) {
            notInCycle[v] = 0;
        } else {
            notInCycle[v] = 1;
        }
    }
    free(visited); // freeing the visited array
}

// modifying DFS recursion to find cycles
// returns true if it contains a cycle and false otherwise
static int doHasCycle(Graph g, Vertex src, Vertex v, int *visited) {
	int nV = GraphNumVertices(g);
	visited[v] = 1; // setting the first vertex to be visited
	for (int w = 0; w < nV; w++) {
		// if the 2 vertices are adjacent
		if (GraphIsAdjacent(g, v, w)) {
            // if the destination node lands back to the starting node
            // means threr is a cycle
			if (w == src) {
				return 1;
			}
            // if that node hasnt already been visited
            if (visited[w] == -1) {
                int cycleFound = doHasCycle(g, src, w, visited);
                // if a cycle has been found looping thru the none-visited nodes
                if (cycleFound == 1) {
                    return 1;
                }
            }
        }
    }
    return 0;
}