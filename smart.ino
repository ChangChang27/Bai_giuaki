#include <Wire.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>

// ==========================================
// 0. CAU HINH WI-FI & MQTT (SUA TAI DAY)
// ==========================================

// Chi ho tro Wi-Fi 2.4 GHz. De "" neu muon chay offline khong mang.
#define WIFI_SSID "4/17/73A"
#define WIFI_PASS "a0984119217"

// Broker MQTT cong cong de test nhanh (khong can tai khoan)
#define MQTT_BROKER "broker.emqx.io"
#define MQTT_PORT   1883
#define MQTT_USER   ""
#define MQTT_PASS   ""

// Prefix topic dung chung voi Node-RED (flows-smarthome.json)
#define MQTT_PREFIX "smarthome/quynh_esp32/"

#define TOPIC_STATE          MQTT_PREFIX "state"
#define TOPIC_STATUS         MQTT_PREFIX "status"
#define TOPIC_CMD_ALL        MQTT_PREFIX "cmd/+"
#define TOPIC_CMD_LIVING     MQTT_PREFIX "cmd/living"
#define TOPIC_CMD_BEDROOM    MQTT_PREFIX "cmd/bedroom"
#define TOPIC_CMD_BRIGHTNESS MQTT_PREFIX "cmd/brightness"
#define TOPIC_CMD_HALLWAY    MQTT_PREFIX "cmd/hallway"

// ==========================================
// 1. KHAI BAO GPIO
// ==========================================

// PHONG KHACH
#define PK_FC51 33
#define PK_LED  13
#define PK_SW   18
#define DHT_PIN 23
#define DHT_TYPE DHT11

// PHONG NGU
#define PN_TRANG 25
#define PN_VANG  26
#define PN_SW    27

// PHONG BEP
#define MQ2_PIN    34
#define LED_DO     19
#define BEP_FC51   35
#define BEP_LED     4

// HANH LANG
#define HL_LED1 16
#define HL_LED2 17
#define HL_FC51 32
#define HL_LDR  39

// OLED
#define OLED_SDA 21
#define OLED_SCL 22
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 display(
  SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1
);

DHT dht(DHT_PIN, DHT_TYPE);

WiFiClient espClient;
PubSubClient mqttClient(espClient);

// ==========================================
// 2. THONG SO CAI DAT
// ==========================================

const int FC_ACTIVE = LOW;
const int LDR_DARK = HIGH;

const unsigned long TIME_OFF = 5000;
const unsigned long LED_INTERVAL = 0;
const unsigned long DEBOUNCE = 50;

const unsigned long HOLD_TIME = 500;
const unsigned long DIM_INTERVAL = 30;

// Nguong MQ2 thu nghiem
const int GAS_THRESHOLD = 450;
const int GAS_RESET = 400;

const unsigned long GAS_WARMUP = 60000;

const unsigned long WIFI_RETRY_INTERVAL = 10000;
const unsigned long MQTT_RETRY_INTERVAL = 5000;
const unsigned long MQTT_PUBLISH_INTERVAL = 1500;
const unsigned long MQTT_CHANGE_THROTTLE = 150;

// ==========================================
// 3. BIEN PHONG KHACH
// ==========================================

bool pkLedState = false;
bool pkManual = false;
bool pkLastDetected = false;

bool pkRaw = HIGH;
bool pkStable = HIGH;

unsigned long pkDebounce = 0;
unsigned long pkLastDetect = 0;

// DHT11
float nhietDo = NAN;
float doAm = NAN;

unsigned long lastDHT = 0;

// ==========================================
// 4. BIEN PHONG NGU
// ==========================================

// 0 = TAT
// 1 = TRANG
// 2 = VANG

int pnMode = 0;
int brightness = 255;
int dimDirection = -1;

bool pnRaw = HIGH;
bool pnStable = HIGH;
bool pnLongPress = false;

unsigned long pnDebounce = 0;
unsigned long pressStart = 0;
unsigned long lastDim = 0;

// ==========================================
// 5. BIEN PHONG BEP
// ==========================================

bool bepLedState = false;
unsigned long bepLastDetect = 0;

int gasValue = 0;

bool gasAlarm = false;
bool gasReady = false;
bool alarmLedState = false;

unsigned long lastMQ2 = 0;
unsigned long gasStart = 0;
unsigned long lastBlink = 0;

// ==========================================
// 6. BIEN HANH LANG
// ==========================================

