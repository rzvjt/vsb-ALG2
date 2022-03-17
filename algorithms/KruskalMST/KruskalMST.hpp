#pragma once
#include <cstddef>
#include "../Graph/Graph.hpp"

namespace alg {

// Minimum spanning forest of an undirected graph with nodes 0..nodeCount-1, O(E log E).
// Returns the chosen edges; a disconnected graph gets one tree per component.
// Throws std::out_of_range if an edge refers to a node >= nodeCount.
EdgeList kruskalMST(EdgeList edges, std::size_t nodeCount);

} // namespace alg
