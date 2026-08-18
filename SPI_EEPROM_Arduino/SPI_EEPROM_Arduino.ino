#include <SPI.h>

#define EEPROM_CS 10

#define EEPROM_WREN  0x06
#define EEPROM_WRITE 0x02
#define EEPROM_READ  0x03
#define EEPROM_RDSR  0x05

void eepromWriteEnable() {
  digitalWrite(EEPROM_CS, LOW);
  SPI.transfer(EEPROM_WREN);
  digitalWrite(EEPROM_CS, HIGH);
}

void eepromWriteByte(unsigned int address, byte data) {
  eepromWriteEnable();

  digitalWrite(EEPROM_CS, LOW);

  SPI.transfer(EEPROM_WRITE);
  SPI.transfer(highByte(address));
  SPI.transfer(lowByte(address));
  SPI.transfer(data);

  digitalWrite(EEPROM_CS, HIGH);

  delay(5);   
}

byte eepromReadByte(unsigned int address) {

  digitalWrite(EEPROM_CS, LOW);

  SPI.transfer(EEPROM_READ);
  SPI.transfer(highByte(address));
  SPI.transfer(lowByte(address));

  byte data = SPI.transfer(0x00);

  digitalWrite(EEPROM_CS, HIGH);

  return data;
}

void setup() {

  Serial.begin(9600);

  pinMode(EEPROM_CS, OUTPUT);
  digitalWrite(EEPROM_CS, HIGH);

  SPI.begin();

  Serial.println("================================");
  Serial.println("       SPI EEPROM PROJECT");
  Serial.println("================================");

  delay(1000);

  byte dataToWrite[] = {
    10, 20, 30, 40, 50
  };

  byte dataRead[5];

  Serial.println("Writing data to EEPROM...");

  for (int i = 0; i < 5; i++) {
    eepromWriteByte(i, dataToWrite[i]);

    Serial.print("Address ");
    Serial.print(i);
    Serial.print(" -> Written: ");
    Serial.println(dataToWrite[i]);
  }

  Serial.println();
  Serial.println("Reading data from EEPROM...");

  for (int i = 0; i < 5; i++) {

    dataRead[i] = eepromReadByte(i);

    Serial.print("Address ");
    Serial.print(i);
    Serial.print(" -> Read: ");
    Serial.println(dataRead[i]);
  }

  Serial.println();
  Serial.println("--------------------------------");

  bool match = true;

  for (int i = 0; i < 5; i++) {
    if (dataToWrite[i] != dataRead[i]) {
      match = false;
    }
  }

  if (match) {
    Serial.println("DATA MATCH");
    Serial.println("SPI COMMUNICATION SUCCESS");
  }
  else {
    Serial.println("DATA MISMATCH");
    Serial.println("SPI COMMUNICATION FAILED");
  }

  Serial.println("--------------------------------");
}

void loop() {
}