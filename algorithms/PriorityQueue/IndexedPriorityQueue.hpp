#pragma once
#include <cstddef>
#include <functional>
#include <stdexcept>
#include <unordered_map>
#include <utility>
#include <vector>

namespace alg {

// Binary heap where every key appears at most once and its priority can be changed in O(log n).
// Compare(a, b) returns true when priority a is served before priority b
// (std::less gives a min-heap, std::greater a max-heap).
template <typename Key, typename Priority, typename Compare = std::less<Priority>,
          typename Hash = std::hash<Key>>
class IndexedPriorityQueue {
public:
	struct Entry {
		Key key;
		Priority priority;
	};

	explicit IndexedPriorityQueue(Compare compare = Compare()) : m_compare(std::move(compare)) {}

	// Inserts the key, or changes its priority if it is already queued.
	void push(const Key& key, Priority priority) {
		auto it = m_positions.find(key);
		if (it == m_positions.end()) {
			insert(key, std::move(priority));
			return;
		}
		std::size_t pos = it->second;
		m_heap[pos].priority = std::move(priority);
		restore(pos);
	}

	// Inserts the key, or changes its priority only if the new one is served earlier.
	// Returns whether anything changed. This is the "decrease key" step of Dijkstra and Prim.
	bool pushIfBetter(const Key& key, Priority priority) {
		auto it = m_positions.find(key);
		if (it == m_positions.end()) {
			insert(key, std::move(priority));
			return true;
		}
		std::size_t pos = it->second;
		if (!m_compare(priority, m_heap[pos].priority)) {
			return false;
		}
		m_heap[pos].priority = std::move(priority);
		siftUp(pos);
		return true;
	}

	bool contains(const Key& key) const { return m_positions.count(key) != 0; }

	// Throws std::out_of_range when the key is not queued.
	const Priority& priority(const Key& key) const { return m_heap[m_positions.at(key)].priority; }

	// Throws std::out_of_range when the queue is empty.
	const Entry& top() const {
		if (m_heap.empty()) {
			throw std::out_of_range("IndexedPriorityQueue::top on empty queue");
		}
		return m_heap.front();
	}

	// Removes and returns the top entry. Throws std::out_of_range when the queue is empty.
	Entry pop() {
		if (m_heap.empty()) {
			throw std::out_of_range("IndexedPriorityQueue::pop on empty queue");
		}
		Entry top = m_heap.front();
		removeAt(0);
		return top;
	}

	// Removes the key if it is queued; returns whether it was.
	bool erase(const Key& key) {
		auto it = m_positions.find(key);
		if (it == m_positions.end()) {
			return false;
		}
		removeAt(it->second);
		return true;
	}

	bool empty() const { return m_heap.empty(); }
	std::size_t size() const { return m_heap.size(); }

private:
	bool before(std::size_t a, std::size_t b) const {
		return m_compare(m_heap[a].priority, m_heap[b].priority);
	}

	void swapEntries(std::size_t a, std::size_t b) {
		std::swap(m_heap[a], m_heap[b]);
		m_positions[m_heap[a].key] = a;
		m_positions[m_heap[b].key] = b;
	}

	void insert(const Key& key, Priority priority) {
		m_positions[key] = m_heap.size();
		m_heap.push_back({key, std::move(priority)});
		siftUp(m_heap.size() - 1);
	}

	void removeAt(std::size_t pos) {
		std::size_t last = m_heap.size() - 1;
		if (pos != last) {
			swapEntries(pos, last);
		}
		m_positions.erase(m_heap.back().key);
		m_heap.pop_back();
		if (pos < m_heap.size()) {
			// The entry moved into pos can belong either above or below it.
			restore(pos);
		}
	}

	void restore(std::size_t pos) {
		if (pos > 0 && before(pos, (pos - 1) / 2)) {
			siftUp(pos);
		} else {
			siftDown(pos);
		}
	}

	void siftUp(std::size_t pos) {
		while (pos > 0) {
			std::size_t parent = (pos - 1) / 2;
			if (!before(pos, parent)) {
				return;
			}
			swapEntries(pos, parent);
			pos = parent;
		}
	}

	void siftDown(std::size_t pos) {
		while (true) {
			std::size_t best = pos;
			for (std::size_t child = 2 * pos + 1; child <= 2 * pos + 2 && child < m_heap.size(); ++child) {
				if (before(child, best)) {
					best = child;
				}
			}
			if (best == pos) {
				return;
			}
			swapEntries(pos, best);
			pos = best;
		}
	}

	std::vector<Entry> m_heap;
	std::unordered_map<Key, std::size_t, Hash> m_positions;
	Compare m_compare;
};

} // namespace alg
