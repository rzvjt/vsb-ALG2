#pragma once
#include <cstddef>
#include <string>
#include <vector>

namespace alg {

struct MatrixSize {
	std::size_t rows;
	std::size_t cols;
};

struct MatrixChainOrder {
	std::size_t multiplications; // scalar multiplications needed by the best order
	std::string parenthesization; // e.g. "((A0A1)A2)"; matrices are named A0, A1, ...
};

// Finds the cheapest way to parenthesize the product of a chain of matrices, O(n^3).
// Throws std::invalid_argument if neighbouring sizes do not match (cols of one != rows of the next).
MatrixChainOrder matrixChainOrder(const std::vector<MatrixSize>& matrices);

} // namespace alg
