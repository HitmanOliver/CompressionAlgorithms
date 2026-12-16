#pragma once
#include "PrefixTree.hpp"
#include "FrequencyAnalyzer.hpp"
#include <string>
#include <array>

struct EncodingMapElem {
	std::string code;
};

//  string elem is a binary code;
using EncodingMap = std::array<std::string, 256>;

void DoShannonFanoEncode(std::ifstream& textFile, std::ofstream& outBinFile);
void DoShannonFanoDecode(std::ifstream& binFile, std::ofstream& outTextFile);
