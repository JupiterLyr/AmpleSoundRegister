#include <windows.h>
#include <objbase.h>

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <string>
#include <system_error>
#include <vector>

namespace {
constexpr char kPayloadMarker[] = "ASREG_ZIP_PAYLOAD_V1\n";

void showError(const std::wstring& message) {
    MessageBoxW(nullptr, message.c_str(), L"", MB_OK | MB_ICONERROR);
}

bool runProcess(const std::wstring& commandLine, const std::wstring& workingDirectory,
                DWORD* exitCode = nullptr, bool hideWindow = false) {
    std::vector<wchar_t> mutableCommand(commandLine.begin(), commandLine.end());
    mutableCommand.push_back(L'\0');

    STARTUPINFOW startupInfo{};
    startupInfo.cb = sizeof(startupInfo);
    if (hideWindow) {
        startupInfo.dwFlags = STARTF_USESHOWWINDOW;
        startupInfo.wShowWindow = SW_HIDE;
    }
    PROCESS_INFORMATION processInfo{};
    const DWORD creationFlags = hideWindow ? CREATE_NO_WINDOW : 0;
    const BOOL created = CreateProcessW(
        nullptr,
        mutableCommand.data(),
        nullptr,
        nullptr,
        FALSE,
        creationFlags,
        nullptr,
        workingDirectory.empty() ? nullptr : workingDirectory.c_str(),
        &startupInfo,
        &processInfo);
    if (!created)
        return false;

    WaitForSingleObject(processInfo.hProcess, INFINITE);
    DWORD processExitCode = 1;
    GetExitCodeProcess(processInfo.hProcess, &processExitCode);
    CloseHandle(processInfo.hThread);
    CloseHandle(processInfo.hProcess);
    if (exitCode)
        *exitCode = processExitCode;
    return true;
}

std::wstring powerShellQuote(const std::wstring& value) {
    std::wstring escaped;
    escaped.reserve(value.size() + 2);
    escaped.push_back(L'\'');
    for (const wchar_t character : value) {
        if (character == L'\'')
            escaped.push_back(L'\'');
        escaped.push_back(character);
    }
    escaped.push_back(L'\'');
    return escaped;
}

std::wstring executablePath() {
    std::vector<wchar_t> buffer(MAX_PATH);
    for (;;) {
        const DWORD length = GetModuleFileNameW(nullptr, buffer.data(),
                                                static_cast<DWORD>(buffer.size()));
        if (length == 0)
            return {};
        if (length < buffer.size() - 1)
            return std::wstring(buffer.data(), length);
        buffer.resize(buffer.size() * 2);
    }
}

std::wstring uniqueExtractionDirectory() {
    std::vector<wchar_t> buffer(MAX_PATH);
    const DWORD length = GetTempPathW(static_cast<DWORD>(buffer.size()), buffer.data());
    if (length == 0 || length >= buffer.size())
        return {};

    std::wstring tempDirectory(buffer.data(), length);
    while (!tempDirectory.empty() &&
           (tempDirectory.back() == L'\\' || tempDirectory.back() == L'/')) {
        tempDirectory.pop_back();
    }

    const std::wstring root = tempDirectory + L"\\AmpleSoundRegister";
    CreateDirectoryW(root.c_str(), nullptr);

    GUID guid{};
    if (CoCreateGuid(&guid) != S_OK)
        return {};
    wchar_t guidBuffer[64]{};
    if (StringFromGUID2(guid, guidBuffer, 64) == 0)
        return {};

    std::wstring guidString(guidBuffer);
    guidString.erase(std::remove(guidString.begin(), guidString.end(), L'{'), guidString.end());
    guidString.erase(std::remove(guidString.begin(), guidString.end(), L'}'), guidString.end());
    return root + L"\\" + guidString;
}
} // namespace

int WINAPI wWinMain(HINSTANCE, HINSTANCE, PWSTR, int) {
    const std::wstring selfPath = executablePath();
    if (selfPath.empty()) {
        showError(L"Unable to locate the launcher executable.");
        return 1;
    }

    std::ifstream input(std::filesystem::path(selfPath), std::ios::binary);
    if (!input) {
        showError(L"Unable to read the launcher executable.");
        return 1;
    }
    const std::vector<char> packageBytes((std::istreambuf_iterator<char>(input)),
                                         std::istreambuf_iterator<char>());

    constexpr size_t markerLength = sizeof(kPayloadMarker) - 1;
    size_t markerPosition = std::string::npos;
    if (packageBytes.size() >= markerLength) {
        for (size_t end = packageBytes.size(); end >= markerLength; --end) {
            const size_t start = end - markerLength;
            if (std::memcmp(packageBytes.data() + start, kPayloadMarker, markerLength) == 0) {
                markerPosition = start;
                break;
            }
            if (end == markerLength)
                break;
        }
    }
    if (markerPosition == std::string::npos) {
        showError(L"The embedded application package is missing.");
        return 1;
    }

    const std::wstring extractionDirectory = uniqueExtractionDirectory();
    if (extractionDirectory.empty() || !CreateDirectoryW(extractionDirectory.c_str(), nullptr)) {
        showError(L"Unable to create the temporary application directory.");
        return 1;
    }

    const std::filesystem::path extractionPath(extractionDirectory);
    const std::filesystem::path zipPath = extractionPath / L"package.zip";
    {
        std::ofstream zipFile(zipPath, std::ios::binary);
        if (!zipFile) {
            showError(L"Unable to write the temporary application package.");
            std::filesystem::remove_all(extractionPath);
            return 1;
        }
        zipFile.write(packageBytes.data() + markerPosition + markerLength,
                      static_cast<std::streamsize>(packageBytes.size() - markerPosition - markerLength));
    }

    const std::wstring zipFileString = zipPath.wstring();
    const std::wstring extractionString = extractionPath.wstring();
    const std::wstring extractionCommand =
        L"powershell.exe -NoLogo -NoProfile -NonInteractive -ExecutionPolicy Bypass -Command "
        L"\"Expand-Archive -LiteralPath " + powerShellQuote(zipFileString) +
        L" -DestinationPath " + powerShellQuote(extractionString) + L" -Force\"";
    DWORD extractionExitCode = 1;
    if (!runProcess(extractionCommand, extractionString, &extractionExitCode, true) ||
        extractionExitCode != 0) {
        showError(L"Unable to extract the application package.");
        std::filesystem::remove_all(extractionPath);
        return 1;
    }

    const std::filesystem::path applicationPath = extractionPath / L"AmpleSoundRegister.exe";
    if (!std::filesystem::exists(applicationPath)) {
        showError(L"The packaged application executable is missing.");
        std::filesystem::remove_all(extractionPath);
        return 1;
    }

    DWORD applicationExitCode = 1;
    const std::wstring applicationCommand = L"\"" + applicationPath.wstring() + L"\"";
    const bool started = runProcess(applicationCommand, extractionString, &applicationExitCode);
    std::error_code cleanupError;
    std::filesystem::remove_all(extractionPath, cleanupError);

    if (!started) {
        showError(L"Unable to start Ample Sound Register.");
        return 1;
    }
    return static_cast<int>(applicationExitCode);
}
