#include <cassert>
#include <cstdio>
#include "FloydWarshallShortestPath.hpp"

using namespace alg;

int main() {
	const double X = kInfinity;
	AdjacencyMatrix graph{
		{0, 4, 1, X},
		{X, 0, X, 1},
		{X, 2, 0, 5},
		{X, X, X, 0},
	};
	AdjacencyMatrix expected{
		{0, 3, 1, 4},
		{X, 0, X, 1},
		{X, 2, 0, 3},
		{X, X, X, 0},
	};
	assert(floydWarshallShortestPaths(graph) == expected);

	// 1 -> 2 -> 1 is a negative cycle; 0 reaches it and 3 is reachable from it.
	AdjacencyMatrix cyclic{
		{0, 1, X, X},
		{X, 0, 1, X},
		{X, -3, 0, 1},
		{X, X, X, 0},
	};
	AdjacencyMatrix result = floydWarshallShortestPaths(cyclic);
	assert(result[0][3] == -X && result[1][1] == -X && result[0][0] == 0);
	assert(result[3][0] == X && result[3][3] == 0);

	assert(floydWarshallShortestPaths(AdjacencyMatrix(0)).size() == 0);
	std::puts("FloydWarshallShortestPath: ok");
}
