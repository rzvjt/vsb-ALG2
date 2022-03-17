#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

namespace alg {

// B-tree where every node has at most Order children (Order - 1 keys) and every node except
// the root has at least ceil(Order / 2) children. Children are owned through unique_ptr, so the
// tree frees itself; copying deep-copies, moving transfers the nodes.
//
// References returned by operator[] are invalidated by later insertions and erasures,
// because entries move between nodes when they split or merge.
template <typename Key, typename Value, std::size_t Order = 4, typename Compare = std::less<Key>>
class BTree {
	static_assert(Order >= 3, "a B-tree node needs room for at least 3 children");
	static constexpr std::size_t kMaxKeys = Order - 1;
	static constexpr std::size_t kMinKeys = (Order + 1) / 2 - 1;

	using Entry = std::pair<Key, Value>;
	struct Node {
		std::vector<Entry> entries;
		std::vector<std::unique_ptr<Node>> children; // empty in leaves, entries.size() + 1 otherwise
		bool isLeaf() const { return children.empty(); }
	};
	struct Split {
		Entry median;
		std::unique_ptr<Node> right;
	};

public:
	BTree() = default;
	explicit BTree(Compare compare) : m_compare(std::move(compare)) {}

	BTree(std::initializer_list<Entry> entries) {
		for (const auto& [key, value] : entries) {
			(*this)[key] = value;
		}
	}

	BTree(const BTree& other) : m_root(clone(other.m_root.get())), m_size(other.m_size), m_compare(other.m_compare) {}
	BTree(BTree&&) noexcept = default;
	BTree& operator=(BTree other) noexcept { // copy-and-swap handles both copy and move
		std::swap(m_root, other.m_root);
		std::swap(m_size, other.m_size);
		std::swap(m_compare, other.m_compare);
		return *this;
	}
	~BTree() = default;

	// Returns the value for key, inserting a default-constructed one if it is missing.
	Value& operator[](const Key& key) {
		if (Value* found = findValue(key)) return *found;
		if (!m_root) {
			m_root = std::make_unique<Node>();
		}
		if (std::optional<Split> split = insert(*m_root, key)) {
			auto root = std::make_unique<Node>();
			root->entries.push_back(std::move(split->median));
			root->children.push_back(std::move(m_root));
			root->children.push_back(std::move(split->right));
			m_root = std::move(root);
		}
		++m_size;
		return *findValue(key); // the new entry may have moved during splitting
	}

	// Removes key if present; returns whether it was.
	bool erase(const Key& key) {
		if (!m_root || !erase(*m_root, key)) return false;
		--m_size;
		if (m_root->entries.empty()) {
			// The root lost its last key: the tree shrinks by one level (or becomes empty).
			m_root = m_root->isLeaf() ? nullptr : std::move(m_root->children.front());
		}
		return true;
	}

	bool contains(const Key& key) const { return const_cast<BTree*>(this)->findValue(key) != nullptr; }
	std::size_t size() const { return m_size; }
	bool empty() const { return m_size == 0; }

	// Calls visit(key, value) for every entry in key order.
	template <typename Visitor>
	void forEach(Visitor visit) const {
		forEach(m_root.get(), visit);
	}

	// Checks every structural invariant: key order, entry counts per node, child counts,
	// all leaves at the same depth, and the element count. Meant for tests.
	bool isValid() const {
		if (!m_root) return m_size == 0;
		std::size_t count = 0, leafDepth = 0;
		return checkNode(*m_root, nullptr, nullptr, 0, leafDepth, count) && count == m_size;
	}

private:
	std::size_t lowerBound(const Node& node, const Key& key) const {
		auto it = std::lower_bound(node.entries.begin(), node.entries.end(), key,
			[this](const Entry& entry, const Key& k) { return m_compare(entry.first, k); });
		return static_cast<std::size_t>(it - node.entries.begin());
	}

	bool matches(const Node& node, std::size_t index, const Key& key) const {
		return index < node.entries.size() && !m_compare(key, node.entries[index].first);
	}

	Value* findValue(const Key& key) {
		Node* node = m_root.get();
		while (node) {
			std::size_t i = lowerBound(*node, key);
			if (matches(*node, i, key)) return &node->entries[i].second;
			node = node->isLeaf() ? nullptr : node->children[i].get();
		}
		return nullptr;
	}

	// Inserts key (known to be absent) below node. Returns the median and new right sibling
	// if node overflowed and had to split.
	std::optional<Split> insert(Node& node, const Key& key) {
		std::size_t i = lowerBound(node, key);
		if (node.isLeaf()) {
			node.entries.insert(node.entries.begin() + i, Entry(key, Value()));
		} else {
			std::optional<Split> split = insert(*node.children[i], key);
			if (!split) return std::nullopt;
			node.entries.insert(node.entries.begin() + i, std::move(split->median));
			node.children.insert(node.children.begin() + i + 1, std::move(split->right));
		}
		if (node.entries.size() <= kMaxKeys) return std::nullopt;

		std::size_t mid = node.entries.size() / 2;
		auto right = std::make_unique<Node>();
		right->entries.assign(std::make_move_iterator(node.entries.begin() + mid + 1),
		                      std::make_move_iterator(node.entries.end()));
		if (!node.isLeaf()) {
			right->children.assign(std::make_move_iterator(node.children.begin() + mid + 1),
			                       std::make_move_iterator(node.children.end()));
			node.children.erase(node.children.begin() + mid + 1, node.children.end());
		}
		Split split{std::move(node.entries[mid]), std::move(right)};
		node.entries.erase(node.entries.begin() + mid, node.entries.end());
		return split;
	}

