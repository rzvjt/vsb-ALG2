#include <limits>
#include <stdexcept>
#include "MatrixChainMultiplication.hpp"

namespace alg {
namespace {

using Table = std::vector<std::vector<std::size_t>>;

void writeOrder(const Table& split, std::size_t first, std::size_t last, std::string& out) {
	if (first == last) {
		out += 'A' + std::to_string(first);
		return;
	}
	out += '(';
	writeOrder(split, first, split[first][last], out);
	writeOrder(split, split[first][last] + 1, last, out);
	out += ')';
}

} // namespace

MatrixChainOrder matrixChainOrder(const std::vector<MatrixSize>& matrices) {
	const std::size_t n = matrices.size();
	for (std::size_t i = 1; i < n; ++i) {
		if (matrices[i - 1].cols != matrices[i].rows) {
			throw std::invalid_argument("matrixChainOrder: matrix sizes do not chain");
		}
	}
	if (n == 0) {
		return {0, ""};
	}

	// cost[i][j]: cheapest product of matrices i..j; split[i][j]: where that product splits.
	Table cost(n, std::vector<std::size_t>(n, 0));
	Table split(n, std::vector<std::size_t>(n, 0));
	for (std::size_t length = 2; length <= n; ++length) {
		for (std::size_t i = 0; i + length <= n; ++i) {
			std::size_t j = i + length - 1;
			cost[i][j] = std::numeric_limits<std::size_t>::max();
			for (std::size_t k = i; k < j; ++k) {
				std::size_t c = cost[i][k] + cost[k + 1][j] +
				                matrices[i].rows * matrices[k].cols * matrices[j].cols;
				if (c < cost[i][j]) {
					cost[i][j] = c;
					split[i][j] = k;
				}
			}
		}
	}

	MatrixChainOrder result{cost[0][n - 1], ""};
	writeOrder(split, 0, n - 1, result.parenthesization);
	return result;
}

} // namespace alg
