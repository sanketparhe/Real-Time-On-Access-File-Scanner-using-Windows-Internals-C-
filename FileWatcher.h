#pragma once
#include <string>
#include <windows.h>
#include "Scanner.h"

class FileWatcher {
public:
    FileWatcher(const std::string& folderPath, Scanner& scanner);
    void start();

private:
    std::string folder;
    Scanner& scanner;
};
