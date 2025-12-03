// src/main.cpp
#include <Arduino.h>
#include <TFT_eSPI.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

#include "Types.h"
#include "InputManager.h"
#include "DisplayManager.h"
#include "SnakeGame.h"
#include "SoundPlayer.h"

// configuracion
#ifndef ADC_PIN
  #define ADC_PIN 34
#endif

#ifndef BUZZER_PIN
  #define BUZZER_PIN 25
#endif
#define BUZZ_CH 0


TFT_eSPI tft = TFT_eSPI();
SemaphoreHandle_t tftMutex;
DisplayManager *display = nullptr;

InputManager inputMgr(ADC_PIN);
SnakeGame game;

QueueHandle_t qDir;
QueueHandle_t qStart;
QueueHandle_t qSound;

volatile bool inMenu = true;


void taskInput(void *pv);
void taskGame(void *pv);
void taskDisplay(void *pv);

void setup() {
  Serial.begin(115200);
  delay(200);

  tft.init();
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);

  tftMutex = xSemaphoreCreateMutex();
  display = new DisplayManager(tft, tftMutex);
  display->init();

  ledcSetup(BUZZ_CH, 2000, 8);
  ledcAttachPin(BUZZER_PIN, BUZZ_CH);
  ledcWriteTone(BUZZ_CH, 0);

  randomSeed(analogRead(ADC_PIN));

  qDir = xQueueCreate(1, sizeof(Dir));
  qStart = xQueueCreate(4, sizeof(bool));
  qSound = xQueueCreate(8, sizeof(int));

  
  if (xSemaphoreTake(tftMutex, 100 / portTICK_PERIOD_MS) == pdTRUE) {
    tft.fillScreen(TFT_RED); delay(200);
    tft.fillScreen(TFT_GREEN); delay(200);
    tft.fillScreen(TFT_BLUE); delay(200);
    tft.fillScreen(TFT_BLACK);
    xSemaphoreGive(tftMutex);
  }

  xTaskCreatePinnedToCore(taskInput,  "InputTask",   3072, NULL, 2, NULL, 1);
  xTaskCreatePinnedToCore(taskGame,   "GameTask",    4096, NULL, 3, NULL, 1);
  xTaskCreatePinnedToCore(taskDisplay,"DisplayTask", 4096, NULL, 1, NULL, 1);
  xTaskCreatePinnedToCore(taskSound,  "SoundTask",   2048, NULL, 4, NULL, 1);

  inMenu = true;
  display->drawMenu();
}

void loop() { vTaskDelay(1000 / portTICK_PERIOD_MS); }

// TAREAS
void taskInput(void *pv) {
  inputMgr.begin();
  Dir lastDir = NONE;
  bool lastStart = false;

  for (;;) {
    Dir d = inputMgr.readDirection();
    bool s = inputMgr.readStart();

    if (d != NONE && d != lastDir) {
      xQueueOverwrite(qDir, &d);
      lastDir = d;
    } else if (d == NONE) {
      lastDir = NONE;
    }

    if (s && !lastStart) {
      bool one = true;
      xQueueSend(qStart, &one, 0);
    }
    lastStart = s;

    vTaskDelay(40 / portTICK_PERIOD_MS);
  }
}

void taskGame(void *pv) {
  (void) pv;
  Dir inDir;
  bool inStart;
  TickType_t lastWake = xTaskGetTickCount();

  for (;;) {
    while (xQueueReceive(qDir, &inDir, 0) == pdTRUE) game.changeDirection(inDir);
    while (xQueueReceive(qStart, &inStart, 0) == pdTRUE) game.toggleRunning();
    game.update();
    vTaskDelayUntil(&lastWake, 160 / portTICK_PERIOD_MS);
  }
}

void taskDisplay(void *pv) {
  (void) pv;
  for (;;) {
    if (inMenu) display->drawMenu();
    else display->drawGame(game.getSnake(), game.getFood(), game.getScore(), game.isRunning(), game.isGameOver());
    vTaskDelay(90 / portTICK_PERIOD_MS);
  }
}

