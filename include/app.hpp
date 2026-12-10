#pragma once
#include <string>
#include <vector>
#include <filesystem>

struct ConsoleLine {
    std::string text;
    int kind = 0; // 0 info, 1 success, 2 error
};

class App {
public:
    void Draw();
private:
    void DrawTopBar();
    void DrawSidebar();
    void DrawEditor();
    void DrawConsole();
    void ExecuteCurrent();
    void LoadScript();
    void SaveScript();
    void AddLog(std::string text, int kind = 0);

    std::string source_ =
        "-- Welcome to Lunyx Executor\n"
        "-- This build runs Luau in a local sandbox.\n\n"
        "print(\"Hello from Lunyx!\")\n";
    std::string currentFile_ = "untitled.luau";
    std::vector<std::string> tabs_{"untitled.luau"};
    std::vector<ConsoleLine> console_;
    bool consoleOpen_ = true;
    bool sidebarOpen_ = true;
    bool showAbout_ = false;
    bool autoScroll_ = true;
    bool hasRun_ = false;
    float editorFontScale_ = 1.0f;
};
