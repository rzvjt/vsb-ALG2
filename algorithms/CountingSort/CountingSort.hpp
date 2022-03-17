#pragma once
#include <algorithm>
#include <cstddef>
#include <iterator>
#include <type_traits>
#include <vector>

namespace alg {

// Sorts a range of integers in O(n + k), where k = max - min + 1.
// Uses O(k) extra memory, so it only pays off when the values span a small range.
template <typename ForwardIt>
void countingSort(ForwardIt first, ForwardIt last) {
	using T = typename std::iterator_traits<ForwardIt>::value_type;
	static_assert(std::is_integral_v<T> && !std::is_same_v<T, bool>,
		"countingSort works on integer types");
	if (first == last) {
		return;
	}
	using U = std::make_unsigned_t<T>;
	auto [minIt, maxIt] = std::minmax_element(first, last);
	const T min = *minIt;
	// Distance from min computed in unsigned arithmetic, so it is correct even across the full
	// range of a signed type. The outer cast undoes the promotion of small types to int.
	auto offsetOf = [min](T value) -> std::size_t {
		return static_cast<U>(static_cast<U>(value) - static_cast<U>(min));
	};
	const std::size_t range = offsetOf(*maxIt) + 1;

	std::vector<std::size_t> count(range, 0);
	for (auto it = first; it != last; ++it) {
		++count[offsetOf(*it)];
	}
	auto out = first;
	for (std::size_t offset = 0; offset < range; ++offset) {
		const T value = static_cast<T>(static_cast<U>(static_cast<U>(min) + static_cast<U>(offset)));
		for (std::size_t c = 0; c < count[offset]; ++c) {
			*out++ = value;
		}
	}
}

} // namespace alg
