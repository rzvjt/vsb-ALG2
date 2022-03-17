#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdlib>
#include <functional>
#include <initializer_list>
#include <utility>
#include <vector>
#include "AVLTreeIterators.hpp"

namespace alg {

// Self-balancing binary search tree. Each node stores its height and a parent pointer;
// the parent pointers let iterators be a single node pointer that never needs freeing.
//
// The tree owns its nodes: copying deep-copies them, moving transfers them.
// Erasing an element invalidates only iterators to that element.
template <typename Key, typename Value, typename Compare = std::less<Key>>
class AVLTree {
	using Node = detail::AVLNode<Key, Value>;

	template <TreeOrder Order, bool Mirrored>
	using Iter = AVLTreeIterator<Key, Value, Order, Mirrored, false>;
	template <TreeOrder Order, bool Mirrored>
	using ConstIter = AVLTreeIterator<Key, Value, Order, Mirrored, true>;

public:
	using iterator = Iter<TreeOrder::InOrder, false>;
	using const_iterator = ConstIter<TreeOrder::InOrder, false>;

	AVLTree() = default;
	explicit AVLTree(Compare compare) : m_compare(std::move(compare)) {}

	AVLTree(std::initializer_list<std::pair<Key, Value>> entries) {
		for (const auto& [key, value] : entries) {
			(*this)[key] = value;
		}
	}

	AVLTree(const AVLTree& other)
		: m_root(clone(other.m_root, nullptr)), m_size(other.m_size), m_compare(other.m_compare) {}
	AVLTree(AVLTree&& other) noexcept { swap(other); }
	AVLTree& operator=(AVLTree other) noexcept { // copy-and-swap handles both copy and move
		swap(other);
		return *this;
	}
	~AVLTree() { clear(); }

	void swap(AVLTree& other) noexcept {
		std::swap(m_root, other.m_root);
		std::swap(m_size, other.m_size);
		std::swap(m_compare, other.m_compare);
	}

	// Returns the value for key, inserting a default-constructed one if it is missing.
	Value& operator[](const Key& key) {
		Node* parent = nullptr;
		Node** link = &m_root;
		while (*link) {
			parent = *link;
			if (m_compare(key, parent->data.first)) link = &parent->child[0];
			else if (m_compare(parent->data.first, key)) link = &parent->child[1];
			else return parent->data.second;
		}
		Node* node = new Node(key, parent);
		*link = node;
		++m_size;
		rebalanceUpFrom(parent);
		return node->data.second;
	}

	// Removes key if present; returns whether it was. Nodes are relinked, never copied,
	// so iterators to other elements keep pointing at the same element.
	bool erase(const Key& key) {
		Node* node = findNode(key);
		if (!node) return false;
		Node* rebalanceFrom;
		if (node->child[0] && node->child[1]) {
			// Put the in-order successor (leftmost node of the right subtree) in node's place.
			Node* successor = node->child[1];
			while (successor->child[0]) successor = successor->child[0];
			if (successor->parent == node) {
				rebalanceFrom = successor;
			} else {
				rebalanceFrom = successor->parent;
				replaceInParent(successor, successor->child[1]);
				successor->child[1] = node->child[1];
				successor->child[1]->parent = successor;
			}
			replaceInParent(node, successor);
			successor->child[0] = node->child[0];
			successor->child[0]->parent = successor;
		} else {
			rebalanceFrom = node->parent;
			replaceInParent(node, node->child[0] ? node->child[0] : node->child[1]);
		}
		delete node;
		--m_size;
		rebalanceUpFrom(rebalanceFrom);
		return true;
	}

	iterator find(const Key& key) { return iterator(findNode(key)); }
	const_iterator find(const Key& key) const { return const_iterator(findNode(key)); }
	bool contains(const Key& key) const { return findNode(key) != nullptr; }

	std::size_t size() const { return m_size; }
	bool empty() const { return m_size == 0; }

	void clear() {
		// Iterative, so a large tree cannot overflow the call stack.
		std::vector<Node*> pending;
		if (m_root) pending.push_back(m_root);
		while (!pending.empty()) {
			Node* node = pending.back();
			pending.pop_back();
			for (Node* child : node->child) {
				if (child) pending.push_back(child);
			}
			delete node;
		}
		m_root = nullptr;
		m_size = 0;
	}

	// In-order (sorted by key) and reverse in-order.
	iterator begin() { return makeBegin<TreeOrder::InOrder, false>(); }
	iterator end() { return iterator(); }
	const_iterator begin() const { return makeBegin<TreeOrder::InOrder, false>(); }
	const_iterator end() const { return const_iterator(); }
	Iter<TreeOrder::InOrder, true> rbegin() { return makeBegin<TreeOrder::InOrder, true>(); }
	Iter<TreeOrder::InOrder, true> rend() { return {}; }