const int hlLeds[] = {
  HL_LED1, HL_LED2
};

int hlLevel = 0;
int hlMode = 0; // 0 = AUTO (LDR + FC51), 1 = MANUAL ON, 2 = MANUAL OFF
bool hlActive = false;

unsigned long hlLastDetect = 0;
unsigned long hlLastStep = 0;

// ==========================================
// 7. BIEN OLED, SERIAL VA MQTT
// ==========================================

bool oledReady = false;

unsigned long lastOLED = 0;
unsigned long lastSerial = 0;

unsigned long lastWifiRetry = 0;
unsigned long lastMqttRetry = 0;
unsigned long lastMqttPublish = 0;
bool wifiWasConnected = false;
bool mqttTriedOnce = false;
bool needPublish = false;
char mqttClientId[32] = "";

bool prevPkLed = false;
bool prevPkManual = false;
int prevPnMode = 0;
int prevBrightness = 255;
bool prevBepLed = false;
int prevHlLevel = 0;
int prevHlMode = 0;
bool prevGasAlarm = false;
bool prevGasReady = false;

// Khai bao truoc
void updateBedroomLED();
void showBedroomStatus();
void publishState(unsigned long now, bool force = false);

// ==========================================
// 8. HAM CHONG DOI NUT NHAN
// ==========================================

// Tra ve:
//  1: Nhan nut
// -1: Tha nut
//  0: Khong thay doi

int buttonEvent(
  int pin,
  bool &lastRaw,
  bool &stable,
  unsigned long &lastChange,
  unsigned long now
) {

  bool raw = digitalRead(pin);

  if (raw != lastRaw) {

    lastRaw = raw;
    lastChange = now;
  }

  if (now - lastChange >= DEBOUNCE &&
      raw != stable) {

    stable = raw;

    return stable == LOW ? 1 : -1;
  }

  return 0;
}

// ==========================================
// 9. PHONG KHACH
// ==========================================

void handleLivingRoom(unsigned long now) {

  bool detected =
    digitalRead(PK_FC51) == FC_ACTIVE;

  // Phat hien nguoi moi
  if (detected && !pkLastDetected) {

    pkManual = false;

    Serial.println(
      "[KHACH] PHAT HIEN NGUOI"
    );
  }

  pkLastDetected = detected;

  if (detected) {
    pkLastDetect = now;
  }

  // Che do tu dong
  if (!pkManual) {

    if (detected) {

      pkLedState = true;

    } else if (
      now - pkLastDetect >= TIME_OFF
    ) {

      pkLedState = false;
    }
  }

  // Xu ly nut nhan
  int event = buttonEvent(
    PK_SW,
    pkRaw,
    pkStable,
    pkDebounce,
    now
  );

  if (event == 1) {

    pkManual = true;
    pkLedState = !pkLedState;

    Serial.println("[KHACH] DA NHAN NUT");

    Serial.print("[KHACH] DEN: ");
    Serial.println(
      pkLedState ? "BAT" : "TAT"
    );
  }

  if (event == -1) {
    Serial.println("[KHACH] DA THA NUT");
  }

  digitalWrite(PK_LED, pkLedState);

  // Doc DHT11 moi 2 giay
  if (now - lastDHT >= 2000) {

    lastDHT = now;

    nhietDo = dht.readTemperature();
    doAm = dht.readHumidity();
  }
}

// ==========================================
// 10. CAP NHAT DEN PHONG NGU
// ==========================================

void updateBedroomLED() {

  analogWrite(
    PN_TRANG,
    pnMode == 1 ? brightness : 0
  );

  analogWrite(
    PN_VANG,
    pnMode == 2 ? brightness : 0
  );
}

void showBedroomStatus() {

  Serial.print("[NGU] DEN: ");

  if (pnMode == 0) {
    Serial.print("TAT");

  } else if (pnMode == 1) {
    Serial.print("TRANG");

  } else {
    Serial.print("VANG");
  }

  Serial.print(" | DO SANG: ");

  Serial.print(
    pnMode == 0 ?
    0 : brightness * 100 / 255
  );

  Serial.println("%");
}

// ==========================================
// 11. PHONG NGU
// ==========================================

