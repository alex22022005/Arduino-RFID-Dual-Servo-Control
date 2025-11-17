#include <Servo.h>
#include <MFRC522.h>
#include <SPI.h>

#define SS_PIN 10
#define RST_PIN 9

MFRC522 rfid(SS_PIN, RST_PIN); // Create MFRC522 instance
Servo servo1;
Servo servo2;

// Define RFID tag codes
byte tag1[] = {0x13, 0xF2, 0x38, 0xDD}; // Change this to your tag's UID
byte tag2[] = {0x23, 0x4D, 0x25, 0xFC}; // Change this to your tag's UID

void setup() {
  Serial.begin(9600); // Initialize serial communication
  SPI.begin(); // Init SPI bus
  rfid.PCD_Init(); // Init MFRC522
  servo1.attach(8); // Attach servo to pin 8
  servo2.attach(7); // Attach servo to pin 7
}

void loop() {
  // Look for new RFID cards
  if (rfid.PICC_IsNewCardPresent() && rfid.PICC_ReadCardSerial()) {
    byte tag[4] = {rfid.uid.uidByte[0], rfid.uid.uidByte[1], rfid.uid.uidByte[2], rfid.uid.uidByte[3]};
    if (compareTag(tag, tag1)) {
      // Tag 1 detected, move servo1
      servo1.write(90); // Move servo1 to 90 degrees
      delay(5000); // Delay for stability
      servo1.write(0); // Return servo1 to initial position
    } else if (compareTag(tag, tag2)) {
      // Tag 2 detected, move servo2
      servo2.write(90); // Move servo2 to 90 degrees
      delay(5000); // Delay for stability
      servo2.write(0); // Return servo2 to initial position
    } else {
      // Unauthorized tag
      Serial.println("Unauthorized access!");
    }
  }
  rfid.PICC_HaltA(); // Halt PICC
  rfid.PCD_StopCrypto1(); // Stop encryption on PCD
}

bool compareTag(byte tag1[], byte tag2[]) {
  for (int i = 0; i < 4; i++) {
    if (tag1[i] != tag2[i]) {
      return false;
    }
  }
  return true;
}
