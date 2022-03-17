#include <cassert>
#include <cstdio>
#include "NQueen.hpp"

using namespace alg;

int main() {
	// Known counts: all solutions and distinct up to rotation/reflection.
	const size_t total[] = {0, 1, 0, 0, 2, 10, 4, 40, 92, 352};
	const size_t distinct[] = {0, 1, 0, 0, 1, 2, 1, 6, 12, 46};
	for (size_t n = 0; n < 10; ++n) {
		Solutions solutions = nQueen(n);
		assert(solutions.size() == total[n]);
		assert(getDistinct(solutions).size() == distinct[n]);
	}

	// Each solution lists the queen's row per column; no two queens may attack each other.
	for (const auto& sol : nQueen(8)) {
		for (size_t a = 0; a < sol.size(); ++a) {
			for (size_t b = a + 1; b < sol.size(); ++b) {
				size_t rowGap = sol[a] > sol[b] ? sol[a] - sol[b] : sol[b] - sol[a];
				assert(rowGap != 0 && rowGap != b - a);
			}
		}
	}
	std::puts("NQueen: ok");
}
