#pragma once
#include <cstddef>
#include <limits>
#include <vector>

namespace alg {

inline constexpr double kInfinity = std::numeric_limits<double>::infinity();

// Outgoing edge stored in an adjacency list: the target node and the edge weight.
struct Edge {
	std::size_t to;
	double weight;
};

// graph[v] holds the outgoing edges of node v. Undirected graphs store every edge in both directions.
using AdjacencyList = std::vector<std::vector<Edge>>;

// Edge with both endpoints, used where a graph is given as a plain list of edges.
struct WeightedEdge {
	std::size_t from;
	std::size_t to;
	double weight;
};

using EdgeList = std::vector<WeightedEdge>;

} // namespace alg
