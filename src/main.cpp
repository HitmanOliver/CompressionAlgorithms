#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <filesystem>
#include "ShannonFano.hpp"

namespace fs = std::filesystem;

int main(int argc, char* argv[]) {
    if (argc != 5) {
        std::cout << "Использование: " << argv[0] << " <-c|-d> <-sf|-hf> <входной_файл> <выходной_файл>\n";
        return 1;
    }

    std::string mode = argv[1];
    std::string algo = argv[2];
    std::string inPath = argv[3];
    std::string outPath = argv[4];

    std::ifstream inFile(inPath, std::ios::binary);
    if (!inFile.is_open()) {
        std::cerr << "Ошибка открытия входного файла: " << inPath << "\n";
        return 1;
    }

    std::ofstream outFile(outPath, std::ios::binary);
    if (!outFile.is_open()) {
        std::cerr << "Ошибка создания выходного файла: " << outPath << "\n";
        return 1;
    }

    auto startTime = std::chrono::high_resolution_clock::now();

    if (mode == "-c" && algo == "-sf") {
        DoShannonFanoEncode(inFile, outFile);
    } else if (mode == "-d" && algo == "-sf") {
        DoShannonFanoDecode(inFile, outFile);
    } else {
        std::cerr << "Неизвестные параметры режима или алгоритма.\n";
        return 1;
    }

    inFile.close();
    outFile.close();

    auto endTime = std::chrono::high_resolution_clock::now();
    std::chrono::duration<double, std::milli> elapsed = endTime - startTime;

    uint64_t inSize = fs::file_size(inPath);
    uint64_t outSize = fs::file_size(outPath);

    std::cout << "Готово за " << elapsed.count() << " мс.\n";
    std::cout << "Размер входного файла:  " << inSize << " байт\n";
    std::cout << "Размер выходного файла: " << outSize << " байт\n";
    if (mode == "-c" && outSize > 0) {
        std::cout << "Коэффициент сжатия:     " << static_cast<double>(inSize) / outSize << "\n";
    }

    return 0;
}
