#include <cstddef>
#include <algorithm>
#include <vector>
#include "Parquet.hpp"
#define D(A, B) ((A)*a + (B))

namespace alg {


size_t possibleParquetPatterns(size_t a, size_t b) {
	if (!a || !b || (a*b)%2) {
		return 0;
	}
	if (a < b) {
		std::swap(a, b);
	}
	size_t h = size_t{1} << b;
	std::vector<size_t> dp(a * h, 0);
	auto genMaskReach_ = [a, b, &dp](
			auto& gmr_,
			const size_t prevMask,
			size_t nextMask,
			const size_t idx,
			const size_t row) -> void {
		for (size_t i = idx; i < b; ++i) {
			if (prevMask & (size_t{1} << i)) {
				continue;
			}
			if (((i + 1) < b) && !(prevMask & (size_t{1} << (i + 1)))) {
				gmr_(gmr_, prevMask, nextMask, i + 2, row);
			}
			nextMask |= (size_t{1} << i);
		}
		dp[D(nextMask, row)] += (row ? dp[D(prevMask, row - 1)] : 1);
	};
	genMaskReach_(genMaskReach_, 0, 0, 0, 0);
	for (size_t i = 1; i < a; ++i) {
		for (size_t j = 0; j < h; ++j) {
			if (dp[D(j, i - 1)]) genMaskReach_(genMaskReach_, j, 0, 0, i);
		}
	}
	return dp[D(0, a - 1)];
}

} // namespace alg