	// Pre-order: node, left, right. The "r" versions visit node, right, left.
	Iter<TreeOrder::PreOrder, false> preBegin() { return makeBegin<TreeOrder::PreOrder, false>(); }
	Iter<TreeOrder::PreOrder, false> preEnd() { return {}; }
	Iter<TreeOrder::PreOrder, true> rpreBegin() { return makeBegin<TreeOrder::PreOrder, true>(); }
	Iter<TreeOrder::PreOrder, true> rpreEnd() { return {}; }

	// Post-order: left, right, node. The "r" versions visit right, left, node.
	Iter<TreeOrder::PostOrder, false> postBegin() { return makeBegin<TreeOrder::PostOrder, false>(); }
	Iter<TreeOrder::PostOrder, false> postEnd() { return {}; }
	Iter<TreeOrder::PostOrder, true> rpostBegin() { return makeBegin<TreeOrder::PostOrder, true>(); }
	Iter<TreeOrder::PostOrder, true> rpostEnd() { return {}; }

	// Checks every structural invariant: key order, parent links, stored heights,
	// AVL balance and the element count. Meant for tests.
	bool isValid() const {
		std::size_t count = 0;
		return (!m_root || !m_root->parent) && checkSubtree(m_root, nullptr, nullptr, count) >= 0 &&
		       count == m_size;
	}

private:
	template <TreeOrder Order, bool Mirrored>
	Iter<Order, Mirrored> makeBegin() { return Iter<Order, Mirrored>(detail::Traversal<Order, Mirrored>::first(m_root)); }
	template <TreeOrder Order, bool Mirrored>
	ConstIter<Order, Mirrored> makeBegin() const {
		return ConstIter<Order, Mirrored>(detail::Traversal<Order, Mirrored>::first(static_cast<const Node*>(m_root)));
	}

	static int height(const Node* node) { return node ? node->height : 0; }
	static int balance(const Node* node) { return height(node->child[1]) - height(node->child[0]); }
	static void updateHeight(Node* node) {
		node->height = 1 + std::max(height(node->child[0]), height(node->child[1]));
	}

	Node* findNode(const Key& key) const {
		Node* node = m_root;
		while (node) {
			if (m_compare(key, node->data.first)) node = node->child[0];
			else if (m_compare(node->data.first, key)) node = node->child[1];
			else return node;
		}
		return nullptr;
	}

	// Puts replacement where node hangs (its parent's child slot, or the root).
	void replaceInParent(Node* node, Node* replacement) {
		Node* parent = node->parent;
		if (!parent) m_root = replacement;
		else parent->child[parent->child[1] == node] = replacement;
		if (replacement) replacement->parent = parent;
	}

	// Rotates node down towards side `down` (0 = left rotation, 1 = right rotation);
	// its child on the other side takes its place. Returns that child.
	Node* rotate(Node* node, int down) {
		Node* up = node->child[1 - down];
		node->child[1 - down] = up->child[down];
		if (up->child[down]) up->child[down]->parent = node;
		replaceInParent(node, up);
		up->child[down] = node;
		node->parent = up;
		updateHeight(node);
		updateHeight(up);
		return up;
	}

	void rebalanceUpFrom(Node* node) {
		for (; node; node = node->parent) {
			updateHeight(node);
			int b = balance(node);
			if (b > 1) {
				if (balance(node->child[1]) < 0) rotate(node->child[1], 1); // right-left case
				node = rotate(node, 0);
			} else if (b < -1) {
				if (balance(node->child[0]) > 0) rotate(node->child[0], 0); // left-right case
				node = rotate(node, 1);
			}
		}
	}

	static Node* clone(const Node* source, Node* parent) {
		if (!source) return nullptr;
		Node* node = new Node(source->data.first, parent);
		try {
			node->data.second = source->data.second;
			node->height = source->height;
			node->child[0] = clone(source->child[0], node);
			node->child[1] = clone(source->child[1], node);
		} catch (...) {
			AVLTree partial;
			partial.m_root = node; // frees whatever was built so far
			throw;
		}
		return node;
	}

	// Returns the subtree height, or -1 if an invariant is broken.
	int checkSubtree(const Node* node, const Key* low, const Key* high, std::size_t& count) const {
		if (!node) return 0;
		++count;
		const Key& key = node->data.first;
		if ((low && !m_compare(*low, key)) || (high && !m_compare(key, *high))) return -1;
		for (const Node* child : node->child) {
			if (child && child->parent != node) return -1;
		}
		int left = checkSubtree(node->child[0], low, &key, count);
		int right = checkSubtree(node->child[1], &key, high, count);
		if (left < 0 || right < 0 || std::abs(left - right) > 1) return -1;
		int h = 1 + std::max(left, right);
		return h == node->height ? h : -1;
	}

	Node* m_root = nullptr;
	std::size_t m_size = 0;
	Compare m_compare;
};

} // namespace alg
