// src/InputManager.cpp
#include "InputManager.h"
#include <Arduino.h>

InputManager::InputManager(int adcPin) : pin(adcPin) {}

void InputManager::begin() {
  #ifdef ARDUINO_ARCH_ESP32
    analogSetPinAttenuation(pin, ADC_11db);
  #endif
}

int InputManager::readRaw() {
  const int S = 5;
  int sarr[S];
  for (int i=0;i<S;i++){
    sarr[i] = analogRead(pin);
    delay(4);
  }
  // median
  for (int i=1;i<S;i++){
    int key = sarr[i]; int j = i-1;
    while (j>=0 && sarr[j] > key) { sarr[j+1] = sarr[j]; j--; }
    sarr[j+1] = key;
  }
  return sarr[S/2];
}

Dir InputManager::readDirection() {
  int v = readRaw();
  Dir phys = NONE;
  if (v <= adcTh.t_right) phys = RIGHT;
  else if (v <= adcTh.t_up) phys = UP;
  else if (v <= adcTh.t_down) phys = DOWN;
  else if (v <= adcTh.t_left) phys = LEFT;
  else phys = NONE;

  // invertir la pantalla
  if (phys == LEFT)  return RIGHT;
  if (phys == RIGHT) return LEFT;
  return phys;
}

bool InputManager::readStart() {
  int v = readRaw();
  if (v <= adcTh.t_start && v > adcTh.t_left) return true;
  return false;
}

int InputManager::readPulse(int ms) {
  unsigned long t0 = millis();
  long sum = 0; int count = 0;
  while (millis() - t0 < (unsigned long)ms) {
    sum += analogRead(pin);
    count++;
    delay(10);
  }
  if (count==0) return 0;
  return (int)(sum / count);
}

// calibracion
void InputManager::calibrateInteractive() {
  Serial.println("=== MODO DE CALIBRACIÓN ADC ===");
  delay(300);

  Serial.println("No presiones nada...");
  delay(700);
  int idle = readRaw();
  Serial.printf("Reposo=%d\n", idle);
  delay(400);

  Serial.println("Presiona DERECHA repetidamente por 2s...");
  int r = readPulse(1200); Serial.printf("Derecha prom=%d\n", r);
  Serial.println("Presiona ARRIBA repetidamente por 2s...");
  int u = readPulse(1200); Serial.printf("Arriba prom=%d\n", u);
  Serial.println("Presiona ABAJO repetidamente por 2s...");
  int d = readPulse(1200); Serial.printf("Abajo prom=%d\n", d);
  Serial.println("Presiona IZQUIERDA repetidamente por 2s...");
  int l = readPulse(1200); Serial.printf("Izquierda prom=%d\n", l);
  Serial.println("Presiona START repetidamente por 2s...");
  int s = readPulse(1200); Serial.printf("Start prom=%d\n", s);

  adcTh.t_right = (idle + r) / 2;
  adcTh.t_up    = (r + u) / 2;
  adcTh.t_down  = (u + d) / 2;
  adcTh.t_left  = (d + l) / 2;
  adcTh.t_start = (l + s) / 2;

  Serial.println("Calibration done. Thresholds:");
  Serial.printf("RIGHT <= %d\nUP <= %d\nDOWN <= %d\nLEFT <= %d\nSTART <= %d\n",
                adcTh.t_right, adcTh.t_up, adcTh.t_down, adcTh.t_left, adcTh.t_start);
  delay(500);
}
