#include <cassert>
#include <cstdio>
#include <random>
#include <stdexcept>
#include <vector>
#include "DijkstraShortestPath.hpp"

using namespace alg;

// Bellman-Ford as a slow but simple reference.
static std::vector<double> reference(const AdjacencyList& graph, std::size_t source) {
	std::vector<double> dist(graph.size(), kInfinity);
	dist[source] = 0;
	for (std::size_t round = 0; round < graph.size(); ++round)
		for (std::size_t v = 0; v < graph.size(); ++v)
			for (const Edge& e : graph[v])
				if (dist[v] + e.weight < dist[e.to]) dist[e.to] = dist[v] + e.weight;
	return dist;
}

int main() {
	AdjacencyList small = {
		{{1, 4}, {2, 1}},
		{{3, 1}},
		{{1, 2}, {3, 5}},
		{},
		{{0, 1}}, // node 4 is unreachable from 0
	};
	assert((dijkstraShortestPaths(small, 0) == std::vector<double>{0, 3, 1, 4, kInfinity}));

	std::mt19937 rng(3);
	for (int trial = 0; trial < 50; ++trial) {
		std::size_t n = 1 + rng() % 30;
		AdjacencyList graph(n);
		for (std::size_t e = 0; e < 3 * n; ++e)
			graph[rng() % n].push_back({rng() % n, static_cast<double>(rng() % 20)});
		std::size_t source = rng() % n;
		assert(dijkstraShortestPaths(graph, source) == reference(graph, source));
	}

	bool threw = false;
	try {
		dijkstraShortestPaths(AdjacencyList{}, 0);
	} catch (const std::out_of_range&) {
		threw = true;
	}
	assert(threw);
	std::puts("DijkstraShortestPath: ok");
}
