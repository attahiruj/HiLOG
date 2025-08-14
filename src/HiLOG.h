/**
 * @file HiLOG.h
 * @author Attahiru Jibril (attahiruj@gmail.com)
 * @brief Light weight Logging library for Arduino
 * @version 0.1
 * @date 2025-08-14
 *
 * @copyright Copyright (c) 2025
 *
 *
 *      ___                       ___       ___           ___
 *     /\__\          ___        /\__\     /\  \         /\  \
 *    /:/  /         /\  \      /:/  /    /::\  \       /::\  \
 *   /:/__/          \:\  \    /:/  /    /:/\:\  \     /:/\:\  \
 *  /::\  \ ___      /::\__\  /:/  /    /:/  \:\  \   /:/  \:\  \
 * /:/\:\  /\__\  __/:/\/__/ /:/__/    /:/__/ \:\__\ /:/__/_\:\__\
 * \/__\:\/:/  / /\/:/  /    \:\  \    \:\  \ /:/  / \:\  /\ \/__/
 *      \::/  /  \::/__/      \:\  \    \:\  /:/  /   \:\ \:\__\
 *      /:/  /    \:\__\       \:\  \    \:\/:/  /     \:\/:/  /
 *     /:/  /      \/__/        \:\__\    \::/  /       \::/  /
 *     \/__/                     \/__/     \/__/         \/__/
 *
 *
 */

#ifndef __HILOG_H__
#define __HILOG_H__

#include <Arduino.h>
#include <SD.h>

enum HILOG_LEVEL
{
    HILOG_NONE = 0,
    HILOG_ERROR,
    HILOG_INFO,
    HILOG_DEBUG,
    HILOG_WARNING,
    HILOG_VERBOSE
};

class HiLOG
{
public:
    // Initialization and configuration
    static void Initialize(Print *console_output = &Serial);
    static void SetConsoleEnabled(bool enabled);
    static void SetFileLoggingEnabled(bool enabled);
    static void SetConsoleLevel(HILOG_LEVEL level);
    static void SetFileLevel(HILOG_LEVEL level);
    static void SetGlobalLevel(HILOG_LEVEL level);
    static void SetVerboseDetails(bool enabled);
    static void SetContext(const String &context_prefix);
    static void SetTimestampProvider(String (*provider)());
    static bool SetLogFile(const String &file_path);
    static void SetAnsiColorEnabled(bool enabled);

    // Logging APIs (prefer using the macros below to auto-capture file/line/function)
    static void Error(const String &message, const char *file = nullptr, int line = 0, const char *function = nullptr);
    static void Warn(const String &message, const char *file = nullptr, int line = 0, const char *function = nullptr);
    static void Info(const String &message, const char *file = nullptr, int line = 0, const char *function = nullptr);
    static void Debug(const String &message, const char *file = nullptr, int line = 0, const char *function = nullptr);
    static void Verbose(const String &message, const char *file = nullptr, int line = 0, const char *function = nullptr);

    // ESP-specific helper
    static void LogResetReason();

private:
    static void Write(HILOG_LEVEL level, const String &message, const char *file, int line, const char *function);
    static bool IsEnabledForConsole(HILOG_LEVEL level);
    static bool IsEnabledForFile(HILOG_LEVEL level);
    static String BuildLine(HILOG_LEVEL level, const String &message, const char *file, int line, const char *function);
    static const __FlashStringHelper *LevelTag(HILOG_LEVEL level);
    static const __FlashStringHelper *AnsiColor(HILOG_LEVEL level);
    static const __FlashStringHelper *AnsiReset();
};

// Convenience macros to capture file/line/function automatically
#define HILOGE(msg) HiLOG::Error((msg), __FILE__, __LINE__, __FUNCTION__)
#define HILOGW(msg) HiLOG::Warn((msg), __FILE__, __LINE__, __FUNCTION__)
#define HILOGI(msg) HiLOG::Info((msg), __FILE__, __LINE__, __FUNCTION__)
#define HILOGD(msg) HiLOG::Debug((msg), __FILE__, __LINE__, __FUNCTION__)
#define HILOGV(msg) HiLOG::Verbose((msg), __FILE__, __LINE__, __FUNCTION__)

#endif // __HILOG_H__