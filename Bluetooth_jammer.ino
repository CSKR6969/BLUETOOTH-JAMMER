#include <SPI.h>
#include "RF24.h"

// ESP32 SPI Pin Assignment:
// CE  -> GPIO 4
// CSN -> GPIO 5
RF24 radio(4, 5);

void setup() {
  Serial.begin(115200);
  pinMode(2, OUTPUT);
  digitalWrite(2, LOW);
 
  delay(1000);
  
  if (radio.begin()) {
    delay(200);
    radio.setAutoAck(false); 
    radio.stopListening();
    radio.setRetries(0, 0);
    radio.setPayloadSize(5);
    radio.setAddressWidth(3);
    radio.setPALevel(RF24_PA_MAX);
    radio.setDataRate(RF24_2MBPS);
    radio.setCRCLength(RF24_CRC_DISABLED);
    radio.printPrettyDetails();
    
    // Start continuous carrier transmission on channel 45
    radio.startConstCarrier(RF24_PA_MAX, 45);

    // Flash onboard LED on success
    digitalWrite(2, HIGH);
    delay(500); 
    digitalWrite(2, LOW);
    delay(500); 

    Serial.println("NRF24 Radio Started Successfully on ESP32!");
  } else {
    Serial.println("NRF24 Radio Start Failed! Check SPI connections.");
  }
}

void loop() {
  // Rapidly cycle across 2.4 GHz channels (0 to 80)
  for (uint8_t ch = 0; ch < 80; ch++) {
    radio.setChannel(ch);
  }
}