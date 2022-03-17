#include <cassert>
#include <cstdio>
#include <stdexcept>
#include "GraphDependency.hpp"

using namespace alg;
using Lists = std::vector<std::vector<std::size_t>>;

int main() {
	assert(transitiveDependents({}, 0).empty());

	// 0 -> 1 -> 2, 3 -> 2, and 4 has no edges.
	auto chain = transitiveDependents({{0, 1}, {1, 2}, {3, 2}}, 5);
	assert((chain == Lists{{0}, {0, 1}, {0, 1, 2, 3}, {3}, {4}}));

	// A cycle: every node depends on every other.
	auto cycle = transitiveDependents({{0, 1}, {1, 2}, {2, 0}}, 3);
	assert((cycle == Lists{{0, 1, 2}, {0, 1, 2}, {0, 1, 2}}));

	bool threw = false;
	try {
		transitiveDependents({{0, 7}}, 2);
	} catch (const std::out_of_range&) {
		threw = true;
	}
	assert(threw);
	std::puts("GraphDependency: ok");
}
