#pragma once
#include <string>
#include <unordered_map>
#include <vector>

namespace alg {

// Code for each distinct byte: false = left branch (0), true = right branch (1).
using HuffmanCodes = std::unordered_map<unsigned char, std::vector<bool>>;

// Builds an optimal prefix code for the bytes of text, O(n + k log k) for k distinct bytes.
// A text with a single distinct byte gets the one-bit code {0}; an empty text gets no codes.
HuffmanCodes huffmanCoding(const std::string& text);

} // namespace alg
