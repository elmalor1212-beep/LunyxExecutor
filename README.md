# Lunyx Executor — Windows source project

A polished Dear ImGui desktop workbench with a real embedded Luau compiler/runtime, script editor, file open/save dialogs, Run button (F5), and output/error console.

## Important execution boundary

This project executes Luau **inside its own local runtime**. It does not attach to, inject into, or execute code inside the Roblox client. Roblox-specific globals such as `game`, `workspace`, and `Instance` are therefore not available. The included runtime is useful for testing ordinary Luau syntax and standalone logic.

## Requirements

- Windows 10/11
- Visual Studio 2022 with **Desktop development with C++**
- CMake 3.24+
- Git
- Internet access on the first configure/build (CMake downloads GLFW, Dear ImGui, and Luau)

## Build

Open **x64 Native Tools Command Prompt for VS 2022**, then:

```bat
cd path\to\LunyxExecutor
cmake -S . -B build -A x64
cmake --build build --config Release
```

Executable output:

```text
build\Release\Lunyx Executor.exe
```

## Included

- Dark custom Dear ImGui interface
- Luau editor with multiline editing and tab indentation
- Open and Save dialogs for `.lua`, `.luau`, and text files
- Embedded Luau compilation and execution
- Captured `print()` output
- Runtime/compiler error display
- Clearable output console and auto-scroll
- New script and F5 execution shortcut

## Example

```lua
local total = 0
for i = 1, 5 do
    total += i
end
print("total:", total)
```

Press **Run** or **F5**. The console should show `total: 15`.


## Build a portable ZIP without installing developer tools locally

This repository includes `.github/workflows/build.yml`. To use GitHub's Windows build machine:

1. Upload this project folder to a GitHub repository.
2. Open the repository's **Actions** tab.
3. Select **Build Lunyx Executor** and choose **Run workflow** (or push to `main`).
4. When the run completes, download the `LunyxExecutor-Windows-Portable` artifact.

The resulting ZIP contains the Windows executable and README. The target PC does not need Visual Studio, CMake, Git, or a C++ compiler. The build machine still downloads and compiles the project's dependencies.
