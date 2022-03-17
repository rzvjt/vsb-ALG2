#pragma once
#include <cstddef>
#include <iterator>
#include <tuple>
#include <type_traits>
#include <utility>

namespace alg {

enum class TreeOrder { InOrder, PreOrder, PostOrder };

namespace detail {

template <typename Key, typename Value>
struct AVLNode {
	template <typename K>
	explicit AVLNode(K&& key, AVLNode* parent)
		: data(std::piecewise_construct, std::forward_as_tuple(std::forward<K>(key)), std::forward_as_tuple()),
		  parent(parent) {}

	std::pair<const Key, Value> data;
	AVLNode* parent;
	AVLNode* child[2] = {nullptr, nullptr}; // [0] left, [1] right
	int height = 1;
};

// Traversal steps that only need parent pointers, so an iterator is a single node pointer.
// Mirrored traversals swap left and right: mirrored in-order is reverse in-order.
template <TreeOrder Order, bool Mirrored>
struct Traversal {
	static constexpr int kFirst = Mirrored ? 1 : 0;
	static constexpr int kSecond = 1 - kFirst;

	template <typename Node>
	static Node* extreme(Node* node, int side) {
		while (node && node->child[side]) node = node->child[side];
		return node;
	}

	// Leftmost leaf for post-order: keep going to the first child if there is one, else the second.
	template <typename Node>
	static Node* deepest(Node* node) {
		while (node && (node->child[kFirst] || node->child[kSecond])) {
			node = node->child[kFirst] ? node->child[kFirst] : node->child[kSecond];
		}
		return node;
	}

	template <typename Node>
	static Node* first(Node* root) {
		if constexpr (Order == TreeOrder::InOrder) return extreme(root, kFirst);
		else if constexpr (Order == TreeOrder::PreOrder) return root;
		else return deepest(root);
	}

	template <typename Node>
	static Node* next(Node* node) {
		if constexpr (Order == TreeOrder::InOrder) {
			if (node->child[kSecond]) return extreme(node->child[kSecond], kFirst);
			while (node->parent && node->parent->child[kSecond] == node) node = node->parent;
			return node->parent;
		} else if constexpr (Order == TreeOrder::PreOrder) {
			if (node->child[kFirst]) return node->child[kFirst];
			if (node->child[kSecond]) return node->child[kSecond];
			for (; node->parent; node = node->parent) {
				if (node->parent->child[kFirst] == node && node->parent->child[kSecond]) {
					return node->parent->child[kSecond];
				}
			}
			return nullptr;
		} else {
			Node* parent = node->parent;
			if (parent && parent->child[kFirst] == node && parent->child[kSecond]) {
				return deepest(parent->child[kSecond]);
			}
			return parent;
		}
	}
};

} // namespace detail

// Forward iterator over an AVLTree. It holds one node pointer and owns nothing: like
// std::map, it stays valid until the element it points to is erased or the tree is destroyed.
template <typename Key, typename Value, TreeOrder Order, bool Mirrored, bool Const>
class AVLTreeIterator {
	using Node = detail::AVLNode<Key, Value>;
	using NodePtr = std::conditional_t<Const, const Node*, Node*>;
	using Steps = detail::Traversal<Order, Mirrored>;

public:
	using iterator_category = std::forward_iterator_tag;
	using value_type = std::pair<const Key, Value>;
	using difference_type = std::ptrdiff_t;
	using pointer = std::conditional_t<Const, const value_type*, value_type*>;
	using reference = std::conditional_t<Const, const value_type&, value_type&>;

	AVLTreeIterator() = default;
	explicit AVLTreeIterator(NodePtr node) : m_node(node) {}
	// A mutable iterator converts to a const one.
	template <bool C = Const, typename = std::enable_if_t<C>>
	AVLTreeIterator(const AVLTreeIterator<Key, Value, Order, Mirrored, false>& other) : m_node(other.node()) {}

	reference operator*() const { return m_node->data; }
	pointer operator->() const { return &m_node->data; }

	AVLTreeIterator& operator++() {
		m_node = Steps::next(m_node);
		return *this;
	}
	AVLTreeIterator operator++(int) {
		AVLTreeIterator copy = *this;
		++*this;
		return copy;
	}

	friend bool operator==(const AVLTreeIterator& a, const AVLTreeIterator& b) { return a.m_node == b.m_node; }
	friend bool operator!=(const AVLTreeIterator& a, const AVLTreeIterator& b) { return a.m_node != b.m_node; }

	NodePtr node() const { return m_node; }

private:
	NodePtr m_node = nullptr;
};

} // namespace alg
