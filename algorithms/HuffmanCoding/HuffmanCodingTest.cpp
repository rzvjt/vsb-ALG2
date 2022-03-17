#include <cassert>
#include <cstdio>
#include <string>
#include "HuffmanCoding.hpp"

using namespace alg;

static std::size_t encodedLength(const std::string& text, const HuffmanCodes& codes) {
	std::size_t bits = 0;
	for (char c : text) bits += codes.at(static_cast<unsigned char>(c)).size();
	return bits;
}

static bool prefixFree(const HuffmanCodes& codes) {
	for (const auto& [a, codeA] : codes)
		for (const auto& [b, codeB] : codes)
			if (a != b && codeA.size() <= codeB.size() &&
			    std::equal(codeA.begin(), codeA.end(), codeB.begin()))
				return false;
	return true;
}

int main() {
	assert(huffmanCoding("").empty());

	HuffmanCodes single = huffmanCoding("aaaa");
	assert(single.size() == 1 && single.at('a') == std::vector<bool>{false});

	// Frequencies 45, 13, 12, 16, 9, 5: the textbook example, optimal cost 224 bits.
	std::string text = std::string(45, 'a') + std::string(13, 'b') + std::string(12, 'c') +
	                   std::string(16, 'd') + std::string(9, 'e') + std::string(5, 'f');
	HuffmanCodes codes = huffmanCoding(text);
	assert(codes.size() == 6 && prefixFree(codes));
	assert(encodedLength(text, codes) == 224);

	std::string bytes;
	for (int i = 0; i < 256; ++i) bytes.push_back(static_cast<char>(i));
	HuffmanCodes all = huffmanCoding(bytes);
	assert(all.size() == 256 && prefixFree(all) && encodedLength(bytes, all) == 256 * 8);
	std::puts("HuffmanCoding: ok");
}
