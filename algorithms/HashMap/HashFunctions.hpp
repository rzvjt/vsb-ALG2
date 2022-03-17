#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <list>
#include <map>
#include <set>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace alg {

// Hash<T> is a function object, like std::hash. It is a class template rather than a set of
// function overloads so that nested types work: Hash<std::vector<std::pair<int, std::string>>>
// finds every specialization below no matter in which order they are declared.
template <typename T, typename Enable = void>
struct Hash; // not defined for unsupported types, so they fail to compile

namespace detail {

// SplitMix64 finalizer: spreads every input bit over the whole output.
inline std::uint64_t mix(std::uint64_t x) {
	x ^= x >> 30;
	x *= 0xbf58476d1ce4e5b9ULL;
	x ^= x >> 27;
	x *= 0x94d049bb133111ebULL;
	x ^= x >> 31;
	return x;
}

inline std::size_t combine(std::size_t seed, std::size_t value) {
	return seed ^ (value + 0x9e3779b97f4a7c15ULL + (seed << 6) + (seed >> 2));
}

template <typename Container>
std::size_t hashRange(const Container& container) {
	using Element = typename Container::value_type;
	std::size_t seed = container.size();
	for (const auto& element : container) {
		seed = combine(seed, Hash<std::remove_const_t<Element>>{}(element));
	}
	return seed;
}

} // namespace detail

template <typename T>
struct Hash<T, std::enable_if_t<std::is_integral_v<T>>> {
	std::size_t operator()(T value) const {
		return static_cast<std::size_t>(detail::mix(static_cast<std::uint64_t>(value)));
	}
};

template <typename T>
struct Hash<T, std::enable_if_t<std::is_floating_point_v<T>>> {
	std::size_t operator()(T value) const {
		// Hash the value as a double so that long double padding bytes are never read,
		// and treat 0.0 and -0.0 (which compare equal) the same.
		double d = static_cast<double>(value);
		if (d == 0.0) d = 0.0;
		std::uint64_t bits;
		std::memcpy(&bits, &d, sizeof bits);
		return static_cast<std::size_t>(detail::mix(bits));
	}
};

template <>
struct Hash<std::string> {
	std::size_t operator()(const std::string& value) const {
		std::uint64_t h = 0xcbf29ce484222325ULL; // FNV-1a
		for (unsigned char c : value) {
			h = (h ^ c) * 0x100000001b3ULL;
		}
		return static_cast<std::size_t>(h);
	}
};

template <typename A, typename B>
struct Hash<std::pair<A, B>> {
	std::size_t operator()(const std::pair<A, B>& value) const {
		return detail::combine(Hash<std::remove_const_t<A>>{}(value.first),
		                       Hash<std::remove_const_t<B>>{}(value.second));
	}
};

template <typename T>
struct Hash<std::vector<T>> {
	std::size_t operator()(const std::vector<T>& v) const { return detail::hashRange(v); }
};
template <typename T>
struct Hash<std::list<T>> {
	std::size_t operator()(const std::list<T>& v) const { return detail::hashRange(v); }
};
template <typename T, std::size_t N>
struct Hash<std::array<T, N>> {
	std::size_t operator()(const std::array<T, N>& v) const { return detail::hashRange(v); }
};
template <typename T>
struct Hash<std::set<T>> {
	std::size_t operator()(const std::set<T>& v) const { return detail::hashRange(v); }
};
template <typename T>
struct Hash<std::multiset<T>> {
	std::size_t operator()(const std::multiset<T>& v) const { return detail::hashRange(v); }
};
template <typename K, typename V>
struct Hash<std::map<K, V>> {
	std::size_t operator()(const std::map<K, V>& v) const { return detail::hashRange(v); }
};
template <typename K, typename V>
struct Hash<std::multimap<K, V>> {
	std::size_t operator()(const std::multimap<K, V>& v) const { return detail::hashRange(v); }
};

} // namespace alg
