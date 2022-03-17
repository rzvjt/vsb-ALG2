#pragma once
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <vector>

namespace alg {

// Binary heap of (value, priority) entries.
// Compare(a, b) returns true when priority a is served before priority b,
// so the default std::less gives a min-heap and std::greater a max-heap.
template <typename Value, typename Priority, typename Compare = std::less<Priority>>
class PriorityQueue {
public:
	struct Entry {
		Value value;
		Priority priority;
	};

	explicit PriorityQueue(Compare compare = Compare()) : m_compare(std::move(compare)) {}

	PriorityQueue(std::initializer_list<Entry> entries, Compare compare = Compare())
		: PriorityQueue(std::move(compare)) {
		for (const auto& entry : entries) {
			push(entry.value, entry.priority);
		}
	}

	void push(Value value, Priority priority) {
		m_heap.push_back({std::move(value), std::move(priority)});
		siftUp(m_heap.size() - 1);
	}

	// Throws std::out_of_range when the queue is empty.
	const Entry& top() const {
		if (m_heap.empty()) {
			throw std::out_of_range("PriorityQueue::top on empty queue");
		}
		return m_heap.front();
	}

	// Removes and returns the top entry. Throws std::out_of_range when the queue is empty.
	Entry pop() {
		if (m_heap.empty()) {
			throw std::out_of_range("PriorityQueue::pop on empty queue");
		}
		std::swap(m_heap.front(), m_heap.back());
		Entry top = std::move(m_heap.back());
		m_heap.pop_back();
		if (!m_heap.empty()) {
			siftDown(0);
		}
		return top;
	}

	bool empty() const { return m_heap.empty(); }
	std::size_t size() const { return m_heap.size(); }

private:
	bool before(std::size_t a, std::size_t b) const {
		return m_compare(m_heap[a].priority, m_heap[b].priority);
	}

	void siftUp(std::size_t pos) {
		while (pos > 0) {
			std::size_t parent = (pos - 1) / 2;
			if (!before(pos, parent)) {
				return;
			}
			std::swap(m_heap[pos], m_heap[parent]);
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
			std::swap(m_heap[pos], m_heap[best]);
			pos = best;
		}
	}

	std::vector<Entry> m_heap;
	Compare m_compare;
};

} // namespace alg
