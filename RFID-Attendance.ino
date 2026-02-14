/*
 * Arduino RFID attendance
 * Known cards sign in and out. Each scan is shown on the display and printed as
 * one CSV row, which tools/serial_to_csv.py saves on a computer with the time.
 */
#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal_I2C.h>

const byte RST_PIN = 9, SS_PIN = 10;
const unsigned long REPEAT_MS = 5000;  // the same card is ignored for this long
const unsigned long MESSAGE_MS = 2500;

struct Person {
  const char *uid;
  const char *name;  // the display fits 16 characters
};
// Scan a card with the Serial Monitor open to see its number, then add it here.
const Person PEOPLE[] = {
  {"73488A2B", "Example person"},
};
const byte PEOPLE_COUNT = sizeof(PEOPLE) / sizeof(PEOPLE[0]);
bool present[PEOPLE_COUNT] = {};

MFRC522 reader(SS_PIN, RST_PIN);
LiquidCrystal_I2C lcd(0x27, 16, 2);  // try 0x3F if the screen stays blank
char lastUid[21] = "";
unsigned long lastScan = 0, messageAt = 0;
bool showingMessage = false;

void show(const char *top, const char *bottom) {
  char line[17];
  snprintf(line, sizeof(line), "%-16s", top);
  lcd.setCursor(0, 0);
  lcd.print(line);
  snprintf(line, sizeof(line), "%-16s", bottom);
  lcd.setCursor(0, 1);
  lcd.print(line);
}

void showIdle() {
  byte inside = 0;
  for (bool here : present) inside += here;
  char text[17];
  snprintf(text, sizeof(text), "%u signed in", inside);
  show("Scan your card", text);
  showingMessage = false;
}

void logScan(const char *uid, const char *name, const char *event) {
  Serial.print(millis() / 1000);
  Serial.print(',');
  Serial.print(uid);
  Serial.print(',');
  Serial.print(name);
  Serial.print(',');
  Serial.println(event);
}

void handleCard(const char *uid) {
  for (byte i = 0; i < PEOPLE_COUNT; i++) {
    if (strcmp(uid, PEOPLE[i].uid) != 0) continue;
    present[i] = !present[i];
    show(PEOPLE[i].name, present[i] ? "Signed in" : "Signed out");
    logScan(uid, PEOPLE[i].name, present[i] ? "in" : "out");
    return;
  }
  show("Unknown card", uid);
  logScan(uid, "", "unknown");
}

void setup() {
  Serial.begin(9600);
  SPI.begin();
  reader.PCD_Init();
  lcd.init();
  lcd.backlight();
  Serial.println(F("uptime_s,uid,name,event"));
  showIdle();
}

void loop() {
  if (showingMessage && millis() - messageAt >= MESSAGE_MS) showIdle();
  if (!reader.PICC_IsNewCardPresent() || !reader.PICC_ReadCardSerial()) return;

  char uid[21] = "";
  for (byte i = 0; i < reader.uid.size && i < 10; i++) sprintf(uid + i * 2, "%02X", reader.uid.uidByte[i]);
  reader.PICC_HaltA();
  reader.PCD_StopCrypto1();

  const bool repeat = strcmp(uid, lastUid) == 0 && millis() - lastScan < REPEAT_MS;
  lastScan = millis();
  if (repeat) return;
  strcpy(lastUid, uid);
  handleCard(uid);
  messageAt = millis();
  showingMessage = true;
}
