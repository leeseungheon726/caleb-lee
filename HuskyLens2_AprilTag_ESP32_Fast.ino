/***********************************************************************
 *  HuskyLens 2 - AprilTag 마커 인식 (빠른 응답 버전)
 * 
 *  통신: I2C  |  보드: ESP32 DevKit C V4
 * 
 *  ◆ 배선 ◆
 *   HuskyLens T(SDA) → GPIO 21
 *   HuskyLens R(SCL) → GPIO 22
 *   HuskyLens -(GND) → GND
 *   HuskyLens +(VCC) → 5V (VIN)
 * 
 *  ◆ 필요 라이브러리 ◆
 *   https://github.com/DFRobot/DFRobot_HuskylensV2
 ***********************************************************************/

#include "DFRobot_HuskylensV2.h"
#include <Wire.h>

#define TASK     ALGORITHM_TAG_RECOGNITION
#define I2C_SDA  21
#define I2C_SCL  22

HuskylensV2 huskylens;

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }

  Serial.println("\n== HuskyLens 2 AprilTag (Fast) ==");

  // I2C 속도를 400kHz로 올림 (기본 100kHz → 4배 빠름)
  Wire.begin(I2C_SDA, I2C_SCL);
  Wire.setClock(400000);

  Serial.println("[INFO] HuskyLens 2 연결 중...");
  while (!huskylens.begin(Wire)) {
    Serial.println("[ERROR] 연결 실패 - 배선/프로토콜 확인");
    delay(1000);
  }
  Serial.println("[OK] 연결 성공!");

  huskylens.switchAlgorithm(TASK);
  Serial.println("[OK] Tag Recognition 모드");
  Serial.println("AprilTag를 보여주세요...\n");
}

void loop() {
  // getResult가 실패하면 바로 다음 루프 (delay 없음)
  if (!huskylens.getResult(TASK)) {
    delay(10);  // CPU 과부하 방지용 최소 대기
    return;
  }

  while (huskylens.available(TASK)) {
    Result *r = huskylens.popCachedResult(TASK);
    if (r == NULL) continue;

    // 한 줄로 간결하게 출력 (시리얼 전송 시간 최소화)
    Serial.print("[TAG] Name=");
    Serial.print(r->name);
    Serial.print(" | ID=");
    Serial.print(r->ID);
    Serial.print(" | X=");
    Serial.print(r->xCenter);
    Serial.print(" | Y=");
    Serial.print(r->yCenter);
    Serial.print(" | W=");
    Serial.print(r->width);
    Serial.print(" | H=");
    Serial.println(r->height);
  }

  delay(30);  // ~30fps 수준 (필요시 더 줄여도 됨)
}
