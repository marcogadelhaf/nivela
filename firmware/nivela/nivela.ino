#include <Wire.h>
#include <MPU6050.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ESP32Servo.h>
#include "controle.h"

MPU6050 mpu;
WebServer server(80);
Servo servo;

const char* ssid = "Projetor";
const char* password = "12345678";

int servoPin = 13;
float angulo = 90;

float tolerancia = 0.5;
int passo = 5;
unsigned long tempoUltimoMov = 0;
unsigned long delayMov = 500;

float pitch = 0;
float pitchInicial = 0;
float pitchAlto = 91;
float gx;
float dt = 0.05;
float alpha = 0.98;
float gyro_offset = 0;

bool modoManual = true;
bool modoAutoAlto = false;
bool modoAutoMedio = false;

void handleUp() {
  if (modoManual) {
    angulo -= passo;
    if (angulo < 0) angulo = 0;
    servo.write(angulo);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleDown() {
  if (modoManual) {
    angulo += passo;
    if (angulo > 180) angulo = 180;
    servo.write(angulo);
  }
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleAutoAlto() {
  modoManual = false;
  modoAutoAlto = true;
  modoAutoMedio = false;
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleAutoMedio() {
  modoManual = false;
  modoAutoAlto = false;
  modoAutoMedio = true;
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleManual() {
  modoManual = true;
  modoAutoAlto = false;
  modoAutoMedio = false;
  server.sendHeader("Location", "/");
  server.send(303);
}

void handleRoot() {
  String nomeModo = "MANUAL";
  if (modoAutoAlto) nomeModo = "AUTOMÁTICO ALTO";
  else if (modoAutoMedio) nomeModo = "AUTOMÁTICO MÉDIO";

  String html = FPSTR(PAGINA_HTML);
  html.replace("{{NOME_MODO}}", nomeModo);
  html.replace("{{CLASSE_MANUAL}}", modoManual ? " on" : "");
  html.replace("{{CLASSE_ALTO}}", modoAutoAlto ? " on" : "");
  html.replace("{{CLASSE_MEDIO}}", modoAutoMedio ? " on" : "");
  html.replace("{{CLASSE_SERVO}}", modoManual ? "" : " off");

  server.send(200, "text/html", html);
}

void handlePitch() {
  server.send(200, "text/plain", String(pitch, 2));
}

void setup() {
  Serial.begin(115200);
  Wire.begin();
  mpu.initialize();

  servo.attach(servoPin);
  servo.write(angulo);

  WiFi.softAP(ssid, password);
  Serial.println("WiFi criado!");
  Serial.println(WiFi.softAPIP());

  int16_t ax, ay, az, gx_raw, gy, gz;
  float sum = 0;
  for (int i = 0; i < 200; i++) {
    mpu.getMotion6(&ax, &ay, &az, &gx_raw, &gy, &gz);
    sum += gx_raw / 131.0;
    delay(5);
  }
  gyro_offset = sum / 200;

  float somaPitch = 0;
  for (int i = 0; i < 200; i++) {
    mpu.getMotion6(&ax, &ay, &az, &gx_raw, &gy, &gz);
    float pitch_temp = atan2(ax / 16384.0, sqrt(sq(ay / 16384.0) + sq(az / 16384.0))) * 180 / PI;
    somaPitch += pitch_temp;
    delay(5);
  }
  pitchInicial = somaPitch / 200.0;
  pitch = pitchInicial;

  server.on("/", handleRoot);
  server.on("/up", handleUp);
  server.on("/down", handleDown);
  server.on("/manual", handleManual);
  server.on("/autoAlto", handleAutoAlto);
  server.on("/autoMedio", handleAutoMedio);
  server.on("/pitch", handlePitch);

  server.begin();
  Serial.println("Servidor HTTP iniciado!");
}

void loop() {
  server.handleClient();

  int16_t ax, ay, az, gx_raw, gy, gz;
  mpu.getMotion6(&ax, &ay, &az, &gx_raw, &gy, &gz);

  float pitch_acc = atan2(ax / 16384.0, sqrt(sq(ay / 16384.0) + sq(az / 16384.0))) * 180 / PI;
  gx = (gx_raw / 131.0) - gyro_offset;
  float pitch_gyro = pitch + gx * dt;

  pitch = alpha * pitch_gyro + (1 - alpha) * pitch_acc;

  if (modoAutoAlto && (millis() - tempoUltimoMov > delayMov)) {
    if (pitch < pitchAlto - tolerancia) {
      angulo -= passo;
      servo.write(angulo);
      tempoUltimoMov = millis();
    }
  }

  if (modoAutoMedio && (millis() - tempoUltimoMov > delayMov)) {
    if (pitch > pitchInicial + tolerancia) {
      angulo += passo;
      servo.write(angulo);
      tempoUltimoMov = millis();
    }
  }

  delay(50);
}
