/*
- NUTRIX FIELD MONITOR - fault tolerant version
- Sensors: Soil moisture (analog), pH (analog), NPK (Modbus RTU), BMP280 (I2C)
 *
- ---------------- BLUE LED BLINK CODES (GPIO 2) ----------------
-  Healthy        : one very short flash every ~3 s  (heartbeat)
-  Uploading      : LED solid ON while the HTTPS request is running
-  Fault codes    : N blinks, then a pause. If several faults are active
-                   the codes are shown one after another in a loop.
 *
-   1 blink  = Wi-Fi not connected
-   2 blinks = Time (NTP) not synced
-   3 blinks = API / server upload failing
-   4 blinks = Soil moisture sensor fault
-   5 blinks = pH sensor fault
-   6 blinks = NPK (Modbus/RS485) sensor fault
-   7 blinks = BMP280 (I2C) fault
- ----------------------------------------------------------------
 *
- Fault tolerance:
-  - No sensor or network failure can stop the main loop.
-  - Every sensor is read independently; a failed one is simply left out of
-    the JSON while the others keep being sent.
-  - Readings are queued in RAM (12 deep) and sent later if Wi-Fi/API is down.
-  - Hardware watchdog + auto-restart if Wi-Fi/API is dead for too long.
-  - Wi-Fi never blocks setup(); sensors run even with no network.
 */

#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_BMP280.h>
#include <ModbusMaster.h>
#include <time.h>
#include <esp_task_wdt.h>

// =====================================================
// 1. CONFIGURATION
// =====================================================


const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

const char* API_URL   = "https://YOUR_API_HOST/api/v1/readings";
const char* DEVICE_ID = "YOUR_DEVICE_ID";

const char* root_ca =
R"EOF(-----BEGIN CERTIFICATE-----
MIICCTCCAY6gAwIBAgINAgPlwGjvYxqccpBQUjAKBggqhkjOPQQDAzBHMQswCQYD
VQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2VzIExMQzEUMBIG
A1UEAxMLR1RTIFJvb3QgUjQwHhcNMTYwNjIyMDAwMDAwWhcNMzYwNjIyMDAwMDAw
WjBHMQswCQYDVQQGEwJVUzEiMCAGA1UEChMZR29vZ2xlIFRydXN0IFNlcnZpY2Vz
IExMQzEUMBIGA1UEAxMLR1RTIFJvb3QgUjQwdjAQBgcqhkjOPQIBBgUrgQQAIgNi
AATzdHOnaItgrkO4NcWBMHtLSZ37wWHO5t5GvWvVYRg1rkDdc/eJkTBa6zzuhXyi
QHY7qca4R9gq55KRanPpsXI5nymfopjTX15YhmUPoYRlBtHci8nHc8iMai/lxKvR
HYqjQjBAMA4GA1UdDwEB/wQEAwIBhjAPBgNVHRMBAf8EBTADAQH/MB0GA1UdDgQW
BBSATNbrdP9JNqPV2Py1PsVq8JQdjDAKBggqhkjOPQQDAwNpADBmAjEA6ED/g94D
9J+uHXqnLrmvT/aDHQ4thQEd0dlq7A/Cr8deVl5c1RxYIigL9zC2L7F8AjEA8GE8
p/SgguMh1YQdc4acLa/KNJvxn7kjNuK8YAOdgLOaVsjh4rsUecrNIdSUtUlD
-----END CERTIFICATE-----
)EOF";

// ---- Pins ----
const int LED_PIN   = 2;    // onboard blue LED (change if your board differs)
const int SOIL_PIN  = 34;   // ADC1
const int PH_PIN    = 35;   // ADC1
#define MAX485_DE_RE 4
#define RX_PIN       16
#define TX_PIN       17
const int BMP_SDA_PIN = 32;
const int BMP_SCL_PIN = 33;

// ---- Soil calibration (lower ADC = wetter) ----
const float DRY_SOIL_ADC       = 2835.0;
const float WET_REFERENCE_ADC  = 1325.0;

