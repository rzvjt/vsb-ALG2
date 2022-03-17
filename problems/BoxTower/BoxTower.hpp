#pragma once
#include <vector>

namespace alg {

// In the input any dimension can serve as the height. In the returned tower each box is
// oriented: height is vertical and length >= width describe its base.
struct Box {
	double height;
	double length;
	double width;
};

// Tallest tower that can be built from the given box types, each usable any number of times
// and in any rotation. A box can only stand on a box whose base is strictly larger in both
// dimensions. Returns the boxes from bottom to top, O(n^2) for n box types.
std::vector<Box> tallestTower(const std::vector<Box>& boxTypes);

double towerHeight(const std::vector<Box>& tower);

} // namespace alg
