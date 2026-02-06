#pragma once
#include <vector>
#include <string>

class SignatureDB {
public:
    void load(const std::string& file);
    bool isMalicious(const std::string& data);

private:
    std::vector<std::string> signatures;
};