void handleBedroom(unsigned long now) {

  int event = buttonEvent(
    PN_SW,
    pnRaw,
    pnStable,
    pnDebounce,
    now
  );

  // Khi nhan nut
  if (event == 1) {

    pressStart = now;
    lastDim = now;
    pnLongPress = false;

    Serial.println("[NGU] DA NHAN NUT");
  }

  // Khi tha nut
  if (event == -1) {

    Serial.println("[NGU] DA THA NUT");

    // Nhan ngan: trang -> vang -> tat
    if (!pnLongPress &&
        now - pressStart < HOLD_TIME) {

      pnMode = (pnMode + 1) % 3;

      updateBedroomLED();

    } else {

      Serial.println(
        "[NGU] GIU NGUYEN DO SANG"
      );
    }

    showBedroomStatus();
  }

  // Nhan giu tu 500ms
  if (pnStable == LOW &&
      digitalRead(PN_SW) == LOW &&
      now - pressStart >= HOLD_TIME) {

    if (!pnLongPress) {

      pnLongPress = true;

      if (pnMode != 0) {
        Serial.println(
          "[NGU] BAT DAU DIMMER"
        );
      }
    }

    // Dieu chinh do sang lien tuc
    if (pnMode != 0 &&
        now - lastDim >= DIM_INTERVAL) {

      lastDim = now;

      brightness += dimDirection * 5;

      // Toi nhat -> tang
      if (brightness <= 10) {

        brightness = 10;
        dimDirection = 1;
      }

      // Sang nhat -> giam
      if (brightness >= 255) {

        brightness = 255;
        dimDirection = -1;
      }

      updateBedroomLED();
    }
  }
}

// ==========================================
// 12. PHONG BEP
// ==========================================

void handleKitchen(unsigned long now) {

  bool detected =
    digitalRead(BEP_FC51) == FC_ACTIVE;

  // FC51 phat hien nguoi
  if (detected) {

    bepLastDetect = now;

    if (!bepLedState) {

      bepLedState = true;

      Serial.println(
        "[BEP] PHAT HIEN NGUOI - BAT DEN"
      );
    }
  }

  // Tat den sau 5 giay
  if (!detected &&
      bepLedState &&
      now - bepLastDetect >= TIME_OFF) {

    bepLedState = false;

    Serial.println("[BEP] TAT DEN");
  }

  digitalWrite(BEP_LED, bepLedState);

  // Doc MQ2 moi 500ms
  if (now - lastMQ2 >= 500) {

    lastMQ2 = now;

    gasValue = analogRead(MQ2_PIN);

    // Thoi gian cho khoi dong
    if (!gasReady &&
        now - gasStart >= GAS_WARMUP) {

      gasReady = true;

      Serial.println("[MQ2] SAN SANG TEST");
    }

    if (gasReady) {

      // Kich hoat canh bao
      if (!gasAlarm &&
          gasValue >= GAS_THRESHOLD) {

        gasAlarm = true;

        Serial.println(
          "!!! CANH BAO KHI GAS !!!"
        );
      }

      // Huy canh bao
      else if (gasAlarm &&
               gasValue <= GAS_RESET) {

        gasAlarm = false;

        Serial.println(
          "[BEP] GAS DUOI NGUONG"
        );
      }
    }
  }

  // LED DO NHAP NHAY KHI CANH BAO
  if (gasAlarm) {

    if (now - lastBlink >= 250) {

      lastBlink = now;

      alarmLedState = !alarmLedState;

      digitalWrite(
        LED_DO, alarmLedState
      );
    }

  } else {

    alarmLedState = false;

    digitalWrite(LED_DO, LOW);
  }
}

// ==========================================
// 13. HANH LANG
// ==========================================

