// include/DisplayManager.h
#ifndef DISPLAY_MANAGER_H
#define DISPLAY_MANAGER_H

#include <TFT_eSPI.h>
#include <vector>
#include "Types.h"
#include "Arduino.h"

class DisplayManager {
public:
  DisplayManager(TFT_eSPI &t, SemaphoreHandle_t m);
  void init(); // inicializa TFT y sprites
  void drawMenu();
  void drawGame(const std::vector<Point> &snake, const Point &food, int score, bool running, bool gameOver);
  void drawDebug(const String &s);

private:
  TFT_eSPI &tft;
  SemaphoreHandle_t mutex;

  // sprites
  TFT_eSprite spriteHead;
  TFT_eSprite spriteBody;
  TFT_eSprite spriteApple;
  bool spritesCreated = false;

  // helpers
  void createSpritesIfNeeded();
  void drawCell(const Point &p, uint16_t color); // fallback (no usado)
  void drawWalls();
};

#endif // DISPLAY_MANAGER_H

