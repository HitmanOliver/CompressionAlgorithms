#pragma once
#include "FrequencyAnalyzer.hpp"

struct Node {
    std::uint8_t symbCode = 0;
    Node* left = nullptr;
    Node* right = nullptr;
};

using PrefixTree = Node*;

// Shannon-Fano prefix tree
void BuildSFPrefixTree(PrefixTree& root, TCharFreqArr& arr, int left, int right);
// Huffman prefix tree
void BuildHuffmanPrefixTree(PrefixTree& root, const TCharFreqArr& arr);

void DeletePrefixTree(PrefixTree& root);





