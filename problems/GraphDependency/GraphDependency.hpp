#pragma once
#include <cstddef>
#include <vector>

namespace alg {

// Directed edge: `from` depends on `to` (for example, file `from` includes file `to`).
struct Dependency {
	std::size_t from;
	std::size_t to;
};

// For each node v of a graph with nodes 0..nodeCount-1, every node that depends on v directly
// or indirectly, including v itself, in increasing order. One DFS per node, O(V * (V + E)).
// Throws std::out_of_range if an edge refers to a node >= nodeCount.
std::vector<std::vector<std::size_t>> transitiveDependents(const std::vector<Dependency>& edges,
                                                           std::size_t nodeCount);

} // namespace alg
