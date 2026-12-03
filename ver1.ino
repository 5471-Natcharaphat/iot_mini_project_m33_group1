// กำหนดขาเชื่อมต่อ (ปรับเปลี่ยนได้ตามบอร์ดที่ใช้ เช่น ESP32)
const int WATER_SENSOR_PIN = 4;   // ขา D4 (GPIO 4) รับสัญญาณอนาล็อกเซนเซอร์วัดน้ำ
const int BUZZER_PIN       = 21;  // ขา 21 ต่อบัซเซอร์ (ใช้คำสั่ง tone / noTone)
const int RELAY_PIN        = 22;  // ขา 22 ต่อรีเลย์ (Active LOW: LOW = เปิด, HIGH = ปิด)

// การตั้งค่าระดับน้ำ (เซ็ตระดับน้ำเป็น 1 ซม.)
const float WATER_LEVEL_SET_CM = 1.0;   // ระดับน้ำเป้าหมาย (หน่วย: เซนติเมตร)
const float CALIBRATED_CM      = 1.0;   // ระยะที่ใช้วัดค่าเทียบ (1 ซม.)

// ปรับค่าอนาล็อก 2 ค่านี้ตามที่อ่านได้จริงจาก Serial Monitor
// ESP32 (ADC 12-bit): 0 - 4095 | Arduino 10-bit: 0 - 1023
const int DRY_ANALOG_VALUE     = 0;     // ค่าอนาล็อกตอนน้ำแห้ง (ไม่มีน้ำ)
const int CAL_1CM_ANALOG_VALUE = 1500;  // ค่าอนาล็อกที่อ่านได้จริงตอนน้ำสูง 1 ซม.

// คำนวณค่าเกณฑ์อนาล็อกจากระดับน้ำที่ตั้งไว้ (เซ็ตที่ 1.0 ซม.)
const int WATER_THRESHOLD = DRY_ANALOG_VALUE +
  (int)((CAL_1CM_ANALOG_VALUE - DRY_ANALOG_VALUE) * (WATER_LEVEL_SET_CM / CALIBRATED_CM));

// ความถี่เสียงเตือนของบัซเซอร์ (Hz)
const int ALARM_FREQ = 2000;

void setup() {
  Serial.begin(115200);

  pinMode(WATER_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  // เริ่มต้นปิดรีเลย์ (Active LOW -> HIGH คือปิด) และปิดเสียงบัซเซอร์
  digitalWrite(RELAY_PIN, HIGH);
  noTone(BUZZER_PIN);

  Serial.print("Target Water Level (cm): ");
  Serial.println(WATER_LEVEL_SET_CM);
  Serial.print("Calculated Threshold: ");
  Serial.println(WATER_THRESHOLD);
}

void loop() {
  int waterValue = analogRead(WATER_SENSOR_PIN);

  Serial.print("Water Sensor Value: ");
  Serial.println(waterValue);

  if (waterValue >= WATER_THRESHOLD) {
    // ระดับน้ำถึงเกณฑ์ (1 ซม.) -> เปิดรีเลย์ (LOW) และส่งเสียงเตือนที่ขา 21
    digitalWrite(RELAY_PIN, LOW);
    tone(BUZZER_PIN, ALARM_FREQ);
  } else {
    // ระดับน้ำต่ำกว่าเกณฑ์ -> ปิดรีเลย์ (HIGH) และหยุดเสียงบัซเซอร์
    digitalWrite(RELAY_PIN, HIGH);
    noTone(BUZZER_PIN);
  }

  delay(200);
}
