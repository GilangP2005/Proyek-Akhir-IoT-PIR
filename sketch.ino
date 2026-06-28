#define BLYNK_TEMPLATE_ID "TMPL6J4rSRZf2"
#define BLYNK_TEMPLATE_NAME "Sistem Keamanan PIR"
#define BLYNK_AUTH_TOKEN "YW8sxC9pIxleKdsmhOHbrxZfHif2mWxd"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>

#define PIR_PIN 27
#define LED_PIN 26

char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Wokwi-GUEST"; 
char pass[] = "";            

int pirState = LOW;
int lastPirState = LOW;

void setup() {
  Serial.begin(115200);
  
  pinMode(PIR_PIN, INPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  Serial.println("Menghubungkan ke jaringan WiFi virtual...");
  Blynk.begin(auth, ssid, pass);
  Serial.println("Sistem Keamanan IoT Aktif Terhubung ke Blynk!");
}

void loop() {
  Blynk.run();
  
  pirState = digitalRead(PIR_PIN);
  
  if (pirState == HIGH && lastPirState == LOW) {
    Serial.println("🚨 AWAS! Gerakan terdeteksi!");
    digitalWrite(LED_PIN, HIGH);
    
    Blynk.virtualWrite(V1, 1); 
    Blynk.logEvent("intruder_alert", "PERINGATAN: Terjadi pergerakan di area!");
    
    lastPirState = HIGH;
  } 
  else if (pirState == LOW && lastPirState == HIGH) {
    Serial.println("✅ Area aman.");
    digitalWrite(LED_PIN, LOW);
    
    Blynk.virtualWrite(V1, 0);
    
    lastPirState = LOW;
  }
  
  delay(100); 
}
