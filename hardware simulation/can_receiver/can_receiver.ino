#include <mcp_can.h>
#include <SPI.h>
#include <LiquidCrystal_I2C.h>

// MCP2515 wiring
#define CAN_CS 10
#define CAN_INT 2
MCP_CAN CAN(CAN_CS);

// LED pin
#define LED_PIN 6

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

void setup() {
  Serial.begin(115200);

  // LED setup
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  // LCD setup
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0,0);
  lcd.print("Waiting for CAN setup");

  Serial.println("init CAN Receiver...");
  if (CAN.begin(MCP_ANY, CAN_500KBPS, MCP_16MHZ) == CAN_OK) {
    Serial.println("CAN OK");
  } else {
    Serial.println("CAN FAIL");
    lcd.setCursor(0,1);
    lcd.print("CAN FAIL");
    while (1);
  }

  CAN.setMode(MCP_NORMAL);
}

void loop() {
  if (!digitalRead(CAN_INT)) {
    long unsigned int rxId;
    unsigned char len = 0;
    unsigned char buf[8];

    CAN.readMsgBuf(&rxId, &len, buf);

    if (rxId == 0x100 && len == 2) {
      int distance = buf[0];
      int light = buf[1];

      Serial.print("Receiving -> Dist=");
      Serial.print(distance);
      Serial.print(" cm  | Light=");
      Serial.println(light);

      if (light < 40) {    
        digitalWrite(LED_PIN, HIGH);
      } else {
        digitalWrite(LED_PIN, LOW);
      }

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Dist:");
      lcd.print(distance);
      lcd.print(" cm");

      lcd.setCursor(0, 1);
      lcd.print("Light:");
      lcd.print(light);
    }
  }
}
