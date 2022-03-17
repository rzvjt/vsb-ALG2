#include <algorithm>
#include <cassert>
#include <climits>
#include <cstdio>
#include <list>
#include <random>
#include <vector>
#include "CountingSort.hpp"

using alg::countingSort;

template <typename Container>
static void check(Container values) {
	std::vector<typename Container::value_type> expected(values.begin(), values.end());
	std::sort(expected.begin(), expected.end());
	countingSort(values.begin(), values.end());
	assert(std::equal(values.begin(), values.end(), expected.begin(), expected.end()));
}

int main() {
	check(std::vector<int>{});
	check(std::vector<int>{7});
	check(std::vector<int>{5, -3, 0, 5, -3, 2});

	check(std::vector<char>(300, 'x'));
	check(std::vector<signed char>{SCHAR_MAX, SCHAR_MIN, 0, SCHAR_MIN});
	check(std::vector<unsigned short>{65535, 0, 1, 65535});
	check(std::list<long>{3, 1, 2}); // works on non-random-access ranges too

	std::mt19937 rng(5);
	std::vector<int> random(10000);
	for (int& v : random) v = static_cast<int>(rng() % 2001) - 1000;
	check(random);
	std::puts("CountingSort: ok");
}
