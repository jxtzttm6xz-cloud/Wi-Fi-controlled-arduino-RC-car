#include <WiFi.h>
#include <WebServer.h>

WebServer server(80);
const int motorPins[] = {32, 33, 25, 26, 27, 14};

void setup() {
  for (int pin : motorPins) {
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);
  }
  Serial.begin(115200);

  WiFi.mode(WIFI_AP);
  if (!WiFi.softAP("RC-Car-Test", "RCtest2026")) {
    Serial.println("Wi-Fi failed");
    return;
  }

  server.on("/", HTTP_GET, []() {
    server.send(200, "text/html; charset=utf-8",
      "<meta name='viewport' content='width=device-width, initial-scale=1'>"
      "<h1>小车测试</h1><form method='post' action='/forward'>"
      "<button type='submit'>前进 0.3 秒</button> "
      "<button type='submit' formaction='/backward'>后退 0.3 秒</button> "
      "<button type='submit' formaction='/left'>左转 0.3 秒</button> "
      "<button type='submit' formaction='/right'>右转 0.3 秒</button></form>");


  });

  server.on("/forward", HTTP_POST, []() {
    digitalWrite(25, HIGH);
    digitalWrite(27, HIGH);
    digitalWrite(32, HIGH);
    digitalWrite(33, HIGH);
    delay(300);
    digitalWrite(32, LOW);
    digitalWrite(33, LOW);
    digitalWrite(25, LOW);
    digitalWrite(27, LOW);

    Serial.println("Front finished");
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "");
  });
  server.on("/backward", HTTP_POST, []() {
    digitalWrite(25, LOW);
    digitalWrite(27, LOW);
    digitalWrite(26, HIGH);
    digitalWrite(14, HIGH);
    digitalWrite(32, HIGH);
    digitalWrite(33, HIGH);
    delay(300);
    digitalWrite(32, LOW);
    digitalWrite(33, LOW);
    digitalWrite(26, LOW);
    digitalWrite(14, LOW);

    Serial.println("Back finished");
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "");
  });
  server.on("/left", HTTP_POST, []() {
    digitalWrite(25, LOW);
    digitalWrite(26, HIGH);  // 左轮后退
    digitalWrite(27, HIGH);  // 右轮前进
    digitalWrite(14, LOW);

    digitalWrite(32, HIGH);
    digitalWrite(33, HIGH);
    delay(300);
    digitalWrite(32, LOW);
    digitalWrite(33, LOW);
    digitalWrite(26, LOW);
    digitalWrite(27, LOW);

    Serial.println("Left finished");
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "");
  });
  server.on("/right", HTTP_POST, []() {
    digitalWrite(25, HIGH);  // 左轮向前
    digitalWrite(26, LOW);
    digitalWrite(27, LOW);
    digitalWrite(14, HIGH);  // 右轮向后

    digitalWrite(32, HIGH);
    digitalWrite(33, HIGH);
    delay(300);
    digitalWrite(32, LOW);
    digitalWrite(33, LOW);
    digitalWrite(25, LOW);
    digitalWrite(14, LOW);

    Serial.println("Right finished");
    server.sendHeader("Location", "/");
    server.send(303, "text/plain", "");
  });

  server.begin();
}

void loop() {
  server.handleClient();
}