void handleHallway(unsigned long now) {

  bool detected =
    digitalRead(HL_FC51) == FC_ACTIVE;

  bool darkRaw =
    digitalRead(HL_LDR) == LDR_DARK;

  // Chong nhieu nhe cho LDR (150ms) tranh chop tat o nguong sang/toi
  static bool lastDarkRaw = false;
  static bool darkStable = false;
  static unsigned long darkChanged = 0;

  if (darkRaw != lastDarkRaw) {
    lastDarkRaw = darkRaw;
    darkChanged = now;
  }

  if (now - darkChanged >= 150) {
    darkStable = darkRaw;
  }

  if (hlMode == 1) {
    // Bat thu cong tu Dashboard
    if (!hlActive) {
      hlActive = true;
      hlLastStep = now - LED_INTERVAL;
    }
  } else if (hlMode == 2) {
    // Tat thu cong tu Dashboard
    if (hlActive) {
      hlActive = false;
      hlLastStep = now - LED_INTERVAL;
    }
  } else {
    if (!darkStable) {
      // Troi sang: tat ngay theo thu tu LED 2 -> LED 1
      if (hlActive) {
        hlActive = false;
        hlLastStep = now - LED_INTERVAL;
        Serial.println(
          "[HANH LANG] TROI SANG - TAT DEN"
        );
      }
    } else if (detected) {
      // Troi toi + co nguoi: bat / giu sang den
      hlLastDetect = now;

      if (!hlActive) {
        hlActive = true;
        hlLastStep = now - LED_INTERVAL;
        Serial.println(
          "[HANH LANG] TROI TOI + CO NGUOI - BAT DEN"
        );
      }
    } else if (hlActive &&
               now - hlLastDetect >= TIME_OFF) {
      // Troi toi nhung khong con nguoi trong 5 giay
      hlActive = false;
      hlLastStep = now - LED_INTERVAL;
    }
  }

  // Bat LED 1 -> LED 2
  if (hlActive &&
      hlLevel < 2 &&
      now - hlLastStep >= LED_INTERVAL) {

    hlLastStep = now;

    digitalWrite(
      hlLeds[hlLevel], HIGH
    );

    hlLevel++;

    Serial.print("[HANH LANG] BAT LED ");
    Serial.println(hlLevel);
  }

  // Tat LED 2 -> LED 1
  if (!hlActive &&
      hlLevel > 0 &&
      now - hlLastStep >= LED_INTERVAL) {

    hlLastStep = now;

    digitalWrite(
      hlLeds[hlLevel - 1], LOW
    );

    Serial.print("[HANH LANG] TAT LED ");
    Serial.println(hlLevel);

    hlLevel--;
  }
}

// ==========================================
// 14. WI-FI & MQTT (NON-BLOCKING)
// ==========================================

static void trimPayload(char *str) {
  char *start = str;
  while (*start && isspace((unsigned char)*start)) {
    start++;
  }
  if (start != str) {
    memmove(str, start, strlen(start) + 1);
  }
  size_t len = strlen(str);
  while (len > 0 && isspace((unsigned char)str[len - 1])) {
    str[--len] = '\0';
  }
}

static bool parseStrictInt(const char *str, int &out) {
  if (!str || *str == '\0') {
    return false;
  }
  char *endPtr = nullptr;
  long val = strtol(str, &endPtr, 10);
  if (*endPtr != '\0') {
    return false;
  }
  out = (int)val;
  return true;
}

