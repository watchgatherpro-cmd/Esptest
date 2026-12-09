#include <SPI.h>

#define SCK_PIN  14
#define MISO_PIN 12
#define MOSI_PIN 13
#define CSN_PIN  5
#define CE_PIN   4

void setup() {
  Serial.begin(115200);
  delay(2000);
  
  pinMode(CSN_PIN, OUTPUT);
  digitalWrite(CSN_PIN, HIGH);
  
  pinMode(CE_PIN, OUTPUT);
  digitalWrite(CE_PIN, LOW);
  
  SPI.begin(SCK_PIN, MISO_PIN, MOSI_PIN, CSN_PIN);
  SPI.setFrequency(1000000); 
  
  Serial.println("بدء اختبار SPI...");
  
  digitalWrite(CSN_PIN, LOW);
  SPI.transfer(0xFF); 
  byte status = SPI.transfer(0x00); 
  digitalWrite(CSN_PIN, HIGH);
  
  Serial.print("قيمة سجل الحالة: 0x");
  Serial.println(status, HEX);
  
  if (status == 0x00 || status == 0xFF) {
    Serial.println("❌ فشل: لا توجد استجابة (تحقق من MISO والطاقة)");
  } else {
    Serial.println("✅ نجح: الوحدة تستجيب!");
  }
}

void loop() {}