	bool erase(Node& node, const Key& key) {
		std::size_t i = lowerBound(node, key);
		bool found = matches(node, i, key);
		if (node.isLeaf()) {
			if (found) node.entries.erase(node.entries.begin() + i);
			return found;
		}
		if (found) {
			// Replace the key with its in-order predecessor, the largest entry of the left subtree.
			node.entries[i] = popLargest(*node.children[i]);
		} else if (!erase(*node.children[i], key)) {
			return false;
		}
		fixUnderflow(node, i);
		return true;
	}

	Entry popLargest(Node& node) {
		if (node.isLeaf()) {
			Entry largest = std::move(node.entries.back());
			node.entries.pop_back();
			return largest;
		}
		std::size_t last = node.children.size() - 1;
		Entry largest = popLargest(*node.children[last]);
		fixUnderflow(node, last);
		return largest;
	}

	// If parent's child i has too few entries, borrow one from a sibling or merge with it.
	void fixUnderflow(Node& parent, std::size_t i) {
		Node& child = *parent.children[i];
		if (child.entries.size() >= kMinKeys) return;

		if (i > 0 && parent.children[i - 1]->entries.size() > kMinKeys) {
			Node& left = *parent.children[i - 1];
			child.entries.insert(child.entries.begin(), std::move(parent.entries[i - 1]));
			parent.entries[i - 1] = std::move(left.entries.back());
			left.entries.pop_back();
			if (!left.isLeaf()) {
				child.children.insert(child.children.begin(), std::move(left.children.back()));
				left.children.pop_back();
			}
		} else if (i + 1 < parent.children.size() && parent.children[i + 1]->entries.size() > kMinKeys) {
			Node& right = *parent.children[i + 1];
			child.entries.push_back(std::move(parent.entries[i]));
			parent.entries[i] = std::move(right.entries.front());
			right.entries.erase(right.entries.begin());
			if (!right.isLeaf()) {
				child.children.push_back(std::move(right.children.front()));
				right.children.erase(right.children.begin());
			}
		} else {
			merge(parent, i > 0 ? i - 1 : i);
		}
	}

	// Merges child i + 1 and the separating entry into child i.
	static void merge(Node& parent, std::size_t i) {
		Node& left = *parent.children[i];
		Node& right = *parent.children[i + 1];
		left.entries.push_back(std::move(parent.entries[i]));
		std::move(right.entries.begin(), right.entries.end(), std::back_inserter(left.entries));
		std::move(right.children.begin(), right.children.end(), std::back_inserter(left.children));
		parent.entries.erase(parent.entries.begin() + i);
		parent.children.erase(parent.children.begin() + i + 1);
	}

	static std::unique_ptr<Node> clone(const Node* source) {
		if (!source) return nullptr;
		auto node = std::make_unique<Node>();
		node->entries = source->entries;
		for (const auto& child : source->children) {
			node->children.push_back(clone(child.get()));
		}
		return node;
	}

	template <typename Visitor>
	static void forEach(const Node* node, Visitor& visit) {
		if (!node) return;
		for (std::size_t i = 0; i < node->entries.size(); ++i) {
			if (!node->isLeaf()) forEach(node->children[i].get(), visit);
			visit(node->entries[i].first, node->entries[i].second);
		}
		if (!node->isLeaf()) forEach(node->children.back().get(), visit);
	}

	bool checkNode(const Node& node, const Key* low, const Key* high, std::size_t depth,
	               std::size_t& leafDepth, std::size_t& count) const {
		std::size_t keys = node.entries.size();
		if (keys > kMaxKeys || keys == 0 || (&node != m_root.get() && keys < kMinKeys)) return false;
		for (std::size_t i = 0; i < keys; ++i) {
			const Key& key = node.entries[i].first;
			if ((low && !m_compare(*low, key)) || (high && !m_compare(key, *high))) return false;
			if (i > 0 && !m_compare(node.entries[i - 1].first, key)) return false;
		}
		count += keys;
		if (node.isLeaf()) {
			if (leafDepth == 0) leafDepth = depth + 1;
			return leafDepth == depth + 1;
		}
		if (node.children.size() != keys + 1) return false;
		for (std::size_t i = 0; i <= keys; ++i) {
			const Key* childLow = i > 0 ? &node.entries[i - 1].first : low;
			const Key* childHigh = i < keys ? &node.entries[i].first : high;
			if (!node.children[i] || !checkNode(*node.children[i], childLow, childHigh, depth + 1, leafDepth, count)) {
				return false;
			}
		}
		return true;
	}

	std::unique_ptr<Node> m_root;
	std::size_t m_size = 0;
	Compare m_compare;
};

} // namespace alg
