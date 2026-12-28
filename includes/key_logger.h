#pragma once
#include <string>

// Independent of KeycastConfig.enabled / showMouse.
// Logs every key / mouse event to keycast_log.txt in UTF-8.
void InitKeyLogger();
void ShutdownKeyLogger();
void LogKeyEvent(const std::wstring &text);
// Flushes buffered events once the 3 second flush interval has elapsed.
void FlushKeyLoggerIfDue();
// Reopens the log file if the configured log directory has changed.
void ReopenKeyLoggerIfPathChanged();