// ---- pH calibration (same formula as before, so your calibration still holds) ----
const float ESP32_VREF         = 3.3;
const float PH_NEUTRAL_VOLTAGE = 2.50;
const float PH_STEP            = 0.18;

// ---- Analog sampling ----
const int  ADC_SAMPLES       = 16;    // trimmed mean (median-style) of 16 samples
const int  ADC_SAMPLE_GAP_MS = 3;
const int  ADC_FAULT_LOW     = 30;    // ADC <= this  -> shorted / disconnected
const int  ADC_FAULT_HIGH    = 4085;  // ADC >= this  -> floating / disconnected

// ---- Timing ----
const unsigned long READING_INTERVAL_MS   = 10000;
const unsigned long WIFI_RETRY_MS         = 5000;
const unsigned long NTP_RETRY_MS          = 10000;
const unsigned long BMP_RETRY_MS          = 30000;
const unsigned long HTTP_CONNECT_TO_MS    = 10000;
const unsigned long HTTP_TIMEOUT_MS       = 30000;   // Render free tier can be slow to wake
const unsigned long WIFI_DEAD_RESTART_MS  = 10UL * 60UL * 1000UL;  // 10 min without Wi-Fi
const unsigned long UPLOAD_DEAD_RESTART_MS= 20UL * 60UL * 1000UL;  // 20 min without a good upload
const int  WDT_TIMEOUT_S = 60;

const long GMT_OFFSET_SECONDS      = 19800;
const int  DAYLIGHT_OFFSET_SECONDS = 0;

// ---- Fault thresholds (consecutive failures before a fault is declared) ----
const uint8_t SENSOR_FAIL_LIMIT = 3;
const uint8_t API_FAIL_LIMIT    = 2;

// ---- Offline queue ----
const int QUEUE_SIZE   = 12;
const int PAYLOAD_SIZE = 512;
const int MAX_SEND_PER_CYCLE = 3;

// Set true if your FastAPI model accepts an extra "faults" field
const bool SEND_FAULT_FLAGS = false;

// =====================================================
// 2. FAULT CODES + BLUE LED ENGINE (non-blocking)
// =====================================================

enum FaultCode : uint8_t {
  F_NONE = 0, F_WIFI = 1, F_NTP = 2, F_API = 3,
  F_SOIL = 4, F_PH = 5, F_NPK = 6, F_BMP = 7
};

uint8_t faultMask = 0;   // bit (code-1) set = fault active
volatile bool uploading = false;

void setFault(uint8_t c, bool active) {
  if (active) faultMask |=  (1 << (c - 1));
  else        faultMask &= ~(1 << (c - 1));
}
bool hasFault(uint8_t c) { return faultMask & (1 << (c - 1)); }

void updateLED() {
  enum State { S_GAP, S_ON, S_OFF };
  static State st = S_GAP;
  static uint8_t lastCode = 0, total = 0, done = 0;
  static unsigned long t = 0, onMs = 50, gapMs = 1000;
  const unsigned long BLINK_ON = 200, BLINK_OFF = 250;

  if (uploading) {                 // solid ON during HTTPS upload
    digitalWrite(LED_PIN, HIGH);
    return;
  }

  unsigned long now = millis();
  switch (st) {
    case S_GAP:
      digitalWrite(LED_PIN, LOW);
      if (now - t >= gapMs) {
        uint8_t next = 0;
        for (uint8_t i = 1; i <= 7; i++) {            // cycle through active faults
          uint8_t c = ((lastCode + i - 1) % 7) + 1;
          if (faultMask & (1 << (c - 1))) { next = c; break; }
        }
        if (next == 0) { total = 1; onMs = 40; gapMs = 3000; lastCode = 0; }   // heartbeat
        else           { total = next; onMs = BLINK_ON; gapMs = 1500; lastCode = next; }
        done = 0;
        digitalWrite(LED_PIN, HIGH);
        st = S_ON; t = now;
      }
      break;

    case S_ON:
      if (now - t >= onMs) {
        digitalWrite(LED_PIN, LOW);
        done++; t = now;
        st = (done >= total) ? S_GAP : S_OFF;
      }
      break;

    case S_OFF:
      if (now - t >= BLINK_OFF) {
        digitalWrite(LED_PIN, HIGH);
        st = S_ON; t = now;
      }
      break;
  }
}

// delay() replacement that keeps LED blinking and watchdog fed
void smartDelay(unsigned long ms) {
  unsigned long start = millis();
  do {
    updateLED();
    esp_task_wdt_reset();
    delay(1);
  } while (millis() - start < ms);
}

// =====================================================
// 3. WI-FI + TIME
// =====================================================

unsigned long lastWiFiAttempt = 0, lastNtpRetry = 0;
unsigned long wifiLostSince = 0, lastUploadOk = 0;
bool wasConnected = false;

bool isClockValid() { return time(nullptr) > 1704067200; }

void startTimeSync() {
  configTime(GMT_OFFSET_SECONDS, DAYLIGHT_OFFSET_SECONDS, "time.google.com", "time.cloudflare.com");
  lastNtpRetry = millis();
  Serial.println("NTP sync requested.");
}

bool getTimestamp(char* out, size_t n) {
  if (!isClockValid()) return false;
  time_t now = time(nullptr);
  struct tm ti;
  localtime_r(&now, &ti);
  strftime(out, n, "%Y-%m-%dT%H:%M:%S+05:30", &ti);
  return true;
}

void maintainWiFi() {
  unsigned long now = millis();
  bool connected = (WiFi.status() == WL_CONNECTED);

  if (connected) {
    if (!wasConnected) {
      Serial.print("Wi-Fi connected, IP: ");
      Serial.println(WiFi.localIP());
      startTimeSync();
    }
    wasConnected = true;
    wifiLostSince = 0;
    setFault(F_WIFI, false);

    if (!isClockValid() && now - lastNtpRetry >= NTP_RETRY_MS) startTimeSync();
    setFault(F_NTP, !isClockValid());
    return;
  }

  // Not connected
  wasConnected = false;
  setFault(F_WIFI, true);
  setFault(F_NTP, false);     // NTP can't be judged without Wi-Fi; show Wi-Fi fault only
  if (wifiLostSince == 0) wifiLostSince = now;

  if (now - lastWiFiAttempt >= WIFI_RETRY_MS) {
    lastWiFiAttempt = now;
    Serial.println("Wi-Fi down. Reconnecting...");
    WiFi.disconnect(false);
    WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  }

  if (now - wifiLostSince > WIFI_DEAD_RESTART_MS) {
    Serial.println("Wi-Fi dead too long. Restarting...");
    delay(200);
    ESP.restart();
  }
}

// =====================================================
// 4. SENSOR HEALTH TRACKING
// =====================================================

uint8_t hSoil = 0, hPH = 0, hNPK = 0, hBMP = 0;   // consecutive failure counters

void reportHealth(uint8_t &fails, uint8_t code, bool ok) {
  if (ok) { fails = 0; setFault(code, false); }
  else {
    if (fails < 255) fails++;
    if (fails >= SENSOR_FAIL_LIMIT) setFault(code, true);
  }
}

// =====================================================
// 5. ANALOG SENSORS (soil + pH)
// =====================================================

// Trimmed mean: sort, drop top/bottom quarter, average the rest. Rejects ADC spikes.
float readAnalogRobust(int pin) {
  int s[ADC_SAMPLES];
  analogRead(pin);              // dummy read
  smartDelay(2);
  for (int i = 0; i < ADC_SAMPLES; i++) {
    s[i] = analogRead(pin);
    smartDelay(ADC_SAMPLE_GAP_MS);
  }
  for (int i = 1; i < ADC_SAMPLES; i++) {           // insertion sort
    int v = s[i], j = i - 1;
    while (j >= 0 && s[j] > v) { s[j + 1] = s[j]; j--; }
    s[j + 1] = v;
  }
  int trim = ADC_SAMPLES / 4;
  long sum = 0;
  for (int i = trim; i < ADC_SAMPLES - trim; i++) sum += s[i];
  return sum / (float)(ADC_SAMPLES - 2 * trim);
}

