#include "FrequencyAnalyzer.hpp"
#include <algorithm>
#include <array>

using namespace std;
using TAssosiatedArr = array<uint64_t, 256>;


void FillCharFreqArr(TCharFreqArr& arr, TAssosiatedArr& FreqsArr) {
    arr.clear();
    CharFreqArrElem arrElem; 
    for (int i = 0; i < 256; i++) {
        if (FreqsArr[i] != 0) {
            arrElem.symbCode = static_cast<uint8_t>(i);
            arrElem.freq = FreqsArr[i];
            arr.push_back(arrElem);
        }
    }
};

void CharFreqArrInit(TCharFreqArr& arr, ifstream& f) {
    TAssosiatedArr rawFreqs{};
    char ch;
    while (f.get(ch)) {
        rawFreqs[static_cast<uint8_t>(ch)]++;
    }
    FillCharFreqArr(arr, rawFreqs);
    sort(arr.begin(), arr.end(), [](CharFreqArrElem& a, CharFreqArrElem& b) {
        return a.freq > b.freq;
    });
};
