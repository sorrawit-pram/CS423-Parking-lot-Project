#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// ---------------- WIFI ----------------
const char* ssid = "WIFINAME"; // -- change this to your wifi name
const char* password = "WIFIPASSWORD"; // -- change this to your wifi password

// ---------------- SERVER ----------------
// ngrok URL + /data
const char* serverName = "NgrokURL/data"; // -- change this to ur Ngrok URL+/data Example.https://xxxxx.ngrok-free.dev/data

// ---------------- PIN MAP ----------------
const int trigPins[3] = {25, 26, 14};
const int echoPins[3] = {32, 33, 35}; 

// ---------------- PARK CONFIG ----------------
const int PARK_COUNT = 3;

// ถ้าระยะน้อยกว่าหรือเท่ากับ 10 cm = มีรถจอด
const int occupiedThreshold = 5; // cm

bool isOccupied[PARK_COUNT] = {false, false, false};
unsigned long startTime[PARK_COUNT] = {0, 0, 0};
unsigned long totalParkingTime[PARK_COUNT] = {0, 0, 0};

// ---------------- READ DISTANCE ----------------
long readDistanceCM(int trigPin, int echoPin) {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);

  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000); // timeout 30ms

  if (duration == 0) {
    return -1; // อ่านไม่ได้
  }

  long distance = duration * 0.034 / 2;
  return distance;
}

// ---------------- SEND DATA ----------------
void sendParkingData(int slot, String statusMsg, unsigned long parkingTime, long distance) {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("WiFi disconnected, skip sending");
    return;
  }

  WiFiClientSecure client;
  client.setInsecure(); // ใช้กับ ngrok HTTPS

  HTTPClient http;

  Serial.print("Sending to: ");
  Serial.println(serverName);

  http.begin(client, serverName);
  http.addHeader("Content-Type", "application/json");

  String json = "{";
  json += "\"slot\":" + String(slot) + ",";
  json += "\"status\":\"" + statusMsg + "\",";
  json += "\"time\":" + String(parkingTime) + ",";
  json += "\"distance\":" + String(distance);
  json += "}";

  Serial.print("JSON: ");
  Serial.println(json);

  int httpResponseCode = http.POST(json);

  Serial.print("POST Park ");
  Serial.print(slot);
  Serial.print(" -> HTTP Response: ");
  Serial.println(httpResponseCode);

  if (httpResponseCode > 0) {
    String response = http.getString();
    Serial.println("Response body: " + response);
  } else {
    Serial.print("HTTP Error: ");
    Serial.println(http.errorToString(httpResponseCode));
  }

  http.end();
}

// ---------------- WIFI CONNECT ----------------
void connectWiFi() {
  Serial.print("Connecting WiFi");

  WiFi.mode(WIFI_STA);
  WiFi.begin(ssid, password);

  int retry = 0;

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    retry++;

    if (retry > 40) {
      Serial.println("\nWiFi connect timeout. Restarting WiFi...");
      WiFi.disconnect();
      delay(1000);
      WiFi.begin(ssid, password);
      retry = 0;
    }
  }

  Serial.println("\nWiFi connected");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  for (int i = 0; i < PARK_COUNT; i++) {
    pinMode(trigPins[i], OUTPUT);
    pinMode(echoPins[i], INPUT);
    digitalWrite(trigPins[i], LOW);
  }

  connectWiFi();
}

// ---------------- LOOP ----------------
void loop() {
  if (WiFi.status() != WL_CONNECTED) {
    connectWiFi();
  }

  for (int i = 0; i < PARK_COUNT; i++) {
    long distance = readDistanceCM(trigPins[i], echoPins[i]);

    String statusMsg = "free";

    Serial.print("Park ");
    Serial.print(i + 1);
    Serial.print(" : ");

    if (distance == -1) {
      Serial.println("No echo / timeout");
      statusMsg = "free";
      isOccupied[i] = false;
      totalParkingTime[i] = 0;
    } else {
      Serial.print(distance);
      Serial.print(" cm");

      if (distance > 0 && distance <= occupiedThreshold) {
        if (!isOccupied[i]) {
          isOccupied[i] = true;
          startTime[i] = millis();
        }

        totalParkingTime[i] = (millis() - startTime[i]) / 1000;
        statusMsg = "occupied";

        Serial.print(" | FULL | Time: ");
        Serial.print(totalParkingTime[i]);
        Serial.println(" sec");
      } else {
        if (isOccupied[i]) {
          Serial.print(" | Car left | Last Time: ");
          Serial.print(totalParkingTime[i]);
          Serial.println(" sec");
        } else {
          Serial.println(" | FREE");
        }

        isOccupied[i] = false;
        totalParkingTime[i] = 0;
        statusMsg = "free";
      }
    }

    sendParkingData(i + 1, statusMsg, totalParkingTime[i], distance);

    delay(150); // กัน ultrasonic รบกวนกันเอง
  }

  Serial.println("-----------------------------");
  delay(2000);
}
