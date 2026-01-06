/* SÜRTÜNME ÖLÇÜM PROJESİ 
*/

// --- 1. BLYNK AYARLARI ---
#define BLYNK_TEMPLATE_ID "TMPL6CR1QYsTy"
#define BLYNK_TEMPLATE_NAME "SurtunmeOlcum"
#define BLYNK_AUTH_TOKEN "fdLPQ9yqDXytC3ENakJ6ExVlD0IDECZf"

#define BLYNK_PRINT Serial

#include <WiFi.h>
#include <WiFiClient.h>
#include <BlynkSimpleEsp32.h>
#include "ThingSpeak.h"
#include <Wire.h> 
#include <LiquidCrystal_I2C.h> 

// --- LCD AYARLARI ---
LiquidCrystal_I2C lcd(0x27, 16, 2); 

// --- WIFI KİMLİKLERİ ---
char auth[] = BLYNK_AUTH_TOKEN;
char ssid[] = "Nilsu Iphone";
char pass[] = "11223344";

WiFiClient client;

// --- THINGSPEAK KANALLARI ---
// 1. KANAL: Karton
unsigned long channelID_Karton = 3219405;
const char* apiKey_Karton = "SXSO95BVGE1R4EIF"; 

// 2. KANAL: Zımpara
unsigned long channelID_Poset = 3219406;      
const char* apiKey_Poset = "LDPRPJDUQCFWBGYI";

// 3. KANAL: Mikrofiber Bez
unsigned long channelID_MikrofiberBez = 3219407;     
const char* apiKey_MikrofiberBez = "4G36BLBGK2PK6RCT";

// --- PINLER ---
const int sensorUst = 18; 
const int sensorAlt = 19;

// --- FİZİKSEL GEOMETRİ ---
const float rampaYukseklik = 0.23; 
const float rampaTaban = 0.34;
const float rampaHipotenus = sqrt(sq(rampaYukseklik) + sq(rampaTaban)); 
const float olcumMesafesi = 0.38; 

const float g = 9.80665; 
float sin_theta = rampaYukseklik / rampaHipotenus;
float cos_theta = rampaTaban / rampaHipotenus;

// Değişkenler
unsigned long t_basla = 0, t_bitis = 0;
float sure = 0, hiz = 0, ivme = 0, mu = 0;
int zeminID = 0;

void setup() {
  Serial.begin(115200);
  pinMode(sensorUst, INPUT);
  pinMode(sensorAlt, INPUT);

  // --- LCD BAŞLATMA ---
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Baglaniyor...");

  // WiFi ve Blynk
  Serial.println("Blynk ve WiFi Baglaniyor...");
  Blynk.begin(auth, ssid, pass);
  ThingSpeak.begin(client);

  Serial.println("\n--- SISTEM HAZIR ---");
  
  // LCD'ye Hazır Mesajı
  lcd.clear();
  lcd.setCursor(0,0); lcd.print("Sistem Hazir!");
  lcd.setCursor(0,1); lcd.print("Zemin Sec: 1-2-3");
}

void loop() {
  Blynk.run(); 

  // 1. Zemin Seçimi
  if (Serial.available() > 0 && zeminID == 0) {
    zeminID = Serial.parseInt();
    if(zeminID > 0 && zeminID <= 3) {
       Serial.print("Secilen Zemin ID: "); Serial.println(zeminID);
       Serial.println("Arabayi birakabilirsiniz...");
       Blynk.virtualWrite(V4, zeminID); 
       
       // LCD Bilgilendirme
       lcd.clear();
       lcd.setCursor(0,0); 
       lcd.print("Zemin: "); lcd.print(zeminID);
       lcd.setCursor(0,1); 
       lcd.print("Araci Birak...");
    }
  }

  // 2. Başlangıç (Üst Sensör)
  if (zeminID != 0 && digitalRead(sensorUst) == LOW && t_basla == 0) {
    t_basla = micros();
    Serial.println("Sure basladi...");
    
    // LCD Anlık Durum
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("Olcum Yapiliyor");
    lcd.setCursor(0,1); lcd.print(">>> >>> >>>");
  }

  // 3. Bitiş (Alt Sensör)
  if (t_basla != 0 && digitalRead(sensorAlt) == LOW && t_bitis == 0) {
    t_bitis = micros();
    Serial.println("Sure durdu!");

    // --- HESAPLAMALAR ---
    sure = (float)(t_bitis - t_basla) / 1000000.0; 
    ivme = (2.0 * olcumMesafesi) / sq(sure);
    hiz = ivme * sure;
    float teorikMaxIvme = g * sin_theta;
    mu = (teorikMaxIvme - ivme) / (g * cos_theta);

    // --- LCD SONUÇ EKRANI ---
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("t:"); lcd.print(sure, 3); // Süre 
    lcd.print("s v:"); lcd.print(hiz, 2); // Hız
    
    lcd.setCursor(0,1);
    lcd.print("Mu:"); lcd.print(mu, 2); // Sürtünme
    lcd.print(" Z:"); lcd.print(zeminID); // Zemin ID

    // --- SERIAL ---
    Serial.println("------- SONUCLAR -------");
    Serial.printf("Zemin: %d | Hiz: %.4f | İvme: %.4f | Sure: %.4f | Mu: %.4f\n", zeminID, hiz, ivme, sure, mu);

    // --- BLYNK ---
    Blynk.virtualWrite(V0, sure);      
    Blynk.virtualWrite(V1, hiz);       
    Blynk.virtualWrite(V2, ivme);      
    Blynk.virtualWrite(V3, mu);        
    
    // --- THINGSPEAK ---
    unsigned long hedefChannel = 0;
    const char* hedefKey = "";

    if (zeminID == 1) { hedefChannel = channelID_Karton; hedefKey = apiKey_Karton; } 
    else if (zeminID == 2) { hedefChannel = channelID_Poset; hedefKey = apiKey_Poset; } 
    else if (zeminID == 3) { hedefChannel = channelID_MikrofiberBez; hedefKey = apiKey_MikrofiberBez; }

    ThingSpeak.setField(1, sure);
    ThingSpeak.setField(2, hiz);
    ThingSpeak.setField(3, mu);
    ThingSpeak.setField(4, ivme); 

    int response = ThingSpeak.writeFields(hedefChannel, hedefKey);
    if(response == 200) Serial.println("ThingSpeak OK.");
    else Serial.println("ThingSpeak Hata: " + String(response));

    // Reset
    t_basla = 0; t_bitis = 0; zeminID = 0;
    Serial.println("\nYeni deney icin Zemin ID giriniz...");
    
    delay(5000); 
    lcd.clear();
    lcd.setCursor(0,0); lcd.print("Yeni Deney Icin");
    lcd.setCursor(0,1); lcd.print("Zemin Sec: 1-2-3");
  }
}