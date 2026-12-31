#include <OneWire.h>
#include <DallasTemperature.h>

constexpr int PIN = 4;
constexpr uint64_t SLEEP_SEC = 300; // النوم 5 دقائق

OneWire ow(PIN);
DallasTemperature sensors(&ow);

RTC_DATA_ATTR int boots = 0;
RTC_DATA_ATTR float lastT = 0.0;

void setup() {
  Serial.begin(115200);
  boots++;

  sensors.begin();
  sensors.setResolution(11); // تحويل سريع ~375ms لتقليل وقت الاستيقاظ
  sensors.requestTemperatures();
  float t = sensors.getTempCByIndex(0);

  if (t != DEVICE_DISCONNECTED_C) lastT = t;

  Serial.printf("{\"boot\":%d,\"temp\":%.2f,\"ok\":%d}\n", boots, lastT, t != DEVICE_DISCONNECTED_C);
  Serial.flush();

  // تحويل صريح إلى ميكرو ثانية بدون ULL
  uint64_t sleep_us = SLEEP_SEC * 1000000;
  esp_sleep_enable_timer_wakeup(sleep_us);
  esp_deep_sleep_start();
}

void loop() {}
