#include <cassert>
#include <cstdio>
#include <map>
#include <random>
#include <string>
#include <utility>
#include "BTree.hpp"

using alg::BTree;

template <typename Tree>
static std::map<int, int> contents(const Tree& tree) {
	std::map<int, int> out;
	tree.forEach([&](int key, int value) { out.emplace(key, value); });
	return out;
}

// Random inserts and erasures checked against std::map, for several node sizes.
template <std::size_t Order>
static void testAgainstModel(unsigned seed) {
	std::mt19937 rng(seed);
	BTree<int, int, Order> tree;
	std::map<int, int> model;
	for (int step = 0; step < 4000; ++step) {
		int key = static_cast<int>(rng() % 400);
		if (rng() % 3) {
			int value = static_cast<int>(rng());
			tree[key] = value;
			model[key] = value;
		} else {
			assert(tree.erase(key) == (model.erase(key) == 1));
		}
		assert(tree.isValid() && tree.size() == model.size());
	}
	assert(contents(tree) == model);
	// Drain completely: the root must shrink back to nothing.
	for (const auto& [key, value] : model) assert(tree.erase(key));
	assert(tree.empty() && tree.isValid() && !tree.erase(0));
}

int main() {
	testAgainstModel<3>(8);
	testAgainstModel<4>(9);
	testAgainstModel<5>(10);
	testAgainstModel<8>(11);

	BTree<std::string, int> words{{"b", 2}, {"a", 1}, {"c", 3}};
	assert(words.contains("a") && !words.contains("d") && words["c"] == 3);

	BTree<std::string, int> copy = words;
	copy["a"] = 100;
	copy.erase("b");
	assert(words["a"] == 1 && words.contains("b") && copy.size() == 2 && copy.isValid());

	BTree<std::string, int> moved = std::move(copy);
	assert(moved["a"] == 100);
	words = moved;
	assert(words.size() == 2 && words.isValid());
	std::puts("BTree: ok");
}
