#pragma once
#include <string>
bool OpenFileDialog(std::string& path);
bool SaveFileDialog(std::string& path);
bool ReadTextFile(const std::string& path, std::string& content);
bool WriteTextFile(const std::string& path, const std::string& content);
