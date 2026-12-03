// กำหนดขาเชื่อมต่อ (สำหรับ ESP32)
const int WATER_SENSOR_PIN = 4;   // ขา D4 (GPIO 4) รับสัญญาณอนาล็อกเซนเซอร์วัดน้ำ
const int BUZZER_PIN       = 21;  // ขา 21 ต่อ Passive Buzzer
const int RELAY_PIN        = 22;  // ขา 22 ต่อรีเลย์ (Active LOW: LOW = เปิด, HIGH = ปิด)

// การตั้งค่าระดับน้ำ (เซ็ตระดับน้ำเป็น 1 ซม.)
const float WATER_LEVEL_SET_CM = 1.0;
const float CALIBRATED_CM      = 1.0;

// ปรับค่าอนาล็อกตามที่อ่านได้จริงจาก Serial Monitor
const int DRY_ANALOG_VALUE     = 0;
const int CAL_1CM_ANALOG_VALUE = 1500;

const int WATER_THRESHOLD = DRY_ANALOG_VALUE +
  (int)((CAL_1CM_ANALOG_VALUE - DRY_ANALOG_VALUE) * (WATER_LEVEL_SET_CM / CALIBRATED_CM));

// ความถี่เสียงของ Passive Buzzer (ปรับได้ตามต้องการ เช่น 1000 - 4000 Hz)
const int ALARM_FREQ = 2500;

bool isAlarmOn = false; // ตัวแปรจำสถานะเพื่อไม่ให้เรียก tone() ซ้ำ

void setup() {
  Serial.begin(115200);

  pinMode(WATER_SENSOR_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(RELAY_PIN, OUTPUT);

  digitalWrite(RELAY_PIN, HIGH); // ปิดรีเลย์เริ่มต้น
  noTone(BUZZER_PIN);            // ปิดเสียงเริ่มต้น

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
    if (!isAlarmOn) {
      digitalWrite(RELAY_PIN, LOW);  // เปิดรีเลย์
      tone(BUZZER_PIN, ALARM_FREQ);  // ส่งความถี่ขับเสียง Passive Buzzer
      isAlarmOn = true;
    }
  } else {
    if (isAlarmOn) {
      digitalWrite(RELAY_PIN, HIGH); // ปิดรีเลย์
      noTone(BUZZER_PIN);            // หยุดส่งความถี่
      isAlarmOn = false;
    }
  }

  delay(200);
}