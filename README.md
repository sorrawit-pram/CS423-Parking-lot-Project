# CS423-Parking-lot-Project

Smart Parking System สำหรับตรวจจับสถานะช่องจอดรถด้วย ESP32 และ Ultrasonic Sensor  
แสดงผลแบบ Real-time ผ่าน Node-RED Dashboard และสามารถเปิดให้เข้าผ่าน Internet ด้วย Ngrok

---

## Features

- ตรวจจับสถานะช่องจอดรถ 3 ช่อง
- แสดงสถานะช่องจอดว่า `free` หรือ `occupied`
- คำนวณเวลาการจอดรถแต่ละช่อง
- ส่งข้อมูลจาก ESP32 ไปยัง Node-RED ผ่าน HTTP POST
- แสดงผลผ่าน Dashboard แบบ Real-time
- เก็บประวัติเวลาการจอดย้อนหลัง
- วิเคราะห์ข้อมูลการใช้งานช่องจอด
- ใช้งานผ่าน Ngrok ได้

---

## Hardware Used

- ESP32
- Ultrasonic Sensor HC-SR04 จำนวน 3 ตัว
- Jumper Wires
- Breadboard
- WiFi

---

## Tech Stack

- ESP32
- Arduino IDE
- Node-RED
- Ngrok
- HTTP API
- HTML/CSS/JavaScript Dashboard

---

## Project Structure

```bash
CS423-Parking-lot-Project/
│
├── README.md
├── node-red_flows.json
│
└── sketch_apr29a/
    └── sketch_apr29a.ino
```

---

## Setup

### 1. ติดตั้ง Node.js

ดาวน์โหลด Node.js เวอร์ชัน LTS ได้ที่

```txt
https://nodejs.org
```

---

### 2. ติดตั้ง Node-RED

เปิด Terminal หรือ Command Prompt แล้วรันคำสั่ง

```bash
npm install -g --unsafe-perm node-red
```

---

### 3. ติดตั้ง Ngrok

ไปที่เว็บไซต์

```txt
https://ngrok.com
```

สมัครบัญชีฟรี และดาวน์โหลด Ngrok ให้ตรงกับระบบปฏิบัติการของคุณ

---

### 4. เพิ่ม Ngrok Auth Token

เปิด Terminal แล้วรันคำสั่ง

```bash
ngrok config add-authtoken <YOUR_TOKEN>
```

สามารถดู Token ได้จาก Dashboard ของ Ngrok

---

## วิธีการใช้งาน

### 1. รัน Node-RED

เปิด Terminal แล้วรัน

```bash
node-red
```

จากนั้นเปิด Browser แล้วเข้าไปที่

```txt
http://localhost:1880
```

---

### 2. Import Flow เข้า Node-RED

1. เปิด Node-RED
2. กดเมนูมุมขวาบน
3. เลือก `Import`
4. เลือกไฟล์

```txt
node-red_flows.json
```

5. กด `Import`
6. กด `Deploy`

---

### 3. รัน Ngrok

เปิด Terminal ใหม่ แล้วรัน

```bash
ngrok http 1880
```

จากนั้นจะได้ URL เช่น

```txt
https://xxxxx.ngrok-free.app
```

ให้คัดลอก URL นี้ไว้ใช้ในโค้ด Arduino

---

### 4. ตั้งค่า Arduino Code

เปิดไฟล์

```txt
sketch_apr29a/sketch_apr29a.ino
```

จากนั้นแก้ไขส่วน WiFi

```cpp
const char* ssid = "WIFINAME";
const char* password = "WIFIPASSWORD";
```

ให้เป็นชื่อ WiFi และรหัสผ่านของคุณ

ตัวอย่าง

```cpp
const char* ssid = "MyWiFi";
const char* password = "12345678";
```

---

### 5. ตั้งค่า Server URL

แก้ไขบรรทัดนี้

```cpp
const char* serverName = "NgrokURL/data";
```

ให้เป็น URL ของ Ngrok ตามด้วย `/data`

ตัวอย่าง

```cpp
const char* serverName = "https://xxxxx.ngrok-free.app/data";
```

---

### 6. เลือกบอร์ด ESP32 ใน Arduino IDE

