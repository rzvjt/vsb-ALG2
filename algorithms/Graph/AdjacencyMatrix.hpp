#pragma once
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <vector>
#include "Graph.hpp"

namespace alg {

// Square matrix of edge weights, matrix[from][to]. Backed by std::vector, so copying,
// moving and self-assignment are all handled by the compiler-generated members.
class AdjacencyMatrix {
public:
	explicit AdjacencyMatrix(std::size_t size = 0, double fill = kInfinity)
		: m_size(size), m_data(size * size, fill) {}

	// Builds the matrix from rows, e.g. {{0, 1}, {kInfinity, 0}}. Throws if it is not square.
	AdjacencyMatrix(std::initializer_list<std::initializer_list<double>> rows)
		: AdjacencyMatrix(rows.size()) {
		std::size_t r = 0;
		for (const auto& row : rows) {
			if (row.size() != m_size) {
				throw std::invalid_argument("AdjacencyMatrix: rows must form a square matrix");
			}
			std::size_t c = 0;
			for (double value : row) {
				(*this)[r][c++] = value;
			}
			++r;
		}
	}

	double* operator[](std::size_t row) { return m_data.data() + row * m_size; }
	const double* operator[](std::size_t row) const { return m_data.data() + row * m_size; }

	std::size_t size() const { return m_size; }

	bool operator==(const AdjacencyMatrix& other) const {
		return m_size == other.m_size && m_data == other.m_data;
	}
	bool operator!=(const AdjacencyMatrix& other) const { return !(*this == other); }

private:
	std::size_t m_size;
	std::vector<double> m_data;
};

} // namespace alg
