#pragma once
#include <cstddef>
#include <functional>
#include <list>
#include <stdexcept>
#include <unordered_map>
#include <utility>

namespace alg {

// Fixed-capacity map that evicts the least recently used entry when it is full.
// Entries live in a std::list ordered from most to least recently used; the hash map points
// at list nodes, so lookups are O(1) and moving an entry to the front is an O(1) splice.
template <typename Key, typename Value, typename Hash = std::hash<Key>>
class LRUCache {
	using List = std::list<std::pair<const Key, Value>>;

public:
	// Iterates from the most to the least recently used entry. Iterating does not count as use.
	using iterator = typename List::iterator;
	using const_iterator = typename List::const_iterator;

	// Throws std::invalid_argument if capacity is 0.
	explicit LRUCache(std::size_t capacity) : m_capacity(capacity) {
		if (capacity == 0) {
			throw std::invalid_argument("LRUCache: capacity must be positive");
		}
	}

	// The list can be copied, but the copied map would point into the original list,
	// so a copy rebuilds the map from its own list.
	LRUCache(const LRUCache& other) : m_entries(other.m_entries), m_capacity(other.m_capacity) {
		for (auto it = m_entries.begin(); it != m_entries.end(); ++it) {
			m_index.emplace(it->first, it);
		}
	}
	LRUCache(LRUCache&&) noexcept = default; // moving a std::list keeps its iterators valid
	LRUCache& operator=(LRUCache other) noexcept {
		swap(other);
		return *this;
	}
	~LRUCache() = default;

	void swap(LRUCache& other) noexcept {
		m_entries.swap(other.m_entries);
		m_index.swap(other.m_index);
		std::swap(m_capacity, other.m_capacity);
	}

	// Returns the value for key and marks it most recently used. A missing key is inserted
	// with a default value, evicting the least recently used entry if the cache is full.
	Value& operator[](const Key& key) {
		auto found = m_index.find(key);
		if (found != m_index.end()) {
			m_entries.splice(m_entries.begin(), m_entries, found->second);
			return found->second->second;
		}
		if (m_entries.size() == m_capacity) {
			m_index.erase(m_entries.back().first);
			m_entries.pop_back();
		}
		m_entries.emplace_front(key, Value());
		m_index.emplace(key, m_entries.begin());
		return m_entries.front().second;
	}

	// Checks for key without marking it as used.
	bool contains(const Key& key) const { return m_index.count(key) != 0; }

	std::size_t size() const { return m_entries.size(); }
	std::size_t capacity() const { return m_capacity; }

	iterator begin() { return m_entries.begin(); }
	iterator end() { return m_entries.end(); }
	const_iterator begin() const { return m_entries.begin(); }
	const_iterator end() const { return m_entries.end(); }

private:
	List m_entries;
	std::unordered_map<Key, iterator, Hash> m_index;
	std::size_t m_capacity;
};

} // namespace alg
