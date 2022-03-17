#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <utility>
#include "AdjacencyMatrix.hpp"

using alg::AdjacencyMatrix;
using alg::kInfinity;

int main() {
	AdjacencyMatrix m{{0, 1}, {kInfinity, 0}};
	assert(m.size() == 2 && m[0][1] == 1 && m[1][0] == kInfinity);

	AdjacencyMatrix copy = m;
	copy[0][1] = 5;
	assert(m[0][1] == 1 && copy[0][1] == 5);

	AdjacencyMatrix& alias = m;
	m = alias;
	assert(m[0][1] == 1);

	AdjacencyMatrix moved = std::move(copy);
	assert(moved[0][1] == 5);

	assert(AdjacencyMatrix(3).size() == 3 && AdjacencyMatrix(3)[2][2] == kInfinity);

	bool threw = false;
	try {
		AdjacencyMatrix bad{{0, 1}, {0}};
	} catch (const std::invalid_argument&) {
		threw = true;
	}
	assert(threw);
	std::puts("Graph: ok");
}
