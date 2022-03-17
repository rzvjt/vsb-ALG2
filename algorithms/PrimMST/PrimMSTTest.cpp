#include <algorithm>
#include <cassert>
#include <cstdio>
#include <numeric>
#include <random>
#include <vector>
#include "PrimMST.hpp"

using namespace alg;

static double totalWeight(const EdgeList& edges) {
	double sum = 0;
	for (const auto& e : edges) sum += e.weight;
	return sum;
}

// Simple Kruskal with relabelling, as an independent reference.
static double referenceWeight(EdgeList edges, std::size_t n) {
	std::sort(edges.begin(), edges.end(), [](auto& a, auto& b) { return a.weight < b.weight; });
	std::vector<std::size_t> label(n);
	std::iota(label.begin(), label.end(), 0);
	double sum = 0;
	for (const auto& e : edges) {
		std::size_t a = label[e.from], b = label[e.to];
		if (a == b) continue;
		sum += e.weight;
		for (auto& l : label) if (l == b) l = a;
	}
	return sum;
}

static AdjacencyList toAdjacency(const EdgeList& edges, std::size_t n) {
	AdjacencyList graph(n);
	for (const auto& e : edges) {
		graph[e.from].push_back({e.to, e.weight});
		graph[e.to].push_back({e.from, e.weight});
	}
	return graph;
}

int main() {
	EdgeList edges = {
		{0, 1, 4}, {0, 2, 3}, {1, 2, 1}, {1, 3, 2}, {2, 3, 4}, {3, 4, 2}, {4, 5, 6},
	};
	EdgeList mst = primMST(toAdjacency(edges, 6));
	assert(mst.size() == 5 && totalWeight(mst) == 14);

	std::mt19937 rng(4);
	for (int trial = 0; trial < 100; ++trial) {
		std::size_t n = 1 + rng() % 25;
		EdgeList random;
		for (std::size_t e = 0; e < 2 * n; ++e)
			random.push_back({rng() % n, rng() % n, static_cast<double>(rng() % 50)});
		EdgeList forest = primMST(toAdjacency(random, n));
		assert(totalWeight(forest) == referenceWeight(random, n));
	}

	assert(primMST(AdjacencyList{}).empty());
	std::puts("PrimMST: ok");
}
