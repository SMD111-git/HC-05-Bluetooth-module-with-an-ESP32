#include <HardwareSerial.h>

// Create UART2
HardwareSerial BTSerial(2);

// HC-05 Connections
#define BT_RX 16   // ESP32 receives from HC-05 TX
#define BT_TX 17   // ESP32 transmits to HC-05 RX

void setup()
{
  Serial.begin(115200);

  // UART2: baud rate, config, RX pin, TX pin
  BTSerial.begin(9600, SERIAL_8N1, BT_RX, BT_TX);

  Serial.println("--------------------------------");
  Serial.println("ESP32 + HC-05 Bluetooth Terminal");
  Serial.println("Waiting for Bluetooth Data...");
  Serial.println("--------------------------------");
}

void loop()
{
  // Phone -> HC05 -> ESP32
  if (BTSerial.available())
  {
    String message = BTSerial.readStringUntil('\n');
    message.trim();

    Serial.println("--------------------------------");
    Serial.print("Received Packet : ");
    Serial.println(message);
    Serial.println("--------------------------------");

    // Send reply back to phone
    BTSerial.print("ACK : ");
    BTSerial.println(message);
  }

  // Optional: PC Serial -> Phone
  if (Serial.available())
  {
    String data = Serial.readStringUntil('\n');
    BTSerial.println(data);
  }

  delay(20);
}
/**
| HC-05 | ESP32                                              |
| ----- | -------------------------------------------------- |
| VCC   | 5V (or 3.3V if your HC-05 breakout supports it)    |
| GND   | GND                                                |
| TXD   | GPIO16 (RX2)                                       |
| RXD   | GPIO17 (TX2, preferably through a voltage divider) |**/
