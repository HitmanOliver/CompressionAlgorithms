#include "ShannonFano.hpp"

using namespace std;



void EncodingMapInit(EncodingMap& map, PrefixTree root, const string& code) {
	if (root == nullptr) return;
	if ((root -> left == nullptr) && (root -> right == nullptr)) {
		if (!(code.empty())) map[root -> symbCode] = code;
		else map[root -> symbCode] = "0";
		return;
	} 
	EncodingMapInit(map, root -> left, code + "0");
	EncodingMapInit(map, root -> right, code + "1");
};


void WriteHeader(TCharFreqArr& freqArr, std::ofstream& outBinFile) {
    uint16_t alphabetSize = static_cast<uint16_t>(freqArr.size());
    outBinFile.write(reinterpret_cast<const char*>(&alphabetSize), sizeof(alphabetSize));

    for (CharFreqArrElem elem : freqArr) {
        outBinFile.write(reinterpret_cast<const char*>(&elem.symbCode), sizeof(elem.symbCode));
        outBinFile.write(reinterpret_cast<const char*>(&elem.freq), sizeof(elem.freq));
    }
};

void WriteData(EncodingMap& map, ifstream& textFile, ofstream& outBinFile) {
	textFile.clear();
	textFile.seekg(0, ios::beg);
	uint8_t buff = 0;
	uint8_t bitCount = 0;
	char ch;
	string code;
	while (textFile.get(ch)) {
		code = map[static_cast<uint8_t>(ch)];
		for (char s: code) {
			if (bitCount == 8) {
				outBinFile.put(static_cast<char>(buff));
				buff = 0;
				bitCount = 0;
			}
			buff <<= 1; 
			if (s == '1') buff |= 1;
			bitCount++;
		}
	}
	if (bitCount > 0) {
        buff <<= (8 - bitCount);
        outBinFile.put(static_cast<char>(buff));
    }
};

uint64_t ReadHeader(TCharFreqArr& freqArr, std::ifstream& binFile) {
    freqArr.clear();
    uint16_t alphabetSize = 0;
    binFile.read(reinterpret_cast<char*>(&alphabetSize), sizeof(alphabetSize));

    uint64_t totalSymbols = 0;
    for (uint16_t i = 0; i < alphabetSize; i++) {
        CharFreqArrElem elem;
        binFile.read(reinterpret_cast<char*>(&elem.symbCode), sizeof(elem.symbCode));
        binFile.read(reinterpret_cast<char*>(&elem.freq), sizeof(elem.freq));
        freqArr.push_back(elem);
        totalSymbols += elem.freq;
    }
    return totalSymbols;
}

void DoShannonFanoDecode(std::ifstream& binFile, std::ofstream& outTextFile) {
    TCharFreqArr freqArray;
    uint64_t totalSymbols = ReadHeader(freqArray, binFile);
    if (totalSymbols == 0) return;

    PrefixTree root = nullptr;
    BuildSFPrefixTree(root, freqArray, 0, freqArray.size() - 1);

    PrefixTree curr = root;
    uint64_t decodedCount = 0;
    char byteChar;

    while (decodedCount < totalSymbols && binFile.get(byteChar)) {
        uint8_t byte = static_cast<uint8_t>(byteChar);
        for (int bitPos = 7; bitPos >= 0 && decodedCount < totalSymbols; bitPos--) {
            bool bit = (byte >> bitPos) & 1;
            if (bit == 1) curr = curr -> right;
			else curr = curr -> left;

            if (curr->left == nullptr && curr->right == nullptr) {
                outTextFile.put(static_cast<char>(curr->symbCode));
                decodedCount++;
                curr = root; 
            }
        }
    }
    DeleteSFPrefixTree(root);
}

void DoShannonFanoEncode(ifstream& textFile, ofstream& outBinFile) {
	string code = "";
	EncodingMap map;
	TCharFreqArr FreqArray;
	PrefixTree root = nullptr;
	CharFreqArrInit(FreqArray, textFile); 
	if (FreqArray.empty()) return;
	BuildSFPrefixTree(root, FreqArray, 0, FreqArray.size() - 1);
	EncodingMapInit(map, root, code);
	DeleteSFPrefixTree(root);
	WriteHeader(FreqArray, outBinFile);
	WriteData(map, textFile, outBinFile);
};