bool adcLooksValid(float adc) { return adc > ADC_FAULT_LOW && adc < ADC_FAULT_HIGH; }

bool readSoil(int &raw, float &percent) {
  float adc = readAnalogRobust(SOIL_PIN);
  raw = (int)lroundf(adc);
  float m = ((DRY_SOIL_ADC - adc) / (DRY_SOIL_ADC - WET_REFERENCE_ADC)) * 100.0;
  percent = constrain(m, 0.0f, 100.0f);
  return adcLooksValid(adc);
}

bool readPH(float &ph) {
  float adc = readAnalogRobust(PH_PIN);
  float voltage = (adc / 4095.0) * ESP32_VREF;
  float v = 7.0 - ((voltage - PH_NEUTRAL_VOLTAGE) / PH_STEP);
  ph = constrain(v, 0.0f, 14.0f);
  return adcLooksValid(adc);
}

// =====================================================
// 6. NPK (Modbus RTU)
// =====================================================

ModbusMaster node;

void preTransmission()  { digitalWrite(MAX485_DE_RE, HIGH); }
void postTransmission() { digitalWrite(MAX485_DE_RE, LOW);  }

void initModbus() {
  Serial2.end();
  Serial2.begin(4800, SERIAL_8N1, RX_PIN, TX_PIN);
  node.begin(1, Serial2);
  node.preTransmission(preTransmission);
  node.postTransmission(postTransmission);
}

bool readNPK(int &n, int &p, int &k) {
  for (int attempt = 0; attempt < 2; attempt++) {   // one retry
    uint8_t r = node.readHoldingRegisters(0x001E, 3);
    if (r == node.ku8MBSuccess) {
      n = node.getResponseBuffer(0);
      p = node.getResponseBuffer(1);
      k = node.getResponseBuffer(2);
      return true;
    }
    smartDelay(100);
  }
  return false;
}

// =====================================================
// 7. BMP280 (I2C)
// =====================================================

Adafruit_BMP280 bmp(&Wire);
bool bmpAvailable = false;
unsigned long lastBmpRetry = 0;

bool initBMP280() {
  Wire.end();
  Wire.begin(BMP_SDA_PIN, BMP_SCL_PIN);
  Wire.setClock(100000);
  Wire.setTimeOut(100);        // avoid I2C hanging forever

  if (!bmp.begin(0x76) && !bmp.begin(0x77)) return false;

  bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                  Adafruit_BMP280::SAMPLING_X2,
                  Adafruit_BMP280::SAMPLING_X16,
                  Adafruit_BMP280::FILTER_X16,
                  Adafruit_BMP280::STANDBY_MS_500);
  return true;
}

bool readBMP280(float &t, float &p) {
  if (!bmpAvailable) return false;
  t = bmp.readTemperature();
  p = bmp.readPressure() / 100.0;
  if (isnan(t) || isnan(p)) return false;
  if (t < -40.0 || t > 85.0) return false;
  if (p < 300.0 || p > 1100.0) return false;
  return true;
}

// =====================================================
// 8. OFFLINE QUEUE
// =====================================================

char queueBuf[QUEUE_SIZE][PAYLOAD_SIZE];
int qHead = 0, qCount = 0;

void qPush(const char* payload) {
  if (qCount == QUEUE_SIZE) {            // full: drop oldest
    qHead = (qHead + 1) % QUEUE_SIZE;
    qCount--;
  }
  int tail = (qHead + qCount) % QUEUE_SIZE;
  strncpy(queueBuf[tail], payload, PAYLOAD_SIZE - 1);
  queueBuf[tail][PAYLOAD_SIZE - 1] = '\0';
  qCount++;
}
void qPop() { if (qCount) { qHead = (qHead + 1) % QUEUE_SIZE; qCount--; } }

// =====================================================
// 9. HTTPS UPLOAD
// =====================================================

