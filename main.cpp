#include "FileWatcher.h"
#include "Scanner.h"
#include <iostream>

int main() {
    Scanner scanner("signatures.txt");
    FileWatcher watcher("C:\\WatchFolder", scanner);

    std::cout << "Monitoring folder for changes...\n";
    watcher.start();

    system("pause");
    return 0;
}
