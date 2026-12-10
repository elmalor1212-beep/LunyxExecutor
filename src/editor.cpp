#include "app.hpp"
#include "runtime.hpp"
#include "platform.hpp"
#include <imgui.h>
#include <misc/cpp/imgui_stdlib.h>
#include <algorithm>

void App::AddLog(std::string text, int kind) {
    console_.push_back({std::move(text), kind});
    if (console_.size() > 1000) console_.erase(console_.begin(), console_.begin() + 100);
}
void App::ExecuteCurrent() {
    AddLog("> Running " + currentFile_, 0);
    RuntimeResult r = RunLuau(source_);
    if (!r.output.empty()) {
        size_t start = 0;
        while (start < r.output.size()) {
            size_t end = r.output.find('\\n', start);
            if (end == std::string::npos) end = r.output.size();
            AddLog(r.output.substr(start, end - start), 0);
            start = end + 1;
        }
    }
    if (r.success) AddLog("Execution finished successfully.", 1);
    else AddLog(r.error.empty() ? "Execution failed." : r.error, 2);
    hasRun_ = true;
}
void App::LoadScript() {
    std::string path;
    if (!OpenFileDialog(path)) return;
    std::string data;
    if (!ReadTextFile(path, data)) { AddLog("Could not read file: " + path, 2); return; }
    source_ = std::move(data);
    currentFile_ = path.substr(path.find_last_of("\\\\/") == std::string::npos ? 0 : path.find_last_of("\\\\/") + 1);
    if (std::find(tabs_.begin(), tabs_.end(), currentFile_) == tabs_.end()) tabs_.push_back(currentFile_);
    AddLog("Loaded " + path, 1);
}
void App::SaveScript() {
    std::string path;
    if (!SaveFileDialog(path)) return;
    if (!WriteTextFile(path, source_)) { AddLog("Could not save file: " + path, 2); return; }
    currentFile_ = path.substr(path.find_last_of("\\\\/") == std::string::npos ? 0 : path.find_last_of("\\\\/") + 1);
    AddLog("Saved " + path, 1);
}
void App::Draw() {
    ImGui::SetNextWindowPos(ImVec2(0,0), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImGui::GetIO().DisplaySize, ImGuiCond_Always);
    ImGui::Begin("LunyxRoot", nullptr, ImGuiWindowFlags_NoDecoration | ImGuiWindowFlags_NoMove | ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoSavedSettings);
    DrawTopBar();
    ImGui::Separator();
    const float sideW = sidebarOpen_ ? 205.0f : 0.0f;
    if (sidebarOpen_) {
        ImGui::BeginChild("Sidebar", ImVec2(sideW, -1), true);
        DrawSidebar();
        ImGui::EndChild();
        ImGui::SameLine();
    }
    ImGui::BeginChild("Workspace", ImVec2(0, -1), false);
    DrawEditor();
    if (consoleOpen_) DrawConsole();
    ImGui::EndChild();
    ImGui::End();
    if (showAbout_) {
        ImGui::OpenPopup("About Lunyx");
        showAbout_ = false;
    }
    if (ImGui::BeginPopupModal("About Lunyx", nullptr, ImGuiWindowFlags_AlwaysAutoResize)) {
        ImGui::TextUnformatted("Lunyx Executor");
        ImGui::TextUnformatted("Local Luau workbench  |  Version 1.0");
        ImGui::TextWrapped("Scripts execute in an isolated local Luau runtime. This application does not attach to or execute inside the Roblox client.");
        if (ImGui::Button("Close")) ImGui::CloseCurrentPopup();
        ImGui::EndPopup();
    }
}
void App::DrawTopBar() {
    ImGui::TextColored(ImVec4(0.72f,0.67f,1.0f,1), "LUNYX");
    ImGui::SameLine();
    ImGui::TextDisabled(" / THE BENCH");
    ImGui::SameLine(0, 28);
    if (ImGui::Button("Run  [F5]")) ExecuteCurrent();
    if (ImGui::IsKeyPressed(ImGuiKey_F5)) ExecuteCurrent();
    ImGui::SameLine();
    if (ImGui::Button("Open")) LoadScript();
    ImGui::SameLine();
    if (ImGui::Button("Save")) SaveScript();
    ImGui::SameLine();
    if (ImGui::Button(consoleOpen_ ? "Hide Console" : "Show Console")) consoleOpen_ = !consoleOpen_;
    ImGui::SameLine();
    if (ImGui::Button("About")) showAbout_ = true;
    ImGui::SameLine();
    ImGui::SetCursorPosX(ImGui::GetWindowWidth() - 190);
    ImGui::TextColored(ImVec4(0.40f,0.85f,0.65f,1), "● LOCAL RUNTIME");
}
void App::DrawSidebar() {
    ImGui::TextDisabled("WORKSPACE");
    ImGui::Spacing();
    if (ImGui::Selectable("  Editor", true)) {}
    if (ImGui::Selectable("  Console", false)) consoleOpen_ = true;
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextDisabled("CURRENT FILE");
    ImGui::TextWrapped("%s", currentFile_.c_str());
    ImGui::Spacing();
    if (ImGui::Button("New Script", ImVec2(-1, 0))) {
        source_.clear();
        currentFile_ = "untitled.luau";
        if (std::find(tabs_.begin(), tabs_.end(), currentFile_) == tabs_.end()) tabs_.push_back(currentFile_);
        AddLog("Created a new script.");
    }
    if (ImGui::Button("Load Script", ImVec2(-1, 0))) LoadScript();
    if (ImGui::Button("Save Script", ImVec2(-1, 0))) SaveScript();
    ImGui::Spacing();
    ImGui::Separator();
    ImGui::TextDisabled("RUNTIME");
    ImGui::BulletText("Luau");
    ImGui::BulletText("Local sandbox");
    ImGui::BulletText("No Roblox attach");
}
void App::DrawEditor() {
    ImGui::BeginChild("EditorPanel", ImVec2(0, consoleOpen_ ? -220 : 0), true);
    ImGui::Text("%s", currentFile_.c_str());
    ImGui::SameLine();
    ImGui::TextDisabled("  •  Luau");
    ImGui::SameLine(ImGui::GetWindowWidth() - 110);
    ImGui::TextDisabled("%zu chars", source_.size());
    ImGui::Separator();
    ImGui::PushFont(ImGui::GetFont());
    ImGui::InputTextMultiline("##source", &source_, ImVec2(-1, -1),
        ImGuiInputTextFlags_AllowTabInput | ImGuiInputTextFlags_CallbackResize,
        [](ImGuiInputTextCallbackData* data) {
            if (data->EventFlag == ImGuiInputTextFlags_CallbackResize) {
                auto* str = static_cast<std::string*>(data->UserData);
                str->resize(static_cast<size_t>(data->BufTextLen));
                data->Buf = str->data();
            }
            return 0;
        }, &source_);
    ImGui::PopFont();
    ImGui::EndChild();
}
void App::DrawConsole() {
    ImGui::BeginChild("ConsolePanel", ImVec2(0, 0), true);
    ImGui::TextUnformatted("OUTPUT");
    ImGui::SameLine();
    ImGui::TextDisabled("  %zu entries", console_.size());
    ImGui::SameLine(ImGui::GetWindowWidth() - 150);
    if (ImGui::SmallButton("Clear")) console_.clear();
    ImGui::SameLine();
    ImGui::Checkbox("Auto-scroll", &autoScroll_);
    ImGui::Separator();
    ImGui::BeginChild("ConsoleScroll", ImVec2(0, 0), false);
    for (const auto& line : console_) {
        ImVec4 color = line.kind == 1 ? ImVec4(0.40f,0.85f,0.65f,1) :
                       line.kind == 2 ? ImVec4(1.0f,0.38f,0.40f,1) :
                                        ImVec4(0.75f,0.79f,0.88f,1);
        ImGui::PushStyleColor(ImGuiCol_Text, color);
        ImGui::TextWrapped("%s", line.text.c_str());
        ImGui::PopStyleColor();
    }
    if (autoScroll_ && ImGui::GetScrollY() >= ImGui::GetScrollMaxY() - 8.0f) ImGui::SetScrollHereY(1.0f);
    ImGui::EndChild();
    ImGui::EndChild();
}