ใน Arduino IDE ให้เลือกบอร์ด ESP32 ให้ถูกต้อง

ตัวอย่าง

```txt
Tools -> Board -> ESP32 Dev Module
```

จากนั้นเลือก Port ให้ตรงกับ ESP32

---

### 7. Upload Code ลง ESP32

กด Upload ใน Arduino IDE  
จากนั้นเปิด Serial Monitor ที่ Baud Rate

```txt
115200
```

---

## Pin Map

| Parking Slot | Trig Pin | Echo Pin |
|---|---:|---:|
| Park 1 | 25 | 32 |
| Park 2 | 26 | 33 |
| Park 3 | 14 | 35 |

---

## Distance Condition

ในโค้ดกำหนดไว้ว่า ถ้าระยะน้อยกว่าหรือเท่ากับ `5 cm` จะถือว่ามีรถจอด

```cpp
const int occupiedThreshold = 5;
```

สามารถปรับค่าได้ตามระยะจริงของ Sensor

---

## API Endpoints

### GET `/parking`

ใช้สำหรับเปิดหน้า Dashboard

```txt
http://localhost:1880/parking
```

หรือผ่าน Ngrok

```txt
https://xxxxx.ngrok-free.app/parking
```

---

### POST `/data`

ESP32 ใช้ส่งข้อมูลสถานะช่องจอดไปยัง Node-RED

ตัวอย่าง JSON ที่ ESP32 ส่ง

```json
{
  "slot": 1,
  "status": "occupied",
  "time": 30,
  "distance": 4
}
```

---

### GET `/data`

ใช้ดึงข้อมูลสถานะช่องจอดล่าสุด

ตัวอย่าง Response

```json
{
  "park1": {
    "status": "occupied",
    "time": 30,
    "distance": 4
  },
  "park2": {
    "status": "free",
    "time": 0,
    "distance": 20
  },
  "park3": {
    "status": "free",
    "time": 0,
    "distance": 18
  }
}
```

---

### GET `/history`

ใช้ดึงข้อมูลประวัติเวลาการจอดย้อนหลัง

---

## Arduino Code

```cpp
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>

// ---------------- WIFI ----------------
const char* ssid = "WIFINAME";
const char* password = "WIFIPASSWORD";

// ---------------- SERVER ----------------
// ngrok URL + /data
const char* serverName = "NgrokURL/data";

// ---------------- PIN MAP ----------------
const int trigPins[3] = {25, 26, 14};
const int echoPins[3] = {32, 33, 35}; 

// ---------------- PARK CONFIG ----------------
const int PARK_COUNT = 3;

// ถ้าระยะน้อยกว่าหรือเท่ากับ 5 cm = มีรถจอด
const int occupiedThreshold = 5;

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

  long duration = pulseIn(echoPin, HIGH, 30000);

  if (duration == 0) {
    return -1;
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
  client.setInsecure();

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

    delay(150);
  }

  Serial.println("-----------------------------");
  delay(2000);
}
```

---

## Dashboard Features

หน้า Dashboard แสดงข้อมูลดังนี้

- ช่องว่างทั้งหมด
- ช่องที่มีรถจอด
- สถานะระบบ Online / Offline
- ช่องจอดที่แนะนำ
- เวลาการจอดของแต่ละช่อง
- วิเคราะห์ค่าเฉลี่ยเวลาจอด
- ประวัติการจอดย้อนหลัง
- วิเคราะห์พฤติกรรมช่องใกล้ทางเข้า

---

## หมายเหตุ

- ต้องรัน Node-RED ก่อนเปิด Dashboard
- ต้องรัน Ngrok ก่อน Upload หรือใช้งาน ESP32
- ทุกครั้งที่เปิด Ngrok ใหม่ URL จะเปลี่ยน ต้องนำ URL ใหม่ไปแก้ใน Arduino Code
- ถ้าใช้ Ngrok แบบ HTTPS ต้องใช้ `WiFiClientSecure` และ `client.setInsecure()`
- ถ้า Dashboard ไม่อัปเดต ให้ตรวจสอบว่า ESP32 ส่งข้อมูลไปที่ `/data` ถูกต้องหรือไม่

---

## Author

CS423 Parking Lot Project

---

## License

This project is for educational purposes.
