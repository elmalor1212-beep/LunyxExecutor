#pragma once
#include <string>
#include <vector>

struct RuntimeResult {
    bool success = false;
    std::string output;
    std::string error;
};

RuntimeResult RunLuau(const std::string& source);
