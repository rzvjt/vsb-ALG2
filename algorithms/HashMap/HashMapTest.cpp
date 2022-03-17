#include <cassert>
#include <cstdio>
#include <iterator>
#include <map>
#include <random>
#include <string>
#include <utility>
#include <vector>
#include "HashMap.hpp"

using alg::Hash;
using alg::HashMap;

static void testHashFunctions() {
	assert((Hash<std::pair<int, int>>{}({1, 2}) != Hash<std::pair<int, int>>{}({1, 3})));
	assert(Hash<double>{}(0.0) == Hash<double>{}(-0.0));
	assert(Hash<std::string>{}("ab") != Hash<std::string>{}("ba"));
	std::vector<std::pair<std::string, std::vector<int>>> nested{{"a", {1, 2}}, {"b", {}}};
	auto copy = nested;
	assert(Hash<decltype(nested)>{}(nested) == Hash<decltype(copy)>{}(copy));
	assert((Hash<std::map<int, std::string>>{}({{1, "x"}}) != Hash<std::map<int, std::string>>{}({{1, "y"}})));
}

static void testAgainstModel() {
	std::mt19937 rng(6);
	HashMap<int, int> map(1);
	std::map<int, int> model;
	for (int step = 0; step < 20000; ++step) {
		int key = static_cast<int>(rng() % 500);
		if (rng() % 3) {
			int value = static_cast<int>(rng());
			map[key] = value;
			model[key] = value;
		} else {
			assert(map.erase(key) == (model.erase(key) == 1));
		}
		assert(map.size() == model.size());
	}
	assert(map.bucketCount() >= map.size());
	std::map<int, int> iterated(map.begin(), map.end());
	assert(iterated == model);
	assert(static_cast<std::size_t>(std::distance(map.begin(), map.end())) == map.size());
}

static void testBasics() {
	HashMap<std::string, int> map{{"one", 1}, {"two", 2}};
	assert(map.contains("one") && !map.contains("three") && map["two"] == 2);

	int& one = map["one"];
	for (int i = 0; i < 100; ++i) map[std::to_string(i)] = i; // forces several rehashes
	assert(one == 1); // references survive rehashing

	HashMap<std::string, int> copy = map;
	copy["one"] = 100;
	assert(map["one"] == 1);

	const auto& constMap = map;
	auto it = constMap.find("two");
	assert(it != constMap.end() && it->second == 2);
	HashMap<std::string, int>::const_iterator converted = map.begin(); // mutable -> const
	assert(converted == constMap.begin());

	HashMap<int, int> empty(0);
	assert(empty.begin() == empty.end());
	empty[5] = 1;
	assert(empty.find(5)->second == 1);
}

int main() {
	testHashFunctions();
	testAgainstModel();
	testBasics();
	std::puts("HashMap: ok");
}
