#include <array>
#include <cstddef>
#include <utility>
#include "HuffmanCoding.hpp"
#include "../PriorityQueue/PriorityQueue.hpp"

namespace alg {
namespace {

// Tree stored in a vector and linked by indices, so nothing has to be freed by hand.
struct Node {
	unsigned char symbol;
	std::size_t left;
	std::size_t right;
};

constexpr std::size_t kNone = static_cast<std::size_t>(-1);

} // namespace

HuffmanCodes huffmanCoding(const std::string& text) {
	std::array<std::size_t, 256> frequency{};
	for (char c : text) {
		++frequency[static_cast<unsigned char>(c)];
	}

	std::vector<Node> nodes;
	PriorityQueue<std::size_t, std::size_t> queue; // node index, subtree frequency
	for (std::size_t symbol = 0; symbol < frequency.size(); ++symbol) {
		if (frequency[symbol]) {
			queue.push(nodes.size(), frequency[symbol]);
			nodes.push_back({static_cast<unsigned char>(symbol), kNone, kNone});
		}
	}

	HuffmanCodes codes;
	if (nodes.empty()) {
		return codes;
	}
	if (nodes.size() == 1) {
		codes[nodes[0].symbol] = {false};
		return codes;
	}

	while (queue.size() > 1) {
		auto low = queue.pop();
		auto high = queue.pop();
		queue.push(nodes.size(), low.priority + high.priority);
		nodes.push_back({0, low.value, high.value});
	}

	std::vector<std::pair<std::size_t, std::vector<bool>>> stack{{queue.pop().value, {}}};
	while (!stack.empty()) {
		auto [index, code] = std::move(stack.back());
		stack.pop_back();
		const Node& node = nodes[index];
		if (node.left == kNone) {
			codes[node.symbol] = std::move(code);
			continue;
		}
		std::vector<bool> rightCode = code;
		rightCode.push_back(true);
		code.push_back(false);
		stack.emplace_back(node.right, std::move(rightCode));
		stack.emplace_back(node.left, std::move(code));
	}
	return codes;
}

} // namespace alg
