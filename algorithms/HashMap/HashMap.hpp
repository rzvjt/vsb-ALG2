#pragma once
#include <algorithm>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <iterator>
#include <list>
#include <type_traits>
#include <utility>
#include <vector>
#include "HashFunctions.hpp"

namespace alg {

// Hash map with separate chaining: a vector of buckets, each a std::list of entries.
// It grows to twice its bucket count whenever it holds more entries than buckets.
// All members are standard containers, so the compiler-generated copy and move are correct.
//
// Iterators are invalidated by erase (of that entry) and by rehashing, which can happen on
// any insertion. References to values stay valid until their entry is erased.
template <typename Key, typename Value, typename HashFn = Hash<Key>,
          typename Equal = std::equal_to<Key>>
class HashMap {
	using Entry = std::pair<const Key, Value>;
	using Bucket = std::list<Entry>;
	using Buckets = std::vector<Bucket>;

	template <bool Const>
	class Iterator {
		using BucketPtr = std::conditional_t<Const, const Bucket*, Bucket*>;
		using EntryIt = std::conditional_t<Const, typename Bucket::const_iterator, typename Bucket::iterator>;

	public:
		using iterator_category = std::forward_iterator_tag;
		using value_type = Entry;
		using difference_type = std::ptrdiff_t;
		using pointer = std::conditional_t<Const, const Entry*, Entry*>;
		using reference = std::conditional_t<Const, const Entry&, Entry&>;

		Iterator() = default;
		// A mutable iterator converts to a const one.
		template <bool C = Const, typename = std::enable_if_t<C>>
		Iterator(const Iterator<false>& other)
			: m_bucket(other.m_bucket), m_end(other.m_end), m_entry(other.m_entry) {}

		reference operator*() const { return *m_entry; }
		pointer operator->() const { return &*m_entry; }

		Iterator& operator++() {
			if (++m_entry == m_bucket->end()) {
				++m_bucket;
				skipEmpty();
			}
			return *this;
		}
		Iterator operator++(int) {
			Iterator copy = *this;
			++*this;
			return copy;
		}

		friend bool operator==(const Iterator& a, const Iterator& b) {
			return a.m_bucket == b.m_bucket && (a.m_bucket == a.m_end || a.m_entry == b.m_entry);
		}
		friend bool operator!=(const Iterator& a, const Iterator& b) { return !(a == b); }

	private:
		friend class HashMap;
		template <bool> friend class Iterator;

		Iterator(BucketPtr bucket, BucketPtr end) : m_bucket(bucket), m_end(end) { skipEmpty(); }
		Iterator(BucketPtr bucket, BucketPtr end, EntryIt entry)
			: m_bucket(bucket), m_end(end), m_entry(entry) {}

		void skipEmpty() {
			while (m_bucket != m_end && m_bucket->empty()) {
				++m_bucket;
			}
			if (m_bucket != m_end) {
				m_entry = m_bucket->begin();
			}
		}

		BucketPtr m_bucket = nullptr;
		BucketPtr m_end = nullptr;
		EntryIt m_entry{};
	};

public:
	using iterator = Iterator<false>;
	using const_iterator = Iterator<true>;

	explicit HashMap(std::size_t bucketCount = 8) : m_buckets(std::max<std::size_t>(bucketCount, 1)) {}

	HashMap(std::initializer_list<std::pair<Key, Value>> entries) : HashMap(entries.size()) {
		for (const auto& [key, value] : entries) {
			(*this)[key] = value;
		}
	}

	// Returns the value for key, inserting a default-constructed one if it is missing.
	Value& operator[](const Key& key) {
		Bucket& bucket = bucketFor(key);
		for (auto& entry : bucket) {
			if (m_equal(entry.first, key)) {
				return entry.second;
			}
		}
		bucket.emplace_back(key, Value());
		Value& value = bucket.back().second;
		if (++m_size > m_buckets.size()) {
			rehash(2 * m_buckets.size()); // moves list nodes, so value stays valid
		}
		return value;
	}

	iterator find(const Key& key) {
		std::size_t index = indexFor(key);
		Bucket& bucket = m_buckets[index];
		for (auto it = bucket.begin(); it != bucket.end(); ++it) {
			if (m_equal(it->first, key)) {
				return iterator(&bucket, bucketsEnd(), it);
			}
		}
		return end();
	}
	const_iterator find(const Key& key) const { return const_cast<HashMap*>(this)->find(key); }

	bool contains(const Key& key) const { return find(key) != end(); }

	// Removes key if present; returns whether it was.
	bool erase(const Key& key) {
		Bucket& bucket = bucketFor(key);
		for (auto it = bucket.begin(); it != bucket.end(); ++it) {
			if (m_equal(it->first, key)) {
				bucket.erase(it);
				--m_size;
				return true;
			}
		}
		return false;
	}

	// Redistributes the entries over bucketCount buckets (at least 1) by relinking list
	// nodes: nothing is copied and references to values stay valid.
	void rehash(std::size_t bucketCount) {
		Buckets fresh(std::max<std::size_t>(bucketCount, 1));
		for (Bucket& old : m_buckets) {
			while (!old.empty()) {
				Bucket& target = fresh[m_hash(old.front().first) % fresh.size()];
				target.splice(target.end(), old, old.begin());
			}
		}
		m_buckets.swap(fresh);
	}

	std::size_t size() const { return m_size; }
	bool empty() const { return m_size == 0; }
	std::size_t bucketCount() const { return m_buckets.size(); }

	iterator begin() { return iterator(m_buckets.data(), bucketsEnd()); }
	iterator end() { return iterator(bucketsEnd(), bucketsEnd()); }
	const_iterator begin() const { return const_cast<HashMap*>(this)->begin(); }
	const_iterator end() const { return const_cast<HashMap*>(this)->end(); }

private:
	std::size_t indexFor(const Key& key) const { return m_hash(key) % m_buckets.size(); }
	Bucket& bucketFor(const Key& key) { return m_buckets[indexFor(key)]; }
	Bucket* bucketsEnd() { return m_buckets.data() + m_buckets.size(); }

	Buckets m_buckets;
	std::size_t m_size = 0;
	HashFn m_hash;
	Equal m_equal;
};

} // namespace alg
