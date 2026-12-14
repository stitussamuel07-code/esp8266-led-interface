#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>
#include <ESP8266HTTPClient.h>
#include <EEPROM.h>

// Put your Wi-Fi details here
const char* ssid = "YOUR_WIFI_NAME";
const char* password = "YOUR_WIFI_PASSWORD";

// Starting city, used until you pick one from your phone
struct Place {
  uint32_t marker;
  char name[40];
  float latitude;
  float longitude;
};
const uint32_t MARKER = 0x57454154;   // shows that a city has been saved
Place place = {MARKER, "Kuala Lumpur", 3.14, 101.69};
String message = "";

// Limits
const int RAIN_PERCENT = 50;   // umbrella warning at or above this chance
const float HOT_C = 32;        // hot at or above this
const float COOL_C = 26;       // cool at or below this

const int LED_RAIN = D1;
const int LED_HOT = D2;
const int LED_NICE = D5;
const int LED_COOL = D6;

ESP8266WebServer server(80);

bool haveData = false;
float maxTemp = 0;
float nowTemp = 0;
int rainChance = 0;
unsigned long lastTry = 0;

// Returns the first number in the list that follows "name":[
bool readValue(const String& json, const String& name, float& value) {
  String key = "\"" + name + "\":[";
  int start = json.indexOf(key);
  if (start < 0) return false;
  start += key.length();
  if (!isDigit(json[start]) && json[start] != '-') return false;
  value = json.substring(start).toFloat();
  return true;
}

void fetchWeather() {
  lastTry = millis();

  String url = String("http://api.open-meteo.com/v1/forecast?latitude=") + String(place.latitude, 4) +
               "&longitude=" + String(place.longitude, 4) +
               "&current=temperature_2m"
               "&daily=temperature_2m_max,precipitation_probability_max"
               "&timezone=auto&forecast_days=1";

  WiFiClient client;
  HTTPClient http;
  haveData = false;

  if (http.begin(client, url)) {
    int code = http.GET();
    if (code == 200) {
      String json = http.getString();
      float t, r;
      // Current temperature is inside the "current" block
      int at = json.indexOf("\"current\":{");
      if (at >= 0) at = json.indexOf("\"temperature_2m\":", at);
      if (at >= 0 && readValue(json, "temperature_2m_max", t) &&
          readValue(json, "precipitation_probability_max", r)) {
        maxTemp = t;
        nowTemp = json.substring(at + 17).toFloat();
        rainChance = (int)r;
        haveData = true;
      }
    }
    Serial.printf("HTTP %d, temp %.1f C, rain %d%%, ok %d\n",
                  code, maxTemp, rainChance, haveData);
    http.end();
  }
}

// Makes text safe to put inside a web address
String urlEncode(const String& text) {
  String out;
  for (unsigned int i = 0; i < text.length(); i++) {
    uint8_t c = text[i];
    if (isAlphaNumeric(c)) {
      out += (char)c;
    } else {
      char hex[4];
      snprintf(hex, sizeof(hex), "%%%02X", c);
      out += hex;
    }
  }
  return out;
}

// Looks up a city by name and saves it
bool findCity(const String& city) {
  String url = "http://geocoding-api.open-meteo.com/v1/search?count=1&name=" + urlEncode(city);

  WiFiClient client;
  HTTPClient http;
  bool found = false;

  if (http.begin(client, url)) {
    if (http.GET() == 200) {
      String json = http.getString();
      int nameAt = json.indexOf("\"name\":\"");
      int latAt = json.indexOf("\"latitude\":");
      int lonAt = json.indexOf("\"longitude\":");
      if (nameAt >= 0 && latAt >= 0 && lonAt >= 0) {
        nameAt += 8;
        String name = json.substring(nameAt, json.indexOf('"', nameAt));
        strlcpy(place.name, name.c_str(), sizeof(place.name));
        place.latitude = json.substring(latAt + 11).toFloat();
        place.longitude = json.substring(lonAt + 12).toFloat();
        EEPROM.put(0, place);
        EEPROM.commit();
        found = true;
      }
    }
    http.end();
  }
  return found;
}

void goHome() {
  server.sendHeader("Location", "/");
  server.send(303);
}

void updateLeds() {
  bool blink = (millis() / 500) % 2;

  if (!haveData) {   // all blink: no weather yet
    digitalWrite(LED_RAIN, blink);
    digitalWrite(LED_HOT, blink);
    digitalWrite(LED_NICE, blink);
    digitalWrite(LED_COOL, blink);
    return;
  }

  digitalWrite(LED_RAIN, rainChance >= RAIN_PERCENT && blink);
  digitalWrite(LED_HOT, nowTemp >= HOT_C);
  digitalWrite(LED_NICE, nowTemp > COOL_C && nowTemp < HOT_C);
  digitalWrite(LED_COOL, nowTemp <= COOL_C);
}

void showPage() {
  String p = "<meta charset='utf-8'><meta name='viewport' content='width=device-width'>"
             "<body style='font-family:sans-serif;text-align:center'>"
             "<h2>Weather today</h2>";
  p += "<h3>" + String(place.name) + "</h3>";
  if (haveData) {
    p += "<h1>" + String(nowTemp, 1) + " &deg;C</h1><p>Right now</p>";
    p += "<p>Today's high: " + String(maxTemp, 1) + " &deg;C</p>";
    p += "<p>Chance of rain: " + String(rainChance) + "%</p>";
    p += rainChance >= RAIN_PERCENT ? "<h2>Take an umbrella</h2>" : "<p>No umbrella needed</p>";
  } else {
    p += "<p>Could not get the weather</p>";
  }
  p += "<form action='/city'><input name='q' placeholder='City name' maxlength='39' required> "
       "<button>Change city</button></form>";
  p += "<p>" + message + "</p>";
  message = "";
  p += "<a href='/refresh'>Refresh</a></body>";
  server.send(200, "text/html", p);
}

void setup() {
  Serial.begin(115200);
  pinMode(LED_RAIN, OUTPUT);
  pinMode(LED_HOT, OUTPUT);
  pinMode(LED_NICE, OUTPUT);
  pinMode(LED_COOL, OUTPUT);

  // Load the last city you picked
  EEPROM.begin(sizeof(Place));
  Place saved;
  EEPROM.get(0, saved);
  if (saved.marker == MARKER) place = saved;

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println();
  Serial.println(WiFi.localIP());

  server.on("/", showPage);
  server.on("/refresh", []() {
    fetchWeather();
    goHome();
  });
  server.on("/city", []() {
    String city = server.arg("q");
    city.trim();
    if (city.length() > 0 && findCity(city)) fetchWeather();
    else message = "City not found. Check the spelling and try again.";
    goHome();
  });
  server.begin();

  fetchWeather();
}

void loop() {
  server.handleClient();

  // Update every 5 minutes, or every minute after a failure
  unsigned long wait = haveData ? 5UL * 60000 : 60000UL;
  if (millis() - lastTry >= wait) fetchWeather();

  updateLeds();
}
