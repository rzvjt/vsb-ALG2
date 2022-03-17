#include <cassert>
#include <cstdio>
#include <stdexcept>
#include "MatrixChainMultiplication.hpp"

using namespace alg;

int main() {
	auto empty = matrixChainOrder({});
	assert(empty.multiplications == 0 && empty.parenthesization.empty());

	auto one = matrixChainOrder({{3, 4}});
	assert(one.multiplications == 0 && one.parenthesization == "A0");

	auto three = matrixChainOrder({{10, 30}, {30, 5}, {5, 60}});
	assert(three.multiplications == 4500 && three.parenthesization == "((A0A1)A2)");

	// Textbook example (CLRS 15.2): 30x35, 35x15, 15x5, 5x10, 10x20, 20x25.
	auto six = matrixChainOrder({{30, 35}, {35, 15}, {15, 5}, {5, 10}, {10, 20}, {20, 25}});
	assert(six.multiplications == 15125);
	assert(six.parenthesization == "((A0(A1A2))((A3A4)A5))");

	bool threw = false;
	try {
		matrixChainOrder({{2, 3}, {4, 5}});
	} catch (const std::invalid_argument&) {
		threw = true;
	}
	assert(threw);
	std::puts("MatrixChainMultiplication: ok");
}
