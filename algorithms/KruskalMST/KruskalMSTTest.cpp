#include <cassert>
#include <cstdio>
#include <stdexcept>
#include "KruskalMST.hpp"

using namespace alg;

static double totalWeight(const EdgeList& edges) {
	double sum = 0;
	for (const auto& e : edges) sum += e.weight;
	return sum;
}

int main() {
	EdgeList graph = {
		{0, 1, 4}, {0, 2, 3}, {1, 2, 1}, {1, 3, 2}, {2, 3, 4}, {3, 4, 2}, {4, 5, 6},
	};
	EdgeList mst = kruskalMST(graph, 6);
	assert(mst.size() == 5 && totalWeight(mst) == 14);

	// Two components: {0, 1} and {2, 3}, plus the isolated node 4.
	EdgeList forest = kruskalMST({{0, 1, 5}, {2, 3, 1}, {3, 2, 7}}, 5);
	assert(forest.size() == 2 && totalWeight(forest) == 6);

	assert(kruskalMST({}, 0).empty());

	bool threw = false;
	try {
		kruskalMST({{0, 9, 1}}, 3);
	} catch (const std::out_of_range&) {
		threw = true;
	}
	assert(threw);
	std::puts("KruskalMST: ok");
}
