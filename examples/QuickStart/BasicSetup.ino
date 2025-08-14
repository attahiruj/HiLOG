#include <Arduino.h>
#include <SPI.h>
#include <SD.h>
#include <HiLOG.h>

static String TimestampProvider() { return String(millis()); }

static bool MountSD()
{
  // Adjust pins for your board if needed
  return SD.begin();
}

void setup()
{
  Serial.begin(115200);
  while (!Serial)
  {
  }

  HiLOG::Initialize(&Serial);
  HiLOG::SetContext("[APP] ");
  HiLOG::SetVerboseDetails(true);
  HiLOG::SetAnsiColorEnabled(true);
  HiLOG::SetTimestampProvider(TimestampProvider);
  HiLOG::SetGlobalLevel(HILOG_DEBUG);
  HiLOG::SetConsoleLevel(HILOG_VERBOSE);

  if (MountSD())
  {
    HiLOG::SetFileLoggingEnabled(true);
    if (HiLOG::SetLogFile("/system_log.txt"))
    {
      HiLOG::SetFileLevel(HILOG_INFO);
    }
    else
    {
      HiLOG::SetFileLoggingEnabled(false);
      HILOGE("Failed to open /system_log.txt");
    }
  }
  else
  {
    HiLOG::SetFileLoggingEnabled(false);
    HILOGE("SD mount failed; file logging disabled");
  }

  HILOGE("This is an error message");
  HILOGW("This is a warning message");
  HILOGI("This is an info message");
  HILOGD("This is a debug message");
  HILOGV("This is a verbose message");
}

void loop()
{
  static unsigned long last_tick_ms = 0;
  if (millis() - last_tick_ms > 1000)
  {
    last_tick_ms = millis();
    HILOGI(String("Tick: ") + String(last_tick_ms));
  }
}
