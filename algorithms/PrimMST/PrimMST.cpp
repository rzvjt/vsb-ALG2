#include <vector>
#include "PrimMST.hpp"
#include "../PriorityQueue/IndexedPriorityQueue.hpp"

namespace alg {

EdgeList primMST(const AdjacencyList& graph) {
	const std::size_t n = graph.size();
	std::vector<bool> inTree(n, false);
	// parent[v] is the tree node at the other end of v's cheapest known connecting edge.
	std::vector<std::size_t> parent(n, 0);
	EdgeList forest;
	IndexedPriorityQueue<std::size_t, double> queue;

	for (std::size_t root = 0; root < n; ++root) {
		if (inTree[root]) continue;
		queue.push(root, 0.0);
		parent[root] = root;
		while (!queue.empty()) {
			auto [node, weight] = queue.pop();
			inTree[node] = true;
			if (node != root) forest.push_back({parent[node], node, weight});
			for (const Edge& edge : graph[node]) {
				if (!inTree[edge.to] && queue.pushIfBetter(edge.to, edge.weight)) {
					parent[edge.to] = node;
				}
			}
		}
	}
	return forest;
}

} // namespace alg