void mqttCallback(char *topic, byte *payload, unsigned int length) {
  char msg[64];
  unsigned int copyLen = length < sizeof(msg) - 1 ? length : sizeof(msg) - 1;
  memcpy(msg, payload, copyLen);
  msg[copyLen] = '\0';
  trimPayload(msg);

  Serial.print("[MQTT RX] ");
  Serial.print(topic);
  Serial.print(" => ");
  Serial.println(msg);

  if (strcmp(topic, TOPIC_CMD_LIVING) == 0) {
    if (strcmp(msg, "press") == 0 || strcmp(msg, "toggle") == 0) {
      pkManual = true;
      pkLedState = !pkLedState;
      digitalWrite(PK_LED, pkLedState);
      Serial.print("[MQTT] NUT KHACH => ");
      Serial.println(pkLedState ? "BAT" : "TAT");
      needPublish = true;
    } else if (strcmp(msg, "on") == 0) {
      pkManual = true;
      pkLedState = true;
      digitalWrite(PK_LED, HIGH);
      Serial.println("[MQTT] DEN KHACH => BAT (MAN)");
      needPublish = true;
    } else if (strcmp(msg, "off") == 0) {
      pkManual = true;
      pkLedState = false;
      digitalWrite(PK_LED, LOW);
      Serial.println("[MQTT] DEN KHACH => TAT (MAN)");
      needPublish = true;
    } else if (strcmp(msg, "auto") == 0) {
      pkManual = false;
      Serial.println("[MQTT] DEN KHACH => TU DONG");
      needPublish = true;
    }
  } else if (strcmp(topic, TOPIC_CMD_BEDROOM) == 0) {
    if (strcmp(msg, "press") == 0 || strcmp(msg, "toggle") == 0) {
      pnMode = (pnMode + 1) % 3;
      updateBedroomLED();
      showBedroomStatus();
      needPublish = true;
    } else if (strcmp(msg, "off") == 0) {
      pnMode = 0;
      updateBedroomLED();
      showBedroomStatus();
      needPublish = true;
    } else if (strcmp(msg, "white") == 0) {
      pnMode = 1;
      updateBedroomLED();
      showBedroomStatus();
      needPublish = true;
    } else if (strcmp(msg, "yellow") == 0) {
      pnMode = 2;
      updateBedroomLED();
      showBedroomStatus();
      needPublish = true;
    }
  } else if (strcmp(topic, TOPIC_CMD_BRIGHTNESS) == 0) {
    int pct = 0;
    if (parseStrictInt(msg, pct)) {
      if (pct < 4) pct = 4;
      if (pct > 100) pct = 100;
      brightness = map(pct, 4, 100, 10, 255);
      updateBedroomLED();
      Serial.print("[MQTT] DO SANG NGU => ");
      Serial.print(pct);
      Serial.println("%");
      needPublish = true;
    }
  } else if (strcmp(topic, TOPIC_CMD_HALLWAY) == 0) {
    unsigned long now = millis();
    if (strcmp(msg, "on") == 0) {
      hlMode = 1;
      if (!hlActive) {
        hlActive = true;
        hlLastStep = now - LED_INTERVAL;
      }
      Serial.println("[MQTT] HANH LANG => BAT (MAN)");
      needPublish = true;
    } else if (strcmp(msg, "off") == 0) {
      hlMode = 2;
      if (hlActive) {
        hlActive = false;
        hlLastStep = now - LED_INTERVAL;
      }
      Serial.println("[MQTT] HANH LANG => TAT (MAN)");
      needPublish = true;
    } else if (strcmp(msg, "auto") == 0) {
      hlMode = 0;
      Serial.println("[MQTT] HANH LANG => TU DONG");
      needPublish = true;
    } else if (strcmp(msg, "press") == 0 || strcmp(msg, "toggle") == 0) {
      if (hlActive || hlLevel > 0) {
        hlMode = 2;
        hlActive = false;
        hlLastStep = now - LED_INTERVAL;
        Serial.println("[MQTT] NUT HANH LANG => TAT (MAN)");
      } else {
        hlMode = 1;
        hlActive = true;
        hlLastStep = now - LED_INTERVAL;
        Serial.println("[MQTT] NUT HANH LANG => BAT (MAN)");
      }
      needPublish = true;
    }
  }
}

void publishState(unsigned long now, bool force) {
  if (pkLedState != prevPkLed ||
      pkManual != prevPkManual ||
      pnMode != prevPnMode ||
      brightness != prevBrightness ||
      bepLedState != prevBepLed ||
      hlLevel != prevHlLevel ||
      hlMode != prevHlMode ||
      gasAlarm != prevGasAlarm ||
      gasReady != prevGasReady) {
    prevPkLed = pkLedState;
    prevPkManual = pkManual;
    prevPnMode = pnMode;
    prevBrightness = brightness;
    prevBepLed = bepLedState;
    prevHlLevel = hlLevel;
    prevHlMode = hlMode;
    prevGasAlarm = gasAlarm;
    prevGasReady = gasReady;
    needPublish = true;
  }

  if (!mqttClient.connected()) {
    return;
  }

  bool dueChange = needPublish && (now - lastMqttPublish >= MQTT_CHANGE_THROTTLE);
  bool duePeriodic = (now - lastMqttPublish >= MQTT_PUBLISH_INTERVAL);

  if (!force && !dueChange && !duePeriodic) {
    return;
  }

  lastMqttPublish = now;
  needPublish = false;

  char tempBuf[16];
  char humBuf[16];

  if (isnan(nhietDo)) {
    strcpy(tempBuf, "null");
  } else {
    snprintf(tempBuf, sizeof(tempBuf), "%.1f", nhietDo);
  }

  if (isnan(doAm)) {
    strcpy(humBuf, "null");
  } else {
    snprintf(humBuf, sizeof(humBuf), "%.1f", doAm);
  }

  const char *pnColor = pnMode == 1 ? "white" : (pnMode == 2 ? "yellow" : "off");
  const char *hlModeStr = hlMode == 1 ? "on" : (hlMode == 2 ? "off" : "auto");
  int pnPercent = constrain(map(brightness, 10, 255, 4, 100), 4, 100);

  bool pkIr = digitalRead(PK_FC51) == FC_ACTIVE;
  bool bepIr = digitalRead(BEP_FC51) == FC_ACTIVE;
  bool hlLed1 = digitalRead(HL_LED1) == HIGH;
  bool hlLed2 = digitalRead(HL_LED2) == HIGH;
  bool hlIr = digitalRead(HL_FC51) == FC_ACTIVE;
  bool hlDark = digitalRead(HL_LDR) == LDR_DARK;

  char out[512];
  int len = snprintf(
    out, sizeof(out),
    "{\"temp\":%s,\"hum\":%s,\"gas\":%d,\"gas_ready\":%s,\"gas_alarm\":%s,"
    "\"pk_led\":%s,\"pk_manual\":%s,\"pk_ir\":%s,"
    "\"pn_mode\":%d,\"pn_color\":\"%s\",\"pn_brightness\":%d,"
    "\"bep_led\":%s,\"bep_ir\":%s,"
    "\"hl_led1\":%s,\"hl_led2\":%s,\"hl_ir\":%s,\"hl_dark\":%s,\"hl_mode\":\"%s\","
    "\"led_do\":%s}",
    tempBuf, humBuf, gasValue,
    gasReady ? "true" : "false",
    gasAlarm ? "true" : "false",
    pkLedState ? "true" : "false",
    pkManual ? "true" : "false",
    pkIr ? "true" : "false",
    pnMode, pnColor, pnPercent,
    bepLedState ? "true" : "false",
    bepIr ? "true" : "false",
    hlLed1 ? "true" : "false",
    hlLed2 ? "true" : "false",
    hlIr ? "true" : "false",
    hlDark ? "true" : "false",
    hlModeStr,
    alarmLedState ? "true" : "false"
  );

  if (len > 0 && len < (int)sizeof(out)) {
    mqttClient.publish(TOPIC_STATE, out);
  }
}