// returns HTTP code (>0) or negative error
int postPayload(const char* payload) {
  if (WiFi.status() != WL_CONNECTED) return -100;

  uploading = true;
  updateLED();
  esp_task_wdt_reset();

  WiFiClientSecure client;
  HTTPClient http;
  client.setCACert(root_ca);
  http.setConnectTimeout(HTTP_CONNECT_TO_MS);
  http.setTimeout(HTTP_TIMEOUT_MS);

  int code = -101;
  if (http.begin(client, API_URL)) {
    http.addHeader("Content-Type", "application/json");
    code = http.POST((uint8_t*)payload, strlen(payload));
    if (code <= 0) Serial.printf("HTTP error: %s\n", http.errorToString(code).c_str());
    else if (code >= 300) Serial.printf("Server said: %s\n", http.getString().c_str());
    http.end();
  } else {
    Serial.println("HTTP begin failed.");
  }

  esp_task_wdt_reset();
  uploading = false;
  return code;
}

uint8_t apiFails = 0;

void flushQueue() {
  int sent = 0;
  while (qCount > 0 && sent < MAX_SEND_PER_CYCLE && WiFi.status() == WL_CONNECTED) {
    int code = postPayload(queueBuf[qHead]);
    Serial.printf("API response code: %d (queued: %d)\n", code, qCount);

    if (code >= 200 && code < 300) {
      qPop(); sent++;
      apiFails = 0;
      lastUploadOk = millis();
      setFault(F_API, false);
    } else if (code >= 400 && code < 500 && code != 408 && code != 429) {
      qPop();                          // server rejects this payload permanently; don't block queue
      if (apiFails < 255) apiFails++;
      if (apiFails >= API_FAIL_LIMIT) setFault(F_API, true);
      break;
    } else {                           // network/server error: keep data, retry next cycle
      if (apiFails < 255) apiFails++;
      if (apiFails >= API_FAIL_LIMIT) setFault(F_API, true);
      break;
    }
  }
}

// =====================================================
// 10. READ ALL SENSORS + BUILD PAYLOAD
// =====================================================

void takeReading() {
  // Every sensor is independent; one failing never affects the others.
  int   soilRaw = 0;  float soilPct = 0;
  float ph = 0;
  int   n = 0, p = 0, k = 0;
  float tC = 0, pHpa = 0;

  bool soilOk = readSoil(soilRaw, soilPct);       reportHealth(hSoil, F_SOIL, soilOk);
  bool phOk   = readPH(ph);                       reportHealth(hPH,   F_PH,   phOk);
  bool npkOk  = readNPK(n, p, k);                 reportHealth(hNPK,  F_NPK,  npkOk);
  bool bmpOk  = readBMP280(tC, pHpa);             reportHealth(hBMP,  F_BMP,  bmpOk);

  // Recovery actions for stuck hardware
  if (!npkOk && hNPK > 0 && hNPK % 5 == 0) { Serial.println("Re-init Modbus"); initModbus(); }
  if (bmpAvailable && !bmpOk && hBMP >= SENSOR_FAIL_LIMIT) bmpAvailable = false; // force re-init

  Serial.println("\n========== NUTRIX READING ==========");
  Serial.printf("Soil: %s raw=%d  %.1f%%\n", soilOk ? "OK" : "FAULT", soilRaw, soilPct);
  Serial.printf("pH  : %s %.2f\n", phOk ? "OK" : "FAULT", ph);
  if (npkOk) Serial.printf("NPK : N=%d P=%d K=%d mg/kg\n", n, p, k); else Serial.println("NPK : FAULT");
  if (bmpOk) Serial.printf("BMP : %.2f C  %.2f hPa\n", tC, pHpa);    else Serial.println("BMP : FAULT");

  char ts[40];
  if (!getTimestamp(ts, sizeof(ts))) {
    Serial.println("No valid time yet - reading not queued.");
    return;
  }

  // Build JSON without String (no heap fragmentation). Faulty sensors are omitted.
  char buf[PAYLOAD_SIZE];
  int len = 0;
  len += snprintf(buf + len, sizeof(buf) - len,
                  "{\"device_id\":\"%s\",\"sensor\":\"nutrix_multiparameter\",\"unit\":\"adc\"", DEVICE_ID);
  if (soilOk) len += snprintf(buf + len, sizeof(buf) - len,
                  ",\"raw\":%d,\"moisture_percent\":%.1f", soilRaw, soilPct);
  else        len += snprintf(buf + len, sizeof(buf) - len, ",\"raw\":%d", soilRaw);   // keep "raw" for backend compatibility
  if (phOk)   len += snprintf(buf + len, sizeof(buf) - len, ",\"ph_value\":%.2f", ph);
  if (npkOk)  len += snprintf(buf + len, sizeof(buf) - len,
                  ",\"nitrogen_mg_kg\":%d,\"phosphorus_mg_kg\":%d,\"potassium_mg_kg\":%d", n, p, k);
  if (bmpOk)  len += snprintf(buf + len, sizeof(buf) - len,
                  ",\"temperature_c\":%.2f,\"pressure_hpa\":%.2f", tC, pHpa);
  if (SEND_FAULT_FLAGS)
              len += snprintf(buf + len, sizeof(buf) - len, ",\"fault_mask\":%u", faultMask);
  len += snprintf(buf + len, sizeof(buf) - len, ",\"timestamp\":\"%s\"}", ts);

  if (len <= 0 || len >= (int)sizeof(buf)) { Serial.println("Payload too large, dropped."); return; }

  Serial.printf("Payload: %s\n", buf);
  qPush(buf);
}

