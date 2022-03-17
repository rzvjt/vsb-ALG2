#include <algorithm>
#include <cassert>
#include <cstdio>
#include <functional>
#include <map>
#include <random>
#include <stdexcept>
#include <vector>
#include "IndexedPriorityQueue.hpp"
#include "PriorityQueue.hpp"

using alg::IndexedPriorityQueue;
using alg::PriorityQueue;

static void testPriorityQueueSorts() {
	std::mt19937 rng(1);
	std::vector<int> values(500);
	for (int& v : values) v = static_cast<int>(rng() % 100);

	PriorityQueue<int, int> minQueue;
	PriorityQueue<int, int, std::greater<int>> maxQueue;
	for (int v : values) {
		minQueue.push(v, v);
		maxQueue.push(v, v);
	}
	std::vector<int> ascending = values;
	std::sort(ascending.begin(), ascending.end());
	for (std::size_t i = 0; i < values.size(); ++i) {
		assert(minQueue.pop().priority == ascending[i]);
		assert(maxQueue.pop().priority == ascending[values.size() - 1 - i]);
	}
	assert(minQueue.empty() && maxQueue.empty());
}

static void testPriorityQueueEmptyThrows() {
	PriorityQueue<char, int> queue{{'a', 2}, {'b', 1}};
	assert(queue.top().value == 'b');
	queue.pop();
	queue.pop();
	bool threw = false;
	try {
		queue.pop();
	} catch (const std::out_of_range&) {
		threw = true;
	}
	assert(threw);
}

// Random pushes, priority changes and erasures checked against a std::map model.
static void testIndexedQueueAgainstModel() {
	std::mt19937 rng(2);
	IndexedPriorityQueue<int, int> queue;
	std::map<int, int> model;
	for (int step = 0; step < 20000; ++step) {
		int key = static_cast<int>(rng() % 50);
		int priority = static_cast<int>(rng() % 1000);
		switch (rng() % 4) {
		case 0:
			queue.push(key, priority);
			model[key] = priority;
			break;
		case 1: {
			auto it = model.find(key);
			bool better = it == model.end() || priority < it->second;
			assert(queue.pushIfBetter(key, priority) == better);
			if (better) model[key] = priority;
			break;
		}
		case 2:
			assert(queue.erase(key) == (model.erase(key) == 1));
			break;
		default:
			if (!model.empty()) {
				auto entry = queue.pop();
				auto best = std::min_element(model.begin(), model.end(),
					[](const auto& a, const auto& b) { return a.second < b.second; });
				assert(entry.priority == best->second);
				assert(model.at(entry.key) == entry.priority);
				model.erase(entry.key);
			}
		}
		assert(queue.size() == model.size());
		if (model.count(key)) assert(queue.priority(key) == model[key]);
	}
}

int main() {
	testPriorityQueueSorts();
	testPriorityQueueEmptyThrows();
	testIndexedQueueAgainstModel();
	std::puts("PriorityQueue: ok");
}
