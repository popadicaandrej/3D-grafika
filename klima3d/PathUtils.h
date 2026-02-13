#ifndef PATHUTILS_H
#define PATHUTILS_H

#include <string>
#include <windows.h>
#include <shlwapi.h>

#pragma comment(lib, "shlwapi.lib")

inline std::string getExecutableDirectory() {
    wchar_t path[MAX_PATH];
    DWORD length = GetModuleFileNameW(NULL, path, MAX_PATH);
    if (length == 0 || length == MAX_PATH) {
        return "";
    }
    
    PathRemoveFileSpecW(path);
    
    int size_needed = WideCharToMultiByte(CP_UTF8, 0, path, -1, NULL, 0, NULL, NULL);
    if (size_needed <= 0) {
        return "";
    }
    
    std::string result(size_needed - 1, 0);
    WideCharToMultiByte(CP_UTF8, 0, path, -1, &result[0], size_needed, NULL, NULL);
    
    return result;
}

inline std::string getAssetsDirectory() {
    std::string exeDir = getExecutableDirectory();
    if (exeDir.empty()) {
        return "";
    }
    
    return exeDir + "\\assets";
}

#endif

