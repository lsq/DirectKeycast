// src/key_logger.cpp
#include "key_logger.h"
#include "config.h"  // for GetLogFilePath()
#include "globals.h" // for KeycastConfig logging settings
#include <chrono>
#include <filesystem>
#include <fstream>
#include <mutex>
#include <windows.h>

namespace
{
std::ofstream g_logFile;
std::mutex g_logMutex;
std::filesystem::path g_currentLogPath;
int g_pendingWrites = 0;
std::chrono::steady_clock::time_point g_lastFlush = std::chrono::steady_clock::now();

constexpr int kFlushEveryNWrites = 20;                   // flush after N buffered events
constexpr auto kFlushInterval = std::chrono::seconds(3); // or after this much time elapses

std::string ToUtf8(const std::wstring &text)
{
    if (text.empty())
    {
        return {};
    }
    const int size = WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), nullptr, 0, nullptr, nullptr);
    if (size <= 0)
    {
        return {};
    }
    std::string out(static_cast<size_t>(size), '\0');
    if (WideCharToMultiByte(CP_UTF8, 0, text.data(), static_cast<int>(text.size()), out.data(), size, nullptr, nullptr) <= 0)
    {
        return {};
    }
    return out;
}

void FlushIfDue_Locked()
{
    const auto now = std::chrono::steady_clock::now();
    if (g_pendingWrites >= kFlushEveryNWrites || (now - g_lastFlush) >= kFlushInterval)
    {
        if (g_logFile.is_open())
        {
            g_logFile.flush();
        }
        g_pendingWrites = 0;
        g_lastFlush = now;
    }
}

std::wstring Timestamp()
{
    SYSTEMTIME st;
    GetLocalTime(&st);
    wchar_t buf[32];
    swprintf_s(buf, L"%04d-%02d-%02d %02d:%02d:%02d.%03d", st.wYear, st.wMonth, st.wDay, st.wHour, st.wMinute, st.wSecond, st.wMilliseconds);
    return buf;
}

void CloseLogFile_Locked()
{
    if (g_logFile.is_open())
    {
        g_logFile.flush();
        g_logFile.close();
    }
    g_pendingWrites = 0;
}

void OpenLogFile_Locked()
{
    const auto path = GetLogFilePath(); // resolves exe-dir vs config-dir based on config
    if (g_logFile.is_open() && path == g_currentLogPath)
    {
        return; // already open at the right location
    }
    CloseLogFile_Locked();
    g_currentLogPath = path;
    g_lastFlush = std::chrono::steady_clock::now();
    g_logFile.clear();
    // Use a decently sized stream buffer so writes coalesce in memory before hitting disk.
    g_logFile.open(path, std::ios::app);
}

void SyncKeyLoggerWithConfig_Locked()
{
    if (!::KeycastConfig.logEnabled)
    {
        CloseLogFile_Locked();
        return;
    }
    OpenLogFile_Locked();
}
} // namespace

void InitKeyLogger()
{
    std::lock_guard<std::mutex> lock(g_logMutex);
    SyncKeyLoggerWithConfig_Locked();
}

void ShutdownKeyLogger()
{
    std::lock_guard<std::mutex> lock(g_logMutex);
    CloseLogFile_Locked();
}

void FlushKeyLoggerIfDue()
{
    std::lock_guard<std::mutex> lock(g_logMutex);
    if (!::KeycastConfig.logEnabled)
    {
        return;
    }
    if (g_logFile.is_open() && g_pendingWrites > 0 && (std::chrono::steady_clock::now() - g_lastFlush) >= kFlushInterval)
    {
        g_logFile.flush();
        g_pendingWrites = 0;
        g_lastFlush = std::chrono::steady_clock::now();
    }
}

// Call this whenever the logging settings change at runtime (from settings UI or hotkey).
void SyncKeyLoggerWithConfig()
{
    std::lock_guard<std::mutex> lock(g_logMutex);
    SyncKeyLoggerWithConfig_Locked();
}

void LogKeyEvent(const std::wstring &text)
{
    if (text.empty() || !::KeycastConfig.logEnabled)
    {
        return;
    }
    std::lock_guard<std::mutex> lock(g_logMutex);
    if (!g_logFile.is_open())
    {
        return;
    }
    const std::string line = ToUtf8(L"[" + Timestamp() + L"] " + text + L"\n");
    if (!line.empty())
    {
        g_logFile.write(line.data(), static_cast<std::streamsize>(line.size()));
    }
    ++g_pendingWrites;
    FlushIfDue_Locked();
}
