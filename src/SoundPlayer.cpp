// src/SoundPlayer.cpp
#include "SoundPlayer.h"
#include <Arduino.h>


#ifndef BUZZER_PIN
  #define BUZZER_PIN 25
#endif
#define BUZZ_CH 0

void playToneBlocking(int freq, int ms) {
  if (freq <= 0) { 
    ledcWriteTone(BUZZ_CH, 0);
    vTaskDelay(ms / portTICK_PERIOD_MS);
    return;
  }
  ledcWriteTone(BUZZ_CH, freq);
  vTaskDelay(ms / portTICK_PERIOD_MS);
  ledcWriteTone(BUZZ_CH, 0);
  vTaskDelay(25 / portTICK_PERIOD_MS);
}

extern QueueHandle_t qSound;

void taskSound(void *pv) {
  (void) pv;
  int cmd;
  for (;;) {
    if (xQueueReceive(qSound, &cmd, portMAX_DELAY) == pdTRUE) {
      if (cmd == 1) {
        playToneBlocking(1000, 60);
        playToneBlocking(1500, 50);
      } else if (cmd == 2) {
        playToneBlocking(300, 120);
        playToneBlocking(200, 120);
      } else if (cmd == 3) {
        playToneBlocking(880, 120);
        playToneBlocking(988, 120);
        playToneBlocking(1320, 200);
      } else if (cmd == 4) {
        playToneBlocking(659, 300);  
        playToneBlocking(622, 250);   
        playToneBlocking(587, 250);   
        playToneBlocking(523, 350);
      }
    }
  }
}
