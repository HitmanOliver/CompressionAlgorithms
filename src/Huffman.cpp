#include "Huffman.hpp"
#include "ShannonFano.hpp" 
#include <queue>
#include <vector>
#include <utility>
#include <functional>

using HeapElem = std::pair<uint64_t, PrefixTree>;

void BuildHuffmanPrefixTree(PrefixTree& root, const TCharFreqArr& arr) {
    if (arr.empty()) {
        root = nullptr;
        return;
    }

    std::priority_queue<HeapElem, std::vector<HeapElem>, std::greater<HeapElem>> minHeap;

    for (const auto& elem : arr) {
        PrefixTree leaf = new Node{elem.symbCode};
        minHeap.push({elem.freq, leaf});
    }

    while (minHeap.size() > 1) {
        HeapElem firstMin = minHeap.top();
        minHeap.pop();

        HeapElem secondMin = minHeap.top();
        minHeap.pop();

        PrefixTree parent = new Node();
        parent->left = firstMin.second;
        parent->right = secondMin.second;

        minHeap.push({firstMin.first + secondMin.first, parent});
    }

    root = minHeap.top().second;
}

void DoHuffmanEncode(std::ifstream& textFile, std::ofstream& outBinFile) {
    TCharFreqArr freqArray;
    CharFreqArrInit(freqArray, textFile);
    if (freqArray.empty()) return;

    PrefixTree root = nullptr;
    BuildHuffmanPrefixTree(root, freqArray);

    EncodingMap map;
    EncodingMapInit(map, root, "");
    DeletePrefixTree(root);

    WriteHeader(freqArray, outBinFile);
    WriteData(map, textFile, outBinFile);
}

void DoHuffmanDecode(std::ifstream& binFile, std::ofstream& outTextFile) {
    TCharFreqArr freqArray;
    uint64_t totalSymbols = ReadHeader(freqArray, binFile);
    if (totalSymbols == 0) return;

    PrefixTree root = nullptr;
    BuildHuffmanPrefixTree(root, freqArray);

    if (root->left == nullptr && root->right == nullptr) {
        for (uint64_t i = 0; i < totalSymbols; i++) {
            outTextFile.put(static_cast<char>(root->symbCode));
        }
        DeletePrefixTree(root);
        return;
    }

    PrefixTree curr = root;
    uint64_t decodedCount = 0;
    char byteChar;

    while (decodedCount < totalSymbols && binFile.get(byteChar)) {
        uint8_t byte = static_cast<uint8_t>(byteChar);
        for (int bitPos = 7; bitPos >= 0 && decodedCount < totalSymbols; bitPos--) {
            bool bit = (byte >> bitPos) & 1;
            if (bit == 1) curr = curr->right;
			else curr = curr->left;
            if (curr->left == nullptr && curr->right == nullptr) {
                outTextFile.put(static_cast<char>(curr->symbCode));
                decodedCount++;
                curr = root;
            }
        }
    }

    DeletePrefixTree(root);
}
