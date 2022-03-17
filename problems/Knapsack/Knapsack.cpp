#include "Knapsack.hpp"

namespace alg {

std::vector<Item> knapsack01(const std::vector<Item>& items, std::size_t capacity) {
	const std::size_t n = items.size();
	// best[i][w]: highest value using the first i items with total weight at most w.
	std::vector<std::vector<double>> best(n + 1, std::vector<double>(capacity + 1, 0.0));
	for (std::size_t i = 1; i <= n; ++i) {
		const Item& item = items[i - 1];
		for (std::size_t w = 0; w <= capacity; ++w) {
			best[i][w] = best[i - 1][w];
			if (item.weight <= w && best[i - 1][w - item.weight] + item.value > best[i][w]) {
				best[i][w] = best[i - 1][w - item.weight] + item.value;
			}
		}
	}

	// Walk back: an item was taken exactly when it changed the best value.
	std::vector<Item> chosen;
	for (std::size_t i = n, w = capacity; i > 0; --i) {
		if (best[i][w] != best[i - 1][w]) {
			chosen.push_back(items[i - 1]);
			w -= items[i - 1].weight;
		}
	}
	return chosen;
}

} // namespace alg
