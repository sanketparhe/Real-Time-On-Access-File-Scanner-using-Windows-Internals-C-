#pragma once
#include <string>
#include "SignatureDB.h"

class Scanner {
public:
    Scanner(const std::string& sigFile);
    void scanFile(const std::string& path);

private:
    SignatureDB sigDB;
};
