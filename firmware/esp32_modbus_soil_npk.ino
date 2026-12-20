/*
 * ESP32 RS485 Modbus RTU Soil NPK, pH & EC Reader (MAX485 Half-Duplex)
 * Open-Source Starter Firmware by Avesh Technologies (https://aveshtech.in)
 * Hardware Kit: https://aveshtech.in/projects/iot-soil-npk-ph-ec-monitoring-station/
 */

#define RX2_PIN   16
#define TX2_PIN   17
#define DE_RE_PIN  4

// Standard Modbus RTU query frames (Slave ID 0x01, Function 0x03, 9600/4800 baud per probe datasheet)
const uint8_t QUERY_NPK[8] = {0x01, 0x03, 0x00, 0x1E, 0x00, 0x03, 0x65, 0xCD};
const uint8_t QUERY_PH[8]  = {0x01, 0x03, 0x00, 0x06, 0x00, 0x01, 0x64, 0x0B};

uint16_t modbusRead(const uint8_t* frame, uint8_t* resp, uint8_t expectedLen) {
  while (Serial2.available()) Serial2.read();
  digitalWrite(DE_RE_PIN, HIGH);
  delay(2);
  Serial2.write(frame, 8);
  Serial2.flush();
  digitalWrite(DE_RE_PIN, LOW);

  unsigned long start = millis();
  uint8_t idx = 0;
  while (millis() - start < 400 && idx < expectedLen) {
    if (Serial2.available()) resp[idx++] = Serial2.read();
  }
  return idx;
}

void setup() {
  Serial.begin(115200);
  Serial2.begin(4800, SERIAL_8N1, RX2_PIN, TX2_PIN); // Change to 9600 if your probe uses 9600 baud
  pinMode(DE_RE_PIN, OUTPUT);
  digitalWrite(DE_RE_PIN, LOW);
  Serial.println("Avesh Tech RS485 Soil NPK/pH Station Ready.");
}

void loop() {
  uint8_t npkBuf[11] = {0};
  uint8_t phBuf[7]   = {0};

  if (modbusRead(QUERY_NPK, npkBuf, 11) >= 9) {
    uint16_t N = (npkBuf[3] << 8) | npkBuf[4];
    uint16_t P = (npkBuf[5] << 8) | npkBuf[6];
    uint16_t K = (npkBuf[7] << 8) | npkBuf[8];
    Serial.printf("Nitrogen: %u mg/kg | Phosphorus: %u mg/kg | Potassium: %u mg/kg\n", N, P, K);
  } else {
    Serial.println("NPK frame timeout — verify 12V probe power, A/B polarity & baud rate (4800/9600).");
  }

  delay(200);
  if (modbusRead(QUERY_PH, phBuf, 7) >= 5) {
    float pH = ((phBuf[3] << 8) | phBuf[4]) / 100.0f;
    Serial.printf("Soil pH: %.2f\n", pH);
  }

  delay(3000);
}
