#include "BluetoothSerial.h"

BluetoothSerial SerialBT;

const int LED_PIN = 17;   // Built-in LED on many ESP32 boards

void setup() {
  Serial.begin(115200);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // Bluetooth device name
  SerialBT.begin("ESP32_LED_Control");

  Serial.println("Bluetooth Started");
  Serial.println("Waiting for connection...");
}

void loop() {

  if (SerialBT.available()) {

    char command = SerialBT.read();

    Serial.print("Received: ");
    Serial.println(command);

    if (command == '1') {
      digitalWrite(LED_PIN, HIGH);
      SerialBT.println("LED ON");
      Serial.println("LED ON");
    }

    else if (command == '0') {
      digitalWrite(LED_PIN, LOW);
      SerialBT.println("LED OFF");
      Serial.println("LED OFF");
    }

    else {
      SerialBT.println("Send 1 for ON or 0 for OFF");
    }
  }
}