void handleMQTT(unsigned long now) {
  if (strlen(WIFI_SSID) == 0) {
    return;
  }

  wl_status_t st = WiFi.status();
  if (st != WL_CONNECTED) {
    wifiWasConnected = false;
    if (now - lastWifiRetry >= WIFI_RETRY_INTERVAL) {
      lastWifiRetry = now;
      Serial.print("[WIFI] Chua ket noi (status=");
      Serial.print((int)st);
      Serial.println(")");
      if (st == WL_NO_SSID_AVAIL) {
        Serial.println("[WIFI] Khong thay WiFi 2.4GHz - kiem tra ten WiFi hoac bang tan 2.4GHz");
      }
      Serial.println("[WIFI] Dang ket noi lai...");
      WiFi.disconnect(false);
      WiFi.begin(WIFI_SSID, WIFI_PASS);
    }
    return;
  }

  if (!wifiWasConnected) {
    wifiWasConnected = true;
    mqttTriedOnce = false;
    Serial.print("[WIFI] DA KET NOI! IP: ");
    Serial.println(WiFi.localIP());
  }

  if (!mqttClient.connected()) {
    if (!mqttTriedOnce || now - lastMqttRetry >= MQTT_RETRY_INTERVAL) {
      mqttTriedOnce = true;
      lastMqttRetry = now;
      Serial.print("[MQTT] Dang ket noi toi ");
      Serial.print(MQTT_BROKER);
      Serial.println("...");

      bool ok = false;
      if (strlen(MQTT_USER) > 0) {
        ok = mqttClient.connect(
          mqttClientId,
          MQTT_USER,
          MQTT_PASS,
          TOPIC_STATUS,
          1,
          true,
          "offline"
        );
      } else {
        ok = mqttClient.connect(
          mqttClientId,
          TOPIC_STATUS,
          1,
          true,
          "offline"
        );
      }

      if (ok) {
        Serial.println("[MQTT] DA KET NOI!");
        mqttClient.publish(TOPIC_STATUS, "online", true);
        mqttClient.subscribe(TOPIC_CMD_ALL);
        publishState(now, true);
      } else {
        Serial.print("[MQTT] Loi ket noi, rc=");
        Serial.println(mqttClient.state());
      }
    }
    return;
  }

  mqttClient.loop();
}

// ==========================================
// 15. HIEN THI OLED
// ==========================================

