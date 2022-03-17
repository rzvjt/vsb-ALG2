#pragma once
#include <cstddef>
#include <vector>

namespace alg {

using Solutions = std::vector<std::vector<size_t>>;

Solutions nQueen(const size_t& dim);
Solutions getDistinct(const Solutions& sols);

} // namespace alg
