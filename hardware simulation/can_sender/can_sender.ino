#include <mcp_can.h>
#include <SPI.h>

#define CAN_CS 10
#define CAN_INT 2

MCP_CAN CAN(CAN_CS);

#define TRIG 6
#define ECHO 7
#define LDR A0

long readUltrasonic() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH);
  long distance = duration * 0.034 / 2;
  if (distance > 255) distance = 255;
  return distance;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  Serial.println("Init MCP2515...");

  if (CAN.begin(MCP_ANY, CAN_500KBPS, MCP_16MHZ) == CAN_OK)
    Serial.println("CAN BUS OK");
  else
    Serial.println("CAN FAIL");

  CAN.setMode(MCP_NORMAL);
}

void loop() {
  int distance = readUltrasonic();
  int light = analogRead(LDR) / 4;

  byte data[2] = { distance, light };

  Serial.print("Sending -> Dist: ");
  Serial.print(distance);
  Serial.print("  Light: ");
  Serial.print(light);

  byte sndStat = CAN.sendMsgBuf(0x100, 0, 2, data);

  if (sndStat == CAN_OK) {
    Serial.println("   [SENT]");
  } else {
    Serial.println("   [NACK]");
  }

  delay(500);
}
