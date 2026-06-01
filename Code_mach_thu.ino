#include <WiFi.h>
#include <HTTPClient.h>
#include <SPI.h>
#include <LoRa.h>

const char* ssid = "num";
const char* password = "12345678";
// Thay địa chỉ ip chỗ này nhé tuất đạt chu
const char* serverUrl = "http://192.168.1.128:8080/api/location"; 

#define ss 5
#define rst 14
#define dio0 2

void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Dang ket noi WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi da ket noi! IP: " + WiFi.localIP().toString());

  LoRa.setPins(ss, rst, dio0);
  if (!LoRa.begin(433E6)) {
    Serial.println("Loi: Khong khoi tao duoc LoRa!");
    while (1);
  }
  Serial.println("Mach Thu: Dang lang nghe LoRa...");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String received = "";
    while (LoRa.available()) {
      received += (char)LoRa.read();
    }
    Serial.println("LoRa nhan duoc: " + received);

    int firstComma = received.indexOf(',');
    int secondComma = received.indexOf(',', firstComma + 1);

    if (firstComma > 0 && secondComma > 0) {
      String deviceId = received.substring(0, firstComma);
      String latStr = received.substring(firstComma + 1, secondComma);
      String lngStr = received.substring(secondComma + 1);

      if (WiFi.status() == WL_CONNECTED) {
        HTTPClient http;
        http.begin(serverUrl);
        http.addHeader("Content-Type", "application/json");

        String jsonPayload = "{\"DeviceID\":\"" + deviceId + "\",\"lat\":" + latStr + ",\"lng\":" + lngStr + "}";
        
        Serial.println("Push to Server: " + jsonPayload);
        
        int httpResponseCode = http.POST(jsonPayload);
        
        if (httpResponseCode > 0) {
          String response = http.getString();
          Serial.println("HTTP Code: " + String(httpResponseCode));
          Serial.println("Server Response: " + response);
        } else {
          Serial.println("Loi gui HTTP: " + String(httpResponseCode));
        }
        http.end();
      } else {
        Serial.println("Mat ket noi WiFi!");
      }
    } else {
      Serial.println("Du lieu LoRa sai dinh dang!");
    }
  }
}
