#include <cassert>
#include <cmath>
#include <cstdio>
#include "BoxTower.hpp"

using namespace alg;

static bool near(double a, double b) { return std::fabs(a - b) < 1e-9; }

int main() {
	assert(tallestTower({}).empty() && towerHeight({}) == 0);

	assert(near(towerHeight({{0.5, 2, 2}, {0.4, 1, 1}}), 0.9));

	// A cube cannot stand on itself, so one cube is the best tower.
	auto cube = tallestTower({{2, 2, 2}});
	assert(cube.size() == 1 && near(towerHeight(cube), 2));

	// Classic example: box types 4x6x7, 1x2x3, 4x5x6, 10x12x32 give a tower of height 60.
	auto tower = tallestTower({{4, 6, 7}, {1, 2, 3}, {4, 5, 6}, {10, 12, 32}});
	assert(near(towerHeight(tower), 60));
	for (std::size_t i = 1; i < tower.size(); ++i) {
		assert(tower[i].length < tower[i - 1].length && tower[i].width < tower[i - 1].width);
	}
	std::puts("BoxTower: ok");
}
