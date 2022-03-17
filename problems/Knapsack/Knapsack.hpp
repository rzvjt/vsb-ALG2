#pragma once
#include <cstddef>
#include <vector>

namespace alg {

struct Item {
	double value;
	std::size_t weight;
};

// 0-1 knapsack: the most valuable subset of items (each used at most once) whose total weight
// fits in capacity. DP, O(n * capacity) time and memory. Returns the chosen items.
std::vector<Item> knapsack01(const std::vector<Item>& items, std::size_t capacity);

} // namespace alg
