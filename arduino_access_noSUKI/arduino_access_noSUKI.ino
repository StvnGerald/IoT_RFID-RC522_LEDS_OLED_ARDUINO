#include <SPI.h>
#include <MFRC522.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128 
#define SCREEN_HEIGHT 64 
#define OLED_RESET    -1 
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

#define SS_PIN 10
#define RST_PIN 9
MFRC522 myRFID(SS_PIN, RST_PIN);

int pinLED_RED = 2;
int pinLED_GREEN = 7;

void setup() {
  Serial.begin(9600);
  SPI.begin();
  myRFID.PCD_Init();
  
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("OLED gagal diinisialisasi"));
    for(;;);
  }
  
  display.clearDisplay();
  display.setTextColor(WHITE);
  
  pinMode(pinLED_RED, OUTPUT);
  pinMode(pinLED_GREEN, OUTPUT);

  // PERBAIKAN: Harus 2 parameter
  updateOLED("Scan your", "card...");
}

void loop() {
  // Tampilan standby
  updateOLED("Waiting...", "Scan Your Card");

  if (! myRFID.PICC_IsNewCardPresent()) return;
  if (! myRFID.PICC_ReadCardSerial()) return;

  Serial.print("User ID tag : ");
  String content = "";
  for (byte i = 0; i < myRFID.uid.size; i++) {
    content.concat(String(myRFID.uid.uidByte[i] < 0x10 ? " 0" : " "));
    content.concat(String(myRFID.uid.uidByte[i], HEX));
  }

  Serial.println(content);
  content.toUpperCase();
  
  if(content.substring(1) == "E3 43 40 34") {
    Serial.println("Access Granted!");
    updateOLED("ACCESS", "GRANTED"); // 2 baris
    digitalWrite(pinLED_GREEN, HIGH);
    delay(2000);
    digitalWrite(pinLED_GREEN, LOW);
  } else {
    Serial.println("Access Denied!");
    updateOLED("Walah", "SUKI DILARANG MASUK"); // 2 baris
    digitalWrite(pinLED_RED, HIGH);
    delay(2000);
    digitalWrite(pinLED_RED, LOW);
  }

  Serial.println();
}

// Fungsi pembantu
void updateOLED(String line1, String line2) {
  display.clearDisplay();
  display.setTextSize(1);      
  display.setCursor(0, 0);    
  display.println(line1);
  
  display.setTextSize(2); 
  display.setCursor(0, 25);    
  display.println(line2);
  display.display();
}