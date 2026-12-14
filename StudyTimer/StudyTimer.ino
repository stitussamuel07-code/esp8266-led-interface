#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

// Put your Wi-Fi details here
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Times in minutes
const unsigned long STUDY_MIN = 25;
const unsigned long BREAK_MIN = 5;

// 60000 = real minutes. Set to 1000 to test (1 "minute" = 1 second).
const unsigned long MINUTE_MS = 60000;

const int leds[] = {D1, D2, D5, D6};

ESP8266WebServer server(80);

enum State { IDLE, STUDY, BREAK };
State state = IDLE;
unsigned long startedAt = 0;

void setAll(int value) {
  for (int i = 0; i < 4; i++) digitalWrite(leds[i], value);
}

void startState(State s) {
  state = s;
  startedAt = millis();
  setAll(LOW);
}

unsigned long remainingMs() {
  if (state == IDLE) return 0;
  unsigned long total = (state == STUDY ? STUDY_MIN : BREAK_MIN) * MINUTE_MS;
  unsigned long elapsed = millis() - startedAt;
  return elapsed >= total ? 0 : total - elapsed;
}

void showPage() {
  unsigned long secs = (remainingMs() + 999) / 1000;
  char timeText[12];
  snprintf(timeText, sizeof(timeText), "%02lu:%02lu", secs / 60, secs % 60);

  String title = state == STUDY ? "Study" : state == BREAK ? "Break" : "Ready";

  String p = "<meta name='viewport' content='width=device-width'>";
  if (state != IDLE) p += "<meta http-equiv='refresh' content='1'>";
  p += "<style>body{font-family:sans-serif;text-align:center}"
       "h1{font-size:64px;margin:8px}"
       "a{display:block;margin:8px;padding:16px;background:#ddd;font-size:20px}</style>";
  p += "<h2>" + title + "</h2>";
  if (state != IDLE) p += "<h1>" + String(timeText) + "</h1>";
  p += "<a href='/start'>Start study</a><a href='/stop'>Stop</a>";
  server.send(200, "text/html", p);
}

void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void updateTimer() {
  if (state == IDLE) return;

  unsigned long left = remainingMs();

  if (state == STUDY) {
    if (left == 0) {
      startState(BREAK);
      return;
    }
    // 4 LEDs at the start; one goes off after each quarter of the time
    unsigned long total = STUDY_MIN * MINUTE_MS;
    int lit = (left * 4 + total - 1) / total;
    for (int i = 0; i < 4; i++) digitalWrite(leds[i], i < lit);
  } else {
    if (left == 0) {
      startState(IDLE);
      return;
    }
    // All LEDs blink during the break
    setAll((millis() / 500) % 2);
  }
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) pinMode(leds[i], OUTPUT);
  setAll(LOW);

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println(WiFi.localIP());

  server.on("/", showPage);
  server.on("/start", []() { startState(STUDY); goHome(); });
  server.on("/stop", []() { startState(IDLE); goHome(); });
  server.begin();
}

void loop() {
  server.handleClient();
  updateTimer();
}
