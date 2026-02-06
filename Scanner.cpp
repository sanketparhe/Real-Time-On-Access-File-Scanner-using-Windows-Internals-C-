#include "Scanner.h"
#include <fstream>
#include <iostream>

Scanner::Scanner(const std::string& sigFile) {
    sigDB.load(sigFile);
}

void Scanner::scanFile(const std::string& path) {
    std::ifstream file(path, std::ios::binary);
    if (!file) return;

    std::string buffer(
        (std::istreambuf_iterator<char>(file)),
        std::istreambuf_iterator<char>());

    if (sigDB.isMalicious(buffer)) {
        std::cout << "[THREAT DETECTED] " << path << std::endl;
    }
}
