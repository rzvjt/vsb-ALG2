#include <algorithm>
#include <cstddef>
#include <numeric>
#include "BoxTower.hpp"

namespace alg {
namespace {

// Each box type gives three orientations, one per choice of height.
std::vector<Box> orientations(const std::vector<Box>& boxTypes) {
	std::vector<Box> result;
	result.reserve(boxTypes.size() * 3);
	auto add = [&result](double height, double a, double b) {
		result.push_back({height, std::max(a, b), std::min(a, b)});
	};
	for (const Box& box : boxTypes) {
		add(box.height, box.length, box.width);
		add(box.length, box.height, box.width);
		add(box.width, box.height, box.length);
	}
	return result;
}

bool fitsOn(const Box& top, const Box& bottom) {
	return top.length < bottom.length && top.width < bottom.width;
}

} // namespace

std::vector<Box> tallestTower(const std::vector<Box>& boxTypes) {
	std::vector<Box> boxes = orientations(boxTypes);
	if (boxes.empty()) return {};
	// Sorted by decreasing length, a box can only stand on boxes that come before it.
	std::sort(boxes.begin(), boxes.end(), [](const Box& a, const Box& b) { return a.length > b.length; });

	const std::size_t n = boxes.size();
	const std::size_t none = n;
	// best[i]: height of the tallest tower whose bottom box is boxes[i]; above[i]: next box up.
	std::vector<double> best(n);
	std::vector<std::size_t> above(n, none);
	for (std::size_t i = n; i-- > 0;) {
		best[i] = boxes[i].height;
		for (std::size_t j = i + 1; j < n; ++j) {
			if (fitsOn(boxes[j], boxes[i]) && boxes[i].height + best[j] > best[i]) {
				best[i] = boxes[i].height + best[j];
				above[i] = j;
			}
		}
	}

	std::vector<Box> tower;
	std::size_t bottom = static_cast<std::size_t>(std::max_element(best.begin(), best.end()) - best.begin());
	for (std::size_t i = bottom; i != none; i = above[i]) {
		tower.push_back(boxes[i]);
	}
	return tower;
}

double towerHeight(const std::vector<Box>& tower) {
	return std::accumulate(tower.begin(), tower.end(), 0.0,
		[](double sum, const Box& box) { return sum + box.height; });
}

} // namespace alg
