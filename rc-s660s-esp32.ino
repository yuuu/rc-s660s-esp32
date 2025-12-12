#include <Arduino.h>
#include "RCS660S_ESP32.h"
#include <M5StampC3LED.h>

// UARTピン定義（例：M5 Core2 PORT-A）
#define UART_RX 18
#define UART_TX 19

#define BUZZ_PIN 4

// RCS660Sインスタンスの作成
RCS660S nfc;
M5StampC3LED led = M5StampC3LED();

void setup() {
  // デバッグ用シリアル初期化
  Serial.begin(115200);
  led.show(255, 0, 0);

  // RCS660S通信用シリアル初期化
  Serial1.begin(115200, SERIAL_8N1, UART_RX, UART_TX);

  // RCS660Sの初期化
  nfc.initDevice();
  pinMode(BUZZ_PIN, OUTPUT);
  led.show(0, 0, 0);
  Serial.println("NFCリーダー初期化完了");
}

void loop() {
  // FeliCaカードのポーリング
  if (nfc.polling() == 1) {
    tone(BUZZ_PIN, 587);
    led.show(0, 255, 0);
    // カード検出時の処理
    Serial.print("カード検出: IDm = ");

    // IDmの表示
    // for (int i = 0; i < 8; i++) {
    //   if (nfc.idm[i] < 0x10) Serial.print('0');
    //   Serial.print(nfc.idm[i], HEX);
    // }
    for (int i = 0; i < 8; i++) {
      if (i < 4) {
        if (nfc.idm[i] < 0x10) Serial.print('0');
        Serial.print(nfc.idm[i], HEX);
      } else {
        Serial.print("**");
      }
    }
    Serial.println();

    delay(300);
    tone(BUZZ_PIN, 0);
    led.show(0, 0, 0);
  }

  delay(100);
}