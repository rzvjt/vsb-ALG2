#include <cassert>
#include <cstdio>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include "LRUCache.hpp"

using alg::LRUCache;

template <typename Cache>
static std::vector<int> keysInOrder(const Cache& cache) {
	std::vector<int> keys;
	for (const auto& [key, value] : cache) keys.push_back(key);
	return keys;
}

int main() {
	LRUCache<int, std::string> cache(3);
	cache[1] = "one";
	cache[2] = "two";
	cache[3] = "three";
	assert((keysInOrder(cache) == std::vector<int>{3, 2, 1}));

	assert(cache[1] == "one"); // using 1 makes 2 the least recently used
	cache[4] = "four";         // so 2 is evicted
	assert(!cache.contains(2) && cache.contains(1) && cache.size() == 3);
	assert((keysInOrder(cache) == std::vector<int>{4, 1, 3}));

	// A copy is independent and its index points into its own list.
	LRUCache<int, std::string> copy = cache;
	copy[5] = "five"; // evicts 3 from the copy only
	assert(cache.contains(3) && !copy.contains(3));
	copy[1] = "uno";
	assert(cache[1] == "one" && copy[1] == "uno");

	LRUCache<int, std::string> moved = std::move(copy);
	moved[6] = "six";
	assert(moved.size() == 3 && moved[1] == "uno");

	cache = moved; // copy assignment
	assert((keysInOrder(cache) == keysInOrder(moved)));

	for (auto& [key, value] : cache) value += "!";
	assert(cache[1] == "uno!");

	bool threw = false;
	try {
		LRUCache<int, int> empty(0);
	} catch (const std::invalid_argument&) {
		threw = true;
	}
	assert(threw);
	std::puts("LRUCache: ok");
}
