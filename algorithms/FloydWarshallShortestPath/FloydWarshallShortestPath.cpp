#include <algorithm>
#include <cstddef>
#include "FloydWarshallShortestPath.hpp"

namespace alg {

AdjacencyMatrix floydWarshallShortestPaths(AdjacencyMatrix dist) {
	const std::size_t n = dist.size();
	for (std::size_t i = 0; i < n; ++i) {
		dist[i][i] = std::min(dist[i][i], 0.0);
	}
	// Updating in place is safe: row k and column k do not change during round k.
	for (std::size_t k = 0; k < n; ++k) {
		for (std::size_t i = 0; i < n; ++i) {
			for (std::size_t j = 0; j < n; ++j) {
				dist[i][j] = std::min(dist[i][j], dist[i][k] + dist[k][j]);
			}
		}
	}
	// Any pair that can reach a node on a negative cycle and get back out has no shortest path.
	for (std::size_t k = 0; k < n; ++k) {
		if (dist[k][k] >= 0) {
			continue;
		}
		for (std::size_t i = 0; i < n; ++i) {
			for (std::size_t j = 0; j < n; ++j) {
				if (dist[i][k] != kInfinity && dist[k][j] != kInfinity) {
					dist[i][j] = -kInfinity;
				}
			}
		}
	}
	return dist;
}

} // namespace alg
