#include <cassert>
#include <cstdio>
#include <random>
#include "Knapsack.hpp"

using namespace alg;

static double totalValue(const std::vector<Item>& items) {
	double sum = 0;
	for (const auto& item : items) sum += item.value;
	return sum;
}

static std::size_t totalWeight(const std::vector<Item>& items) {
	std::size_t sum = 0;
	for (const auto& item : items) sum += item.weight;
	return sum;
}

// Tries every subset.
static double bruteForce(const std::vector<Item>& items, std::size_t capacity) {
	double best = 0;
	for (unsigned mask = 0; mask < (1u << items.size()); ++mask) {
		std::vector<Item> subset;
		for (std::size_t i = 0; i < items.size(); ++i)
			if (mask & (1u << i)) subset.push_back(items[i]);
		if (totalWeight(subset) <= capacity && totalValue(subset) > best) best = totalValue(subset);
	}
	return best;
}

int main() {
	assert(knapsack01({}, 10).empty());
	assert(knapsack01({{5, 3}}, 0).empty());

	std::vector<Item> items = {{60, 10}, {100, 20}, {120, 30}};
	auto chosen = knapsack01(items, 50);
	assert(totalValue(chosen) == 220 && totalWeight(chosen) == 50);

	std::mt19937 rng(12);
	for (int trial = 0; trial < 200; ++trial) {
		std::vector<Item> random(rng() % 10);
		for (auto& item : random) item = {static_cast<double>(rng() % 50), rng() % 15};
		std::size_t capacity = rng() % 40;
		auto result = knapsack01(random, capacity);
		assert(totalWeight(result) <= capacity);
		assert(totalValue(result) == bruteForce(random, capacity));
	}
	std::puts("Knapsack: ok");
}