// =====================================================
// 11. SETUP + LOOP
// =====================================================

void setupWatchdog() {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  esp_task_wdt_config_t cfg = { .timeout_ms = WDT_TIMEOUT_S * 1000, .idle_core_mask = 0, .trigger_panic = true };
  esp_task_wdt_reconfigure(&cfg);        // loop task is already subscribed in core 3.x
  esp_task_wdt_add(NULL);
#else
  esp_task_wdt_init(WDT_TIMEOUT_S, true);
  esp_task_wdt_add(NULL);
#endif
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, HIGH);           // LED on during boot
  delay(500);

  pinMode(MAX485_DE_RE, OUTPUT);
  digitalWrite(MAX485_DE_RE, LOW);
  initModbus();

  analogReadResolution(12);
  pinMode(SOIL_PIN, INPUT);
  pinMode(PH_PIN, INPUT);

  Serial.println("\n====================================");
  Serial.println("  NUTRIX FIELD MONITOR (fault tolerant)");
  Serial.println("====================================");

  setupWatchdog();

  bmpAvailable = initBMP280();
  lastBmpRetry = millis();
  if (!bmpAvailable) Serial.println("WARNING: BMP280 not found (will keep retrying).");

  // Non-blocking Wi-Fi start: sensors work even if Wi-Fi never comes up
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  lastWiFiAttempt = millis();
  lastUploadOk = millis();

  setFault(F_WIFI, true);               // cleared automatically once connected
  digitalWrite(LED_PIN, LOW);
}

unsigned long lastReadingTime = 0;

void loop() {
  esp_task_wdt_reset();
  updateLED();
  maintainWiFi();

  unsigned long now = millis();

  // BMP280 re-init attempts
  if (!bmpAvailable && now - lastBmpRetry >= BMP_RETRY_MS) {
    lastBmpRetry = now;
    Serial.println("Retrying BMP280 init...");
    bmpAvailable = initBMP280();
  }

  if (now - lastReadingTime >= READING_INTERVAL_MS) {
    lastReadingTime = now;
    takeReading();
    flushQueue();
  } else if (qCount > 0 && hasFault(F_API) == false && WiFi.status() == WL_CONNECTED &&
             now - lastReadingTime > READING_INTERVAL_MS / 2 && qCount > 1) {
    // backlog catch-up between readings
    flushQueue();
  }

  // Server unreachable for too long -> restart as last resort
  if (millis() - lastUploadOk > UPLOAD_DEAD_RESTART_MS && WiFi.status() == WL_CONNECTED) {
    Serial.println("No successful upload for too long. Restarting...");
    delay(200);
    ESP.restart();
  }

  smartDelay(20);
}