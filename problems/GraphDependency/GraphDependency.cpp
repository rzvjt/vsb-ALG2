#include <stdexcept>
#include "GraphDependency.hpp"

namespace alg {

std::vector<std::vector<std::size_t>> transitiveDependents(const std::vector<Dependency>& edges,
                                                           std::size_t nodeCount) {
	std::vector<std::vector<std::size_t>> dependsOn(nodeCount);
	for (const auto& edge : edges) {
		if (edge.from >= nodeCount || edge.to >= nodeCount) {
			throw std::out_of_range("transitiveDependents: edge endpoint is not a node of the graph");
		}
		dependsOn[edge.from].push_back(edge.to);
	}

	// Every node reachable from `start` gets `start` as a dependent. Starting in increasing
	// order keeps each result list sorted.
	std::vector<std::vector<std::size_t>> dependents(nodeCount);
	std::vector<bool> seen(nodeCount);
	std::vector<std::size_t> stack;
	for (std::size_t start = 0; start < nodeCount; ++start) {
		seen.assign(nodeCount, false);
		seen[start] = true;
		stack.push_back(start);
		while (!stack.empty()) {
			std::size_t node = stack.back();
			stack.pop_back();
			dependents[node].push_back(start);
			for (std::size_t next : dependsOn[node]) {
				if (!seen[next]) {
					seen[next] = true;
					stack.push_back(next);
				}
			}
		}
	}
	return dependents;
}

} // namespace alg
