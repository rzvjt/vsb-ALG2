#pragma once
#include "../Graph/Graph.hpp"

namespace alg {

// Minimum spanning forest of an undirected graph (every edge stored in both directions),
// using an indexed priority queue, O((V + E) log V).
// Returns the chosen edges; a disconnected graph gets one tree per component.
EdgeList primMST(const AdjacencyList& graph);

} // namespace alg
