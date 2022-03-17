#include <cassert>
#include <cstdio>
#include "Parquet.hpp"

using alg::possibleParquetPatterns;

int main() {
	assert(possibleParquetPatterns(0, 4) == 0 && possibleParquetPatterns(3, 3) == 0);
	assert(possibleParquetPatterns(1, 2) == 1 && possibleParquetPatterns(1, 3) == 0);
	assert(possibleParquetPatterns(2, 2) == 2);
	assert(possibleParquetPatterns(2, 3) == 3 && possibleParquetPatterns(3, 2) == 3);
	assert(possibleParquetPatterns(3, 4) == 11 && possibleParquetPatterns(4, 4) == 36);
	assert(possibleParquetPatterns(2, 10) == 89); // Fibonacci numbers for 2 x n
	assert(possibleParquetPatterns(8, 8) == 12988816);
	assert(possibleParquetPatterns(1, 1000) == 1);
	std::puts("Parquet: ok");
}
