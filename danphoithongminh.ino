#include <Servo.h>

const int PIN_SERVO = 9;   // D9 → SIG servo
const int PIN_MUA   = 2;   // D2 → DO cảm biến mưa

const int GOC_MO    = 0;   // Servo MỞ → dàn ra ngoài
const int GOC_DONG  = 90;  // Servo ĐÓNG → kéo vào trong

Servo myServo;
bool dangDong = false;

// Đọc 5 lần lấy đa số → chống nhiễu
bool coMua() {
  int demMua = 0;
  for (int i = 0; i < 5; i++) {
    if (digitalRead(PIN_MUA) == LOW) demMua++;
    delay(50);
  }
  return demMua >= 3;
}

void setup() {
  myServo.attach(PIN_SERVO);
  pinMode(PIN_MUA, INPUT);
  Serial.begin(9600);

  myServo.write(GOC_MO);
  dangDong = false;
  Serial.println("Khoi dong: Dan phoi MO ra ngoai");
  delay(1000);
}

void loop() {
  bool mua = coMua();

  if (mua && !dangDong) {
    myServo.write(GOC_DONG);
    dangDong = true;
    Serial.println("CO MUA → DONG lai!");
    delay(2000);
  }
  else if (!mua && dangDong) {
    myServo.write(GOC_MO);
    dangDong = false;
    Serial.println("Kho → MO ra!");
    delay(2000);
  }

  delay(500);
}