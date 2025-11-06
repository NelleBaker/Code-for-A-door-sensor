#include <SPI.h>
#include <MFRC522.h>
#include <LiquidCrystal.h>

#define SS_PIN 10
#define RST_PIN 9
#define BUZZER_PIN 1

MFRC522 rfid(SS_PIN, RST_PIN);

LiquidCrystal lcd(7,6,5,4,3,2);

byte authorizedUID[] = {39, 150, 213, 0, 39, 150, 213, 0};

void setup() {
  Serial.begin(9600);
  analogWrite(8,50);
  lcd.begin(16, 2);
  SPI.begin();
  rfid.PCD_Init();
  Serial.println("Scan an RFID card ..");;
  
}
  



void loop() {
  lcd.clear();
  lcd.setCursor(0, 0);
   if (!rfid.PICC_IsNewCardPresent() || !rfid.PICC_ReadCardSerial()){
    return;
  }
  Serial.print("Card UID: ");
    for (byte i = 0; i < rfid.uid.size; i++) {
        Serial.print(rfid.uid.uidByte[i]);
        Serial.print(" ");
    }

   bool isAuthorized = true;
    
    for (byte i = 0; i < rfid.uid.size; i++) {
        Serial.print(rfid.uid.uidByte[i]);
        Serial.print(" ");
        if (rfid.uid.uidByte[i] != authorizedUID[i]) {
            isAuthorized = false;  // If any byte is different, reject the card
        }
    }
    Serial.println();

    if (isAuthorized) {
        lcd.print("Access Granted!");
        delay(5000);  // Wait for 2 seconds
        lcd.clear();   // Clear the display
    } else {
        lcd.print("Access Denied!");
        tone(BUZZER_PIN, 1000);  // Play sound at 500Hz for 500ms
        delay(500);  // Wait for 500 milliseconds
        noTone(BUZZER_PIN); 
        delay(5000);  // Wait for 2 seconds
        lcd.clear();   // Clear the display
    }
    Serial.println();
    rfid.PICC_HaltA(); 

}
