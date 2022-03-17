#include <cassert>
#include <cstdio>
#include "CoinsInGrid.hpp"

using namespace alg;

static int collected(const Grid& grid, const Path& path) {
	int sum = 0;
	for (const auto& cell : path) sum += grid[cell.y][cell.x];
	return sum;
}

int main() {
	assert(coinsDpGrid({}).empty() && getPath({}).empty());

	Grid single = {{5}};
	assert(coinsDpGrid(single)[0][0] == 5 && getPath(coinsDpGrid(single)).size() == 1);

	Grid grid = {
		{0, 3, 1, 1},
		{2, 0, 0, 4},
		{1, 5, 3, 1},
	};
	Grid dp = coinsDpGrid(grid);
	assert(dp[0][0] == 12);
	Path path = getPath(dp);
	assert(path.size() == 3 + 4 - 1 && collected(grid, path) == 12);
	assert((path.front() == Cords{0, 0} && path.back() == Cords{2, 3}));
	for (size_t i = 1; i < path.size(); ++i) { // every step goes one cell right or down
		assert((path[i].y - path[i - 1].y) + (path[i].x - path[i - 1].x) == 1);
	}

	Grid column = {{1}, {2}, {3}};
	assert(coinsDpGrid(column)[0][0] == 6 && getPath(coinsDpGrid(column)).size() == 3);
	Grid row = {{1, 2, 3}};
	assert(coinsDpGrid(row)[0][0] == 6 && getPath(coinsDpGrid(row)).size() == 3);
	std::puts("CoinsInGrid: ok");
}