void handleOLED(unsigned long now) {

  if (!oledReady) {
    return;
  }

  if (now - lastOLED < 500) {
    return;
  }

  lastOLED = now;

  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  // DONG 1: TIEU DE + TRANG THAI MQTT
  display.setCursor(0, 0);
  display.print("SMART HOME");
  display.setCursor(102, 0);
  display.print(mqttClient.connected() ? "MQTT" : " OFF");

  // DONG 2: NHIET DO VA DO AM
  display.setCursor(0, 9);

  if (isnan(nhietDo) || isnan(doAm)) {

    display.print("DHT: LOI DOC");

  } else {

    display.print("T:");
    display.print(nhietDo, 1);
    display.print("C H:");
    display.print(doAm, 0);
    display.print("%");
  }

  // DONG 3: PHONG KHACH
  display.setCursor(0, 18);

  display.print("KHACH: ");
  display.print(
    pkLedState ? "BAT" : "TAT"
  );

  display.print(
    pkManual ? " MAN" : " AUTO"
  );

  // DONG 4: PHONG NGU
  display.setCursor(0, 27);

  display.print("NGU: ");

  if (pnMode == 0) {

    display.print("TAT");

  } else {

    display.print(
      pnMode == 1 ? "TRANG " : "VANG "
    );

    display.print(
      brightness * 100 / 255
    );

    display.print("%");
  }

  // DONG 5: PHONG BEP
  display.setCursor(0, 36);

  display.print("BEP: ");
  display.print(
    bepLedState ? "BAT" : "TAT"
  );

  // DONG 6: HANH LANG
  display.setCursor(0, 45);

  display.print("HL: L1:");
  display.print(
    digitalRead(HL_LED1)
  );

  display.print(" L2:");
  display.print(
    digitalRead(HL_LED2)
  );

  // DONG 7: KHI GAS
  display.setCursor(0, 54);

  if (!gasReady) {

    display.print("GAS: WARMUP");

  } else if (gasAlarm) {

    display.fillRect(
      0, 53, 128, 11, SSD1306_WHITE
    );

    display.setTextColor(SSD1306_BLACK);
    display.print("! CANH BAO GAS !");

  } else {

    display.print("GAS:");
    display.print(gasValue);
    display.print(" THAP");
  }

  display.display();
}

// ==========================================
// 16. HIEN THI SERIAL MONITOR
// ==========================================

void showStatus(unsigned long now) {

  if (now - lastSerial < 2000) {
    return;
  }

  lastSerial = now;

  Serial.println();
  Serial.println("======================");
  Serial.println("SMART HOME - GIAM SAT");
  Serial.println("======================");

  // MANG
  Serial.print("WiFi: ");
  Serial.print(
    strlen(WIFI_SSID) == 0 ? "OFFLINE" :
    (WiFi.status() == WL_CONNECTED ? "OK" : "MAT KET NOI")
  );
  Serial.print(" | MQTT: ");
  Serial.println(mqttClient.connected() ? "ONLINE" : "OFFLINE");

  // PHONG KHACH
  Serial.println("[PHONG KHACH]");

  Serial.print("FC51: ");
  Serial.println(
    digitalRead(PK_FC51) == FC_ACTIVE ?
    "PHAT HIEN" : "KHONG"
  );

  Serial.print("Den: ");
  Serial.println(
    pkLedState ? "BAT" : "TAT"
  );

  Serial.print("Che do: ");
  Serial.println(
    pkManual ? "THU CONG" : "TU DONG"
  );

  if (isnan(nhietDo) || isnan(doAm)) {

    Serial.println("DHT11: LOI DOC");

  } else {

    Serial.print("Nhiet do: ");
    Serial.print(nhietDo);
    Serial.println(" C");

    Serial.print("Do am: ");
    Serial.print(doAm);
    Serial.println(" %");
  }

  // PHONG NGU
  Serial.println("[PHONG NGU]");
  showBedroomStatus();

  // PHONG BEP
  Serial.println("[PHONG BEP]");

  Serial.print("FC51: ");
  Serial.println(
    digitalRead(BEP_FC51) == FC_ACTIVE ?
    "PHAT HIEN" : "KHONG"
  );

  Serial.print("Den: ");
  Serial.println(
    bepLedState ? "BAT" : "TAT"
  );

  Serial.print("MQ2 ADC: ");
  Serial.println(gasValue);

  Serial.print("Canh bao: ");

  if (!gasReady) {
    Serial.println("WARMUP");
  } else {
    Serial.println(
      gasAlarm ? "CANH BAO" : "DUOI NGUONG"
    );
  }

  // HANH LANG
  Serial.println("[HANH LANG]");

  Serial.print("FC51: ");
  Serial.println(
    digitalRead(HL_FC51) == FC_ACTIVE ?
    "PHAT HIEN" : "KHONG"
  );

  Serial.print("LDR DO: ");
  Serial.println(digitalRead(HL_LDR));

  Serial.print("Anh sang: ");
  Serial.println(
    digitalRead(HL_LDR) == LDR_DARK ?
    "TOI" : "SANG"
  );

  Serial.print("LED1: ");
  Serial.println(
    digitalRead(HL_LED1) ? "BAT" : "TAT"
  );

  Serial.print("LED2: ");
  Serial.println(
    digitalRead(HL_LED2) ? "BAT" : "TAT"
  );

  Serial.println("======================");
}

