#include "platform.hpp"
#include <fstream>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#include <commdlg.h>
#endif

bool OpenFileDialog(std::string& path) {
#ifdef _WIN32
    char file[MAX_PATH] = {};
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Luau files (*.luau;*.lua)\\0*.luau;*.lua\\0Text files (*.txt)\\0*.txt\\0All files (*.*)\\0*.*\\0";
    ofn.Flags = OFN_FILEMUSTEXIST | OFN_PATHMUSTEXIST;
    if (GetOpenFileNameA(&ofn)) { path = file; return true; }
#endif
    return false;
}
bool SaveFileDialog(std::string& path) {
#ifdef _WIN32
    char file[MAX_PATH] = {};
    if (!path.empty()) strncpy_s(file, path.c_str(), _TRUNCATE);
    OPENFILENAMEA ofn{};
    ofn.lStructSize = sizeof(ofn);
    ofn.lpstrFile = file;
    ofn.nMaxFile = MAX_PATH;
    ofn.lpstrFilter = "Luau files (*.luau)\\0*.luau\\0Lua files (*.lua)\\0*.lua\\0All files (*.*)\\0*.*\\0";
    ofn.lpstrDefExt = "luau";
    ofn.Flags = OFN_PATHMUSTEXIST | OFN_OVERWRITEPROMPT;
    if (GetSaveFileNameA(&ofn)) { path = file; return true; }
#endif
    return false;
}
bool ReadTextFile(const std::string& path, std::string& content) {
    std::ifstream in(path, std::ios::binary);
    if (!in) return false;
    content.assign(std::istreambuf_iterator<char>(in), std::istreambuf_iterator<char>());
    return true;
}
bool WriteTextFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary);
    if (!out) return false;
    out.write(content.data(), static_cast<std::streamsize>(content.size()));
    return out.good();
}
