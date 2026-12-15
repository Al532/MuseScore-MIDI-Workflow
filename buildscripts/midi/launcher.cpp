#include <windows.h>
#include <shellapi.h>
#include <filesystem>

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR arguments, int)
{
    wchar_t path[32768];
    const DWORD length = GetModuleFileNameW(nullptr, path, ARRAYSIZE(path));
    if (length && length < ARRAYSIZE(path)) {
        const auto executable = std::filesystem::path(path).parent_path() / L"bin" / L"MuseScore4.exe";
        const auto result = ShellExecuteW(nullptr, L"open", executable.c_str(), arguments, nullptr, SW_SHOWNORMAL);
        if (reinterpret_cast<INT_PTR>(result) > 32) {
            return 0;
        }
    }
    MessageBoxW(nullptr, L"Cannot start bin\\MuseScore4.exe. Extract the entire ZIP first.",
                L"MuseScore MIDI Workflow", MB_ICONERROR);
    return 1;
}
