/*
  Smart Tool Management Berbasis RFID & ESP32
  Course: RFID Technology (Teknologi RFID), D4 Automation Engineering Technology, UNJ

  Behaviour (from the project report):
  - RFID RC522 reads the card UID over SPI (13.56 MHz, 3.3 V logic).
  - ESP32 compares the UID with the registered list.
  - Registered card : servo turns to 180 deg (OPEN), then back to 0 deg (LOCK);
                      the transaction is sent to the server by HTTP POST over Wi-Fi.
  - Unregistered    : servo stays at 0 deg (LOCK); NOTHING is sent or saved.
  - A 16x2 LCD (PCF8574 I2C backpack) shows the status and a buzzer gives feedback.
  - Servo pulse: 1.0 ms = 0 deg (lock), 2.0 ms = 180 deg (open), 50 Hz.

  Libraries: MFRC522, ESP32Servo, LiquidCrystal_I2C

  ASSUMPTIONS (the report does not list them, check against your Wokwi schematic):
  pin numbers, LCD I2C address, open duration, LCD/buzzer texts and patterns.
*/

#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <ESP32Servo.h>
#include <WiFi.h>
#include <HTTPClient.h>

// ---------- Pins (ASSUMED) ----------
#define SS_PIN     5     // RC522 SDA/SS
#define RST_PIN    27    // RC522 RST
#define SERVO_PIN  13
#define BUZZER_PIN 4
// RC522 SCK=18, MISO=19, MOSI=23 (default VSPI). LCD I2C: SDA=21, SCL=22.

// ---------- Network (replace with your own) ----------
const char* WIFI_SSID     = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";
const char* SERVER_URL    = "http://YOUR_SERVER_IP/smart-tool/save_log.php";

// ---------- Servo ----------
const int LOCK_ANGLE = 0;
const int OPEN_ANGLE = 180;
const unsigned long OPEN_TIME_MS = 5000;   // ASSUMED

// ---------- Registered cards (replace with your own UIDs) ----------
// UID format: uppercase hex without separators, e.g. "F4441506".
struct User { const char* uid; const char* name; };
User users[] = {
  { "AABBCCDD", "Teknisi A" },
  { "11223344", "Teknisi B" },
};
const int USER_COUNT = sizeof(users) / sizeof(users[0]);

LiquidCrystal_I2C lcd(0x27, 16, 2);   // address ASSUMED (PCF8574: 0x27, PCF8574A: 0x3F)
MFRC522 rfid(SS_PIN, RST_PIN);
Servo lockServo;

// ---------- Helpers ----------
String readUID() {
  String uid = "";
  for (byte i = 0; i < rfid.uid.size; i++) {
    if (rfid.uid.uidByte[i] < 0x10) uid += "0";
    uid += String(rfid.uid.uidByte[i], HEX);
  }
  uid.toUpperCase();
  return uid;
}

int findUser(const String& uid) {
  for (int i = 0; i < USER_COUNT; i++) {
    if (uid.equals(users[i].uid)) return i;
  }
  return -1;
}

String urlEncode(const String& s) {
  String out = "";
  for (size_t i = 0; i < s.length(); i++) {
    char c = s[i];
    if (isalnum(c)) out += c;
    else { char buf[4]; sprintf(buf, "%%%02X", (unsigned char)c); out += buf; }
  }
  return out;
}

void showLCD(const String& line1, const String& line2) {
  lcd.clear();
  lcd.setCursor(0, 0); lcd.print(line1);
  lcd.setCursor(0, 1); lcd.print(line2);
}

void showIdle() { showLCD("Tempelkan Kartu", ""); }

void beep(int ms) {
  digitalWrite(BUZZER_PIN, HIGH);
  delay(ms);
  digitalWrite(BUZZER_PIN, LOW);
}

void connectWiFi() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) delay(500);
  Serial.println(WiFi.status() == WL_CONNECTED ? "WiFi connected" : "WiFi not connected");
}

// Sends the device state to the server (HTTP POST).
// saveLog = true -> the server also stores a row in the access history.
void sendToServer(const String& status, const String& name, const String& uid,
                  const String& servo, bool saveLog) {
  if (WiFi.status() != WL_CONNECTED) connectWiFi();
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.begin(SERVER_URL);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");
  String body = "status=" + urlEncode(status) +
                "&name="  + urlEncode(name) +
                "&uid="   + urlEncode(uid) +
                "&servo=" + servo +
                "&log="   + (saveLog ? "1" : "0");
  int code = http.POST(body);
  Serial.println("POST " + String(code));
  http.end();
}

// ---------- Arduino ----------
void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin();
  lcd.init();
  lcd.backlight();

  SPI.begin();
  rfid.PCD_Init();

  lockServo.setPeriodHertz(50);
  lockServo.attach(SERVO_PIN, 1000, 2000);   // 1.0 ms -> 0 deg, 2.0 ms -> 180 deg
  lockServo.write(LOCK_ANGLE);

  showLCD("Smart Tool Mgmt", "Menghubungkan...");
  connectWiFi();
  sendToServer("Menunggu Kartu", "", "", "LOCK", false);
  showIdle();
}

void loop() {
  if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()) return;

  String uid = readUID();
  Serial.println("UID: " + uid);
  int idx = findUser(uid);

  if (idx >= 0) {
    // Registered card: open, log, then lock again
    String name = users[idx].name;
    showLCD("Akses Diterima", name);
    beep(150);
    lockServo.write(OPEN_ANGLE);
    sendToServer("AKSES DITERIMA", name, uid, "OPEN", true);
    delay(OPEN_TIME_MS);
    lockServo.write(LOCK_ANGLE);
    sendToServer("AKSES DITERIMA", name, uid, "LOCK", false);
  } else {
    // Unregistered card: servo stays locked, nothing is sent or saved
    showLCD("Akses Ditolak", "Kartu Tidak Valid");
    beep(600);
    delay(1500);
  }

  showIdle();
  rfid.PICC_HaltA();
  rfid.PCD_StopCrypto1();
}
