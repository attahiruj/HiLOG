/**
 * @file HiLOG.cpp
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

#include "HiLOG.h"
#if defined(ESP8266)
#include <ESP.h>
#elif defined(ESP32)
#include <esp_system.h>
#endif

namespace
{
  // Configuration state
  Print *g_console = &Serial;
  bool g_console_enabled = true;
  bool g_file_enabled = false;
  HILOG_LEVEL g_console_level = HILOG_INFO;
  HILOG_LEVEL g_file_level = HILOG_INFO;
  bool g_verbose_details = false;
  bool g_ansi_color_enabled = true;
  String g_context_prefix;
  String g_log_file_path;
  File g_log_file;
  String (*g_timestamp_provider)() = nullptr; // Returns String timestamp or empty

  int LevelPriority(HILOG_LEVEL level)
  {
    switch (level)
    {
    case HILOG_ERROR:
      return 50; // highest severity
    case HILOG_WARNING:
      return 40;
    case HILOG_INFO:
      return 30;
    case HILOG_DEBUG:
      return 20;
    case HILOG_VERBOSE:
      return 10; // lowest severity (most chatty)
    case HILOG_NONE:
    default:
      return 100; // OFF: nothing should pass
    }
  }
}

void HiLOG::Initialize(Print *console_output)
{
  if (console_output != nullptr)
    g_console = console_output;
}

void HiLOG::SetConsoleEnabled(bool enabled)
{
  g_console_enabled = enabled;
}

void HiLOG::SetFileLoggingEnabled(bool enabled)
{
  g_file_enabled = enabled;
}

void HiLOG::SetConsoleLevel(HILOG_LEVEL level)
{
  g_console_level = level;
}

void HiLOG::SetFileLevel(HILOG_LEVEL level)
{
  g_file_level = level;
}

void HiLOG::SetGlobalLevel(HILOG_LEVEL level)
{
  g_console_level = level;
  g_file_level = level;
}

void HiLOG::SetVerboseDetails(bool enabled)
{
  g_verbose_details = enabled;
}

void HiLOG::SetContext(const String &context_prefix)
{
  g_context_prefix = context_prefix;
}

void HiLOG::SetTimestampProvider(String (*provider)())
{
  g_timestamp_provider = provider;
}

void HiLOG::SetAnsiColorEnabled(bool enabled)
{
  g_ansi_color_enabled = enabled;
}

bool HiLOG::SetLogFile(const String &file_path)
{
  // Close any previously open file
  if (g_log_file)
  {
    g_log_file.flush();
    g_log_file.close();
  }

  g_log_file_path = file_path;
  if (g_log_file_path.length() == 0)
    return false;

  // Open file in write mode and seek to end for append-like behavior
  g_log_file = SD.open(g_log_file_path, FILE_WRITE);
  if (!g_log_file)
    return false;

  // Attempt to move to end
  (void)g_log_file.seek(g_log_file.size());
  return true;
}

void HiLOG::Error(const String &message, const char *file, int line, const char *function)
{
  Write(HILOG_ERROR, message, file, line, function);
}

void HiLOG::Warn(const String &message, const char *file, int line, const char *function)
{
  Write(HILOG_WARNING, message, file, line, function);
}

void HiLOG::Info(const String &message, const char *file, int line, const char *function)
{
  Write(HILOG_INFO, message, file, line, function);
}

void HiLOG::Debug(const String &message, const char *file, int line, const char *function)
{
  Write(HILOG_DEBUG, message, file, line, function);
}

void HiLOG::Verbose(const String &message, const char *file, int line, const char *function)
{
  Write(HILOG_VERBOSE, message, file, line, function);
}

void HiLOG::Write(HILOG_LEVEL level, const String &message, const char *file, int line, const char *function)
{
  const String line_out = BuildLine(level, message, file, line, function);

  if (IsEnabledForConsole(level) && g_console != nullptr)
  {
    if (g_ansi_color_enabled)
    {
      g_console->print(String(AnsiColor(level)));
      g_console->print(line_out);
      g_console->println(String(AnsiReset()));
    }
    else
    {
      g_console->println(line_out);
    }
  }

  if (IsEnabledForFile(level))
  {
    if (!g_log_file)
    {
      // Try to reopen if a path is known
      if (g_log_file_path.length() != 0)
        g_log_file = SD.open(g_log_file_path, FILE_WRITE);
      if (g_log_file)
        (void)g_log_file.seek(g_log_file.size());
    }

    if (g_log_file)
    {
      g_log_file.println(line_out);
      g_log_file.flush();
    }
  }
}

bool HiLOG::IsEnabledForConsole(HILOG_LEVEL level)
{
  if (!g_console_enabled)
    return false;
  return LevelPriority(level) >= LevelPriority(g_console_level);
}

bool HiLOG::IsEnabledForFile(HILOG_LEVEL level)
{
  if (!g_file_enabled)
    return false;
  return LevelPriority(level) >= LevelPriority(g_file_level);
}

String HiLOG::BuildLine(HILOG_LEVEL level, const String &message, const char *file, int line, const char *function)
{
  String line_out;

  // Timestamp
  if (g_timestamp_provider != nullptr)
  {
    String ts = g_timestamp_provider();
    if (ts.length() != 0)
    {
      line_out.reserve(ts.length() + 2 + message.length() + 32);
      line_out += ts;
      line_out += F(" ");
    }
  }

  // Context
  if (g_context_prefix.length() != 0)
  {
    line_out += g_context_prefix;
  }

  // Level
  line_out += "[";
  line_out += String(LevelTag(level));
  line_out += "] ";

  // Verbose details
  if (g_verbose_details && file != nullptr)
  {
    line_out += "(";
    line_out += file;
    if (line > 0)
    {
      line_out += ":";
      line_out += String(line);
    }
    if (function != nullptr)
    {
      line_out += " @";
      line_out += function;
    }
    line_out += ") ";
  }

  // Message
  line_out += message;
  return line_out;
}

const __FlashStringHelper *HiLOG::LevelTag(HILOG_LEVEL level)
{
  switch (level)
  {
  case HILOG_ERROR:
    return F("ERROR");
  case HILOG_WARNING:
    return F("WARN");
  case HILOG_INFO:
    return F("INFO");
  case HILOG_DEBUG:
    return F("DEBUG");
  case HILOG_VERBOSE:
    return F("VERBOSE");
  case HILOG_NONE:
  default:
    return F("NONE");
  }
}

const __FlashStringHelper *HiLOG::AnsiColor(HILOG_LEVEL level)
{
  // Basic ANSI colors
  // Red, Yellow, Green, Blue, Magenta
  switch (level)
  {
  case HILOG_ERROR:
    return F("\x1b[31m");
  case HILOG_WARNING:
    return F("\x1b[33m");
  case HILOG_INFO:
    return F("\x1b[32m");
  case HILOG_DEBUG:
    return F("\x1b[36m");
  case HILOG_VERBOSE:
    return F("\x1b[35m");
  case HILOG_NONE:
  default:
    return F("\x1b[0m");
  }
}

const __FlashStringHelper *HiLOG::AnsiReset()
{
  return F("\x1b[0m");
}

void HiLOG::LogResetReason()
{
#if defined(ESP8266)
  String reason = ESP.getResetReason();
  HiLOG::Info(String(F("Reset reason: ")) + reason);
#elif defined(ESP32)
  esp_reset_reason_t r = esp_reset_reason();
  const char *reasonStr = "UNKNOWN";
  switch (r)
  {
  case ESP_RST_POWERON:
    reasonStr = "POWERON";
    break;
  case ESP_RST_EXT:
    reasonStr = "EXT";
    break;
  case ESP_RST_SW:
    reasonStr = "SW";
    break;
  case ESP_RST_PANIC:
    reasonStr = "PANIC";
    break;
  case ESP_RST_INT_WDT:
    reasonStr = "INT_WDT";
    break;
  case ESP_RST_TASK_WDT:
    reasonStr = "TASK_WDT";
    break;
  case ESP_RST_WDT:
    reasonStr = "WDT";
    break;
  case ESP_RST_DEEPSLEEP:
    reasonStr = "DEEPSLEEP";
    break;
  case ESP_RST_BROWNOUT:
    reasonStr = "BROWNOUT";
    break;
  case ESP_RST_SDIO:
    reasonStr = "SDIO";
    break;
  default:
    break;
  }
  HiLOG::Info(String(F("Reset reason: ")) + reasonStr);
#else
  HiLOG::Info(F("Reset reason logging not supported on this platform"));
#endif
}
