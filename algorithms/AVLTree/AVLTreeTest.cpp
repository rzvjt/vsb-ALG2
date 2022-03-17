#include <cassert>
#include <cstdio>
#include <map>
#include <memory>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "AVLTree.hpp"

using alg::AVLTree;

template <typename It>
static std::vector<int> keys(It first, It last) {
	std::vector<int> out;
	for (; first != last; ++first) out.push_back(first->first);
	return out;
}

// Inserting a pre-order sequence into a plain BST rebuilds the same shape, which gives
// an independent post-order to compare against.
struct PlainNode {
	int key;
	std::unique_ptr<PlainNode> left, right;
};
static void plainInsert(std::unique_ptr<PlainNode>& node, int key) {
	if (!node) node.reset(new PlainNode{key, nullptr, nullptr});
	else plainInsert(key < node->key ? node->left : node->right, key);
}
static void plainPostOrder(const PlainNode* node, std::vector<int>& out) {
	if (!node) return;
	plainPostOrder(node->left.get(), out);
	plainPostOrder(node->right.get(), out);
	out.push_back(node->key);
}

static void testTraversalOrders() {
	AVLTree<int, int> tree;
	for (int i = 1; i <= 7; ++i) tree[i] = i; // balances into the perfect tree rooted at 4
	assert(tree.isValid());
	assert((keys(tree.begin(), tree.end()) == std::vector<int>{1, 2, 3, 4, 5, 6, 7}));
	assert((keys(tree.rbegin(), tree.rend()) == std::vector<int>{7, 6, 5, 4, 3, 2, 1}));
	assert((keys(tree.preBegin(), tree.preEnd()) == std::vector<int>{4, 2, 1, 3, 6, 5, 7}));
	assert((keys(tree.rpreBegin(), tree.rpreEnd()) == std::vector<int>{4, 6, 7, 5, 2, 3, 1}));
	assert((keys(tree.postBegin(), tree.postEnd()) == std::vector<int>{1, 3, 2, 5, 7, 6, 4}));
	assert((keys(tree.rpostBegin(), tree.rpostEnd()) == std::vector<int>{7, 5, 6, 3, 1, 2, 4}));
}

static void testAgainstModel() {
	std::mt19937 rng(7);
	AVLTree<int, int> tree;
	std::map<int, int> model;
	for (int step = 0; step < 5000; ++step) {
		int key = static_cast<int>(rng() % 300);
		if (rng() % 3) {
			int value = static_cast<int>(rng());
			tree[key] = value;
			model[key] = value;
		} else {
			assert(tree.erase(key) == (model.erase(key) == 1));
		}
		assert(tree.isValid() && tree.size() == model.size());
		if (step % 250 == 0) {
			std::map<int, int> inOrder(tree.begin(), tree.end());
			assert(inOrder == model);
			std::vector<int> pre = keys(tree.preBegin(), tree.preEnd());
			std::unique_ptr<PlainNode> plain;
			for (int k : pre) plainInsert(plain, k);
			std::vector<int> expectedPost;
			plainPostOrder(plain.get(), expectedPost);
			assert(keys(tree.postBegin(), tree.postEnd()) == expectedPost);
		}
	}
}

static void testIteratorsSurviveOtherErasures() {
	AVLTree<int, std::string> tree;
	for (int i = 0; i < 100; ++i) tree[i] = std::to_string(i);
	auto it = tree.find(50);
	auto copy = it++;
	for (int i = 0; i < 100; ++i) {
		if (i != 50 && i != 51) tree.erase(i); // triggers many rotations
	}
	assert(tree.isValid() && tree.size() == 2);
	assert(copy->first == 50 && copy->second == "50");
	assert(it->first == 51);
	++copy;
	assert(copy == it);
	++it;
	assert(it == tree.end());
}

static void testOwnership() {
	AVLTree<int, int> tree{{1, 10}, {2, 20}, {3, 30}};
	AVLTree<int, int> copy = tree;
	copy[1] = 99;
	copy.erase(2);
	assert(tree[1] == 10 && tree.contains(2) && copy.isValid() && copy.size() == 2);

	AVLTree<int, int> moved = std::move(copy);
	assert(moved.size() == 2 && moved[1] == 99 && moved.isValid());

	tree = moved;
	assert(tree.size() == 2 && !tree.contains(2));
	tree = tree;
	assert(tree.isValid() && tree.size() == 2);

	AVLTree<int, int> single;
	single[1] = 1;
	assert(single.erase(1) && single.size() == 0 && single.empty());
	assert(single.begin() == single.end() && !single.erase(1));

	const AVLTree<int, int>& constTree = tree;
	AVLTree<int, int>::const_iterator found = constTree.find(3);
	assert(found != constTree.end() && found->second == 30);
}

int main() {
	testTraversalOrders();
	testAgainstModel();
	testIteratorsSurviveOtherErasures();
	testOwnership();
	std::puts("AVLTree: ok");
}
