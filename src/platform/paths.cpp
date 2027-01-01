#include "platform/paths.h"

#include <windows.h>
#include <stdexcept>

std::filesystem::path Paths::ExecutableDirectory() {
    wchar_t buffer [MAX_PATH];

    DWORD length = GetModuleFileNameW(nullptr, buffer, MAX_PATH);

    if (length == 0 || length == MAX_PATH) {
        throw std::runtime_error("Failed to retrieve executable path");
    }

    return std::filesystem::path(buffer).parent_path();
}