#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <filesystem>
#include "ShannonFano.hpp"
#include "Huffman.hpp"

using namespace std;
using namespace std;
namespace fs = filesystem;


int main(int argc, char* argv[]) {
    if (argc != 5) {
        cout << "Использование: " << argv[0] << " <-c|-d> <-sf|-hf> <входной_файл> <выходной_файл>\n";
        return 1;
    }

    string mode = argv[1];
    string algo = argv[2];
    string inPath = argv[3];
    string outPath = argv[4];

    ifstream inFile(inPath, ios::binary);
    if (!inFile.is_open()) {
        cerr << "Ошибка открытия входного файла: " << inPath << "\n";
        return 1;
    }

    ofstream outFile(outPath, ios::binary);
    if (!outFile.is_open()) {
        cerr << "Ошибка создания выходного файла: " << outPath << "\n";
        return 1;
    }

    auto startTime = chrono::high_resolution_clock::now();

    if (mode == "-c" && algo == "-sf") {
        DoShannonFanoEncode(inFile, outFile);
    } else if (mode == "-d" && algo == "-sf") {
        DoShannonFanoDecode(inFile, outFile);
    } else if (mode == "-c" && algo == "-hf") {
        DoHuffmanEncode(inFile, outFile);
    } else if (mode == "-d" && algo == "-hf") {
        DoHuffmanDecode(inFile, outFile);
    } else {
        cerr << "Неизвестные параметры. Режим: -c|-d, алгоритм: -sf|-hf\n";
        return 1;
    }

    inFile.close();
    outFile.close();

    auto endTime = chrono::high_resolution_clock::now();
    chrono::duration<double, milli> elapsed = endTime - startTime;

    uint64_t inSize = fs::file_size(inPath);
    uint64_t outSize = fs::file_size(outPath);

    cout << "Алгоритм: " << (algo == "-sf" ? "Шеннон-Фано" : "Хаффман") << "\n";
    cout << "Время работы:           " << elapsed.count() << " мс\n";
    cout << "Размер входного файла:  " << inSize << " байт\n";
    cout << "Размер выходного файла: " << outSize << " байт\n";
    if (mode == "-c" && outSize > 0) {
        cout << "Коэффициент сжатия:     " << static_cast<double>(inSize) / outSize << "\n";
    }

    return 0;
}
