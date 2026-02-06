#include "SignatureDB.h"
#include <fstream>

void SignatureDB::load(const std::string& file) {
    std::ifstream in(file);
    std::string sig;

    while (getline(in, sig)) {
        if (!sig.empty())
            signatures.push_back(sig);
    }
}

bool SignatureDB::isMalicious(const std::string& data) {
    for (const auto& sig : signatures) {
        if (data.find(sig) != std::string::npos)
            return true;
    }
    return false;
}
