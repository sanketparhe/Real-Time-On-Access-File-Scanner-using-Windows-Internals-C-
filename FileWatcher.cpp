#include "FileWatcher.h"
#include <iostream>

FileWatcher::FileWatcher(const std::string& folderPath, Scanner& sc)
    : folder(folderPath), scanner(sc) {}

void FileWatcher::start() {
    HANDLE hDir = CreateFileA(
        folder.c_str(),
        FILE_LIST_DIRECTORY,
        FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
        NULL,
        OPEN_EXISTING,
        FILE_FLAG_BACKUP_SEMANTICS,
        NULL
    );

    if (hDir == INVALID_HANDLE_VALUE) {
        std::cerr << "Failed to open directory.\n";
        return;
    }

    char buffer[4096];
    DWORD bytesReturned;

    while (true) {
        if (!ReadDirectoryChangesW(
                hDir,
                buffer,
                sizeof(buffer),
                TRUE,
                FILE_NOTIFY_CHANGE_FILE_NAME |
                FILE_NOTIFY_CHANGE_LAST_WRITE,
                &bytesReturned,
                NULL,
                NULL)) {
            continue;
        }

        FILE_NOTIFY_INFORMATION* info =
            (FILE_NOTIFY_INFORMATION*)buffer;

        std::wstring filename(
            info->FileName,
            info->FileNameLength / sizeof(WCHAR)
        );

        std::string file(filename.begin(), filename.end());
        std::string fullPath = folder + "\\" + file;

        scanner.scanFile(fullPath);
    }
}
