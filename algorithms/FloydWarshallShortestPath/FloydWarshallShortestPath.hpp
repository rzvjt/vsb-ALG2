#pragma once
#include "../Graph/AdjacencyMatrix.hpp"

namespace alg {

// All-pairs shortest paths, O(V^3). weights[i][j] is the edge weight from i to j
// (kInfinity when there is no edge). Returns the distance matrix; pairs whose path
// can pass through a negative cycle get -kInfinity.
AdjacencyMatrix floydWarshallShortestPaths(AdjacencyMatrix weights);

} // namespace alg