// ==========================================
// 17. SETUP
// ==========================================

void setup() {

  Serial.begin(115200);

  // PHONG KHACH
  pinMode(PK_FC51, INPUT);
  pinMode(PK_LED, OUTPUT);
  pinMode(PK_SW, INPUT_PULLUP);

  // PHONG NGU
  pinMode(PN_TRANG, OUTPUT);
  pinMode(PN_VANG, OUTPUT);
  pinMode(PN_SW, INPUT_PULLUP);

  // PHONG BEP
  pinMode(MQ2_PIN, INPUT);
  pinMode(BEP_FC51, INPUT);
  pinMode(BEP_LED, OUTPUT);
  pinMode(LED_DO, OUTPUT);

  // HANH LANG
  pinMode(HL_FC51, INPUT);
  pinMode(HL_LDR, INPUT);
  pinMode(HL_LED1, OUTPUT);
  pinMode(HL_LED2, OUTPUT);

  // Tat tat ca LED
  digitalWrite(PK_LED, LOW);
  digitalWrite(BEP_LED, LOW);
  digitalWrite(LED_DO, LOW);
  digitalWrite(HL_LED1, LOW);
  digitalWrite(HL_LED2, LOW);

  updateBedroomLED();

  analogReadResolution(12);

  // Khoi dong DHT11
  dht.begin();

  // Khoi dong MQ2
  gasStart = millis();

  // Khoi dong I2C
  Wire.begin(OLED_SDA, OLED_SCL);
  Wire.setClock(100000);

  // Tim OLED tai 0x3C hoac 0x3D
  byte oledAddress = 0;

  Wire.beginTransmission(0x3C);

  if (Wire.endTransmission() == 0) {

    oledAddress = 0x3C;

  } else {

    Wire.beginTransmission(0x3D);

    if (Wire.endTransmission() == 0) {
      oledAddress = 0x3D;
    }
  }

  // Khoi dong OLED neu tim thay
  if (oledAddress != 0) {

    oledReady = display.begin(
      SSD1306_SWITCHCAPVCC,
      oledAddress,
      false,
      false
    );
  }

  if (oledReady) {

    display.clearDisplay();

    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);

    display.setCursor(0, 10);
    display.println("SMART HOME ESP32");

    display.setCursor(0, 30);
    display.println("SYSTEM READY");

    display.display();

    Serial.println("OLED READY");

  } else {

    Serial.println(
      "LOI OLED - HE THONG VAN HOAT DONG"
    );
  }

  // Cau hinh MQTT & Wi-Fi (khong chan setup)
  uint32_t chipId = (uint32_t)(ESP.getEfuseMac() & 0xFFFFFF);
  snprintf(mqttClientId, sizeof(mqttClientId), "ESP32_SmartHome_%06X", chipId);

  mqttClient.setServer(MQTT_BROKER, MQTT_PORT);
  mqttClient.setCallback(mqttCallback);
  mqttClient.setBufferSize(512);

  if (strlen(WIFI_SSID) > 0) {
    WiFi.persistent(false);
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    lastWifiRetry = millis();
    Serial.print("[WIFI] Dang ket noi toi ");
    Serial.println(WIFI_SSID);
  } else {
    Serial.println("[WIFI] Chua cau hinh WIFI_SSID - chay offline");
  }

  Serial.println("======================");
  Serial.println("SMART HOME READY");
  Serial.println("PHONG KHACH READY");
  Serial.println("PHONG NGU READY");
  Serial.println("PHONG BEP READY");
  Serial.println("HANH LANG READY");
  Serial.println("======================");
}

// ==========================================
// 18. CHUONG TRINH CHINH
// ==========================================

void loop() {

  unsigned long now = millis();

  handleLivingRoom(now);

  handleBedroom(now);

  handleKitchen(now);

  handleHallway(now);

  handleMQTT(now);

  publishState(now);

  handleOLED(now);

  showStatus(now);
}
