#pragma once
#include <vector>
#include <cstdint>
#include <fstream>

struct CharFreqArrElem {
    std::uint8_t symbCode = 0;
    std::uint64_t freq = 0;
};

using TCharFreqArr = std::vector<CharFreqArrElem>;

// Initializing char frequency array from ifstream
void CharFreqArrInit(TCharFreqArr& arr, std::ifstream& file);
