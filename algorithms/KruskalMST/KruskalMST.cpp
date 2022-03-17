#include <algorithm>
#include <numeric>
#include <stdexcept>
#include <vector>
#include "KruskalMST.hpp"

namespace alg {
namespace {

// Disjoint set union with path compression and union by size.
class DisjointSets {
public:
	explicit DisjointSets(std::size_t size) : m_parent(size), m_size(size, 1) {
		std::iota(m_parent.begin(), m_parent.end(), 0);
	}

	std::size_t find(std::size_t x) {
		std::size_t root = x;
		while (m_parent[root] != root) root = m_parent[root];
		while (m_parent[x] != root) {
			std::size_t next = m_parent[x];
			m_parent[x] = root;
			x = next;
		}
		return root;
	}

	// Returns false if a and b were already in the same set.
	bool unite(std::size_t a, std::size_t b) {
		a = find(a);
		b = find(b);
		if (a == b) return false;
		if (m_size[a] < m_size[b]) std::swap(a, b);
		m_parent[b] = a;
		m_size[a] += m_size[b];
		return true;
	}

private:
	std::vector<std::size_t> m_parent;
	std::vector<std::size_t> m_size;
};

} // namespace

EdgeList kruskalMST(EdgeList edges, std::size_t nodeCount) {
	for (const auto& edge : edges) {
		if (edge.from >= nodeCount || edge.to >= nodeCount) {
			throw std::out_of_range("kruskalMST: edge endpoint is not a node of the graph");
		}
	}
	std::sort(edges.begin(), edges.end(),
		[](const WeightedEdge& a, const WeightedEdge& b) { return a.weight < b.weight; });
	EdgeList forest;
	DisjointSets sets(nodeCount);
	for (const auto& edge : edges) {
		if (forest.size() + 1 >= nodeCount) break; // a spanning tree has nodeCount - 1 edges
		if (sets.unite(edge.from, edge.to)) forest.push_back(edge);
	}
	return forest;
}

} // namespace alg
