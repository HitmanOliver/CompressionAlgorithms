#pragma once
#include <fstream>
#include "PrefixTree.hpp"
#include "FrequencyAnalyzer.hpp"

void DoHuffmanEncode(std::ifstream& textFile, std::ofstream& outBinFile);
void DoHuffmanDecode(std::ifstream& binFile, std::ofstream& outTextFile);
