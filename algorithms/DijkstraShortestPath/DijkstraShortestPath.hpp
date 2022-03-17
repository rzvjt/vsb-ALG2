#pragma once
#include <cstddef>
#include <vector>
#include "../Graph/Graph.hpp"

namespace alg {

// Single-source shortest paths for non-negative edge weights, O((V + E) log V).
// Returns the distance from source to every node; unreachable nodes get kInfinity.
// Throws std::out_of_range if source is not a node of the graph.
std::vector<double> dijkstraShortestPaths(const AdjacencyList& graph, std::size_t source);

} // namespace alg
