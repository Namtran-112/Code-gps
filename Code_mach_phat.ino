#include <SPI.h>
#include <LoRa.h>
#include <TinyGPS++.h>
#include <HardwareSerial.h>

#define ss 5
#define rst 14
#define dio0 2

HardwareSerial gpsSerial(2); 
TinyGPSPlus gps;

String deviceID = "BN_001"; 
unsigned long lastSendTime = 0;
int interval = 5000; 

void setup() {
  Serial.begin(115200);
  
  LoRa.setPins(ss, rst, dio0);
  if (!LoRa.begin(433E6)) {
    Serial.println("Loi: Khong khoi tao duoc LoRa!");
    while (1);
  }

  gpsSerial.begin(9600, SERIAL_8N1, 16, 17);
  Serial.println("Mach Phat: Da san sang!");
}

void loop() {
  while (gpsSerial.available() > 0) {
    gps.encode(gpsSerial.read());
  }

  if (millis() - lastSendTime > interval) {
    if (gps.location.isValid()) {
      double lat = gps.location.lat();
      double lng = gps.location.lng();

      String payload = deviceID + "," + String(lat, 6) + "," + String(lng, 6);
      
      Serial.println("Dang gui: " + payload);
      
      LoRa.beginPacket();
      LoRa.print(payload);
      LoRa.endPacket();
    } else {
      Serial.println("Dang tim ve tinh GPS...");
    }
    lastSendTime = millis();
  }
}
