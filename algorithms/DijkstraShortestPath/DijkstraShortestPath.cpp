#include <stdexcept>
#include "DijkstraShortestPath.hpp"
#include "../PriorityQueue/IndexedPriorityQueue.hpp"

namespace alg {

std::vector<double> dijkstraShortestPaths(const AdjacencyList& graph, std::size_t source) {
	if (source >= graph.size()) {
		throw std::out_of_range("dijkstraShortestPaths: source is not a node of the graph");
	}
	std::vector<double> distance(graph.size(), kInfinity);
	std::vector<bool> finished(graph.size(), false);
	IndexedPriorityQueue<std::size_t, double> queue;
	queue.push(source, 0.0);
	while (!queue.empty()) {
		auto [node, dist] = queue.pop();
		distance[node] = dist;
		finished[node] = true;
		for (const Edge& edge : graph[node]) {
			if (!finished[edge.to]) {
				queue.pushIfBetter(edge.to, dist + edge.weight);
			}
		}
	}
	return distance;
}

} // namespace alg
