// src/DisplayManager.cpp
#include "DisplayManager.h"

DisplayManager::DisplayManager(TFT_eSPI &t, SemaphoreHandle_t m)
  : tft(t), mutex(m), spriteHead(&tft), spriteBody(&tft), spriteApple(&tft)
{}

void DisplayManager::init() {
  tft.init();
  // Gira la pantalla
  tft.setRotation(3);
  tft.fillScreen(TFT_BLACK);

  
  createSpritesIfNeeded();
}

void DisplayManager::createSpritesIfNeeded() {
  if (spritesCreated) return;

  // Determine cell pixel size 
  const int w = CELL_W;
  const int h = CELL_H;
  const int pad = max(1, min(w,h) / 8);
  const int cornerRadius = max(2, min(w,h) / 6);

  // --- cabeza sprite ---
  spriteHead.createSprite(w, h);
  spriteHead.fillSprite(TFT_BLACK); 
  
  spriteHead.fillRoundRect(pad, pad, w - 2*pad, h - 2*pad, cornerRadius, TFT_GREEN);
  
  spriteHead.fillCircle(w*3/4, h/3, max(1, min(w,h)/10), TFT_WHITE);
  spriteHead.fillCircle(w*3/4, h/3, max(1, min(w,h)/20), TFT_BLACK);
  
  spriteHead.fillCircle(w/3, h/3, max(1, min(w,h)/12), TFT_GREENYELLOW);

  // --- cuerpo sprite ---
  spriteBody.createSprite(w, h);
  spriteBody.fillSprite(TFT_BLACK);
  spriteBody.fillRoundRect(pad, pad, w - 2*pad, h - 2*pad, cornerRadius, TFT_DARKGREEN);
  spriteBody.fillCircle(w/3, h/3, max(1, min(w,h)/10), TFT_GREENYELLOW);

  // --- manzana sprite ---
  spriteApple.createSprite(w, h);
  spriteApple.fillSprite(TFT_BLACK);
  int cx = w/2, cy = h/2;
  int r = max(2, min(w,h) * 3 / 8);
  
  spriteApple.fillCircle(cx - r/3, cy, r, TFT_RED);
  spriteApple.fillCircle(cx + r/3, cy, r, TFT_RED);
  
  spriteApple.fillCircle(cx - r/5, cy - r/4, max(1, r/4), TFT_ORANGE);
  
  spriteApple.fillRect(cx - 1, cy - r - 6, 3, 8, TFT_BROWN);
  
  spriteApple.fillTriangle(cx + r/2, cy - r/3, cx + r/6, cy - r/2, cx + r/3, cy - r/6, TFT_GREEN);

  spritesCreated = true;
}

void DisplayManager::drawMenu() {
  if (xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextDatum(MC_DATUM);
    tft.setTextColor(TFT_GREEN);
    tft.setTextSize(3);
    tft.drawString("SNAKE", SCREEN_W/2, SCREEN_H/2 - 40);
    tft.setTextColor(TFT_WHITE);
    tft.setTextSize(2);
    tft.drawString("Press START", SCREEN_W/2, SCREEN_H/2 + 10);
    tft.setTextDatum(TL_DATUM);
    xSemaphoreGive(mutex);
  }
}

void DisplayManager::drawGame(const std::vector<Point> &snake, const Point &food, int score, bool running, bool gameOver) {
  if (xSemaphoreTake(mutex, portMAX_DELAY) == pdTRUE) {
    // clear screen
    tft.fillScreen(TFT_BLACK);
    // draw walls
    drawWalls();

    
    createSpritesIfNeeded();

    // dibujo de manzana
    spriteApple.pushSprite(food.x * CELL_W, food.y * CELL_H);

    // dibujo de serpiente cabeza y cuerpo
    for (size_t i = 0; i < snake.size(); ++i) {
      int px = snake[i].x * CELL_W;
      int py = snake[i].y * CELL_H;
      if (i == 0) {
        spriteHead.pushSprite(px, py);
      } else {
        spriteBody.pushSprite(px, py);
      }
    }

    // puntuacion y mensajes
    tft.setTextColor(TFT_WHITE, TFT_BLACK);
    tft.setTextSize(1);
    tft.drawString("Score: " + String(score), 5, 5);

    if (gameOver) {
      tft.setTextDatum(MC_DATUM); tft.setTextSize(2);
      tft.drawString("GAME OVER", SCREEN_W/2, SCREEN_H/2 - 10);
      tft.drawString("Press START", SCREEN_W/2, SCREEN_H/2 + 20);
      tft.setTextDatum(TL_DATUM);
    } else if (!running) {
      tft.setTextDatum(MC_DATUM); tft.setTextSize(2);
      tft.drawString("PAUSED", SCREEN_W/2, SCREEN_H/2);
      tft.setTextDatum(TL_DATUM);
    }

    xSemaphoreGive(mutex);
  }
}

void DisplayManager::drawDebug(const String &s) {
  if (xSemaphoreTake(mutex, 20 / portTICK_PERIOD_MS) == pdTRUE) {
    tft.setTextDatum(TL_DATUM);
    tft.setTextSize(1);
    tft.setTextColor(TFT_YELLOW, TFT_BLACK);
    tft.drawString(s, 6, SCREEN_H - 14);
    xSemaphoreGive(mutex);
  }
}

void DisplayManager::drawCell(const Point &p, uint16_t color) {
  // fallback: single-color square (not used by new sprites)
  tft.fillRect(p.x*CELL_W, p.y*CELL_H, CELL_W, CELL_H, color);
}

void DisplayManager::drawWalls() {
  uint16_t wallColor = TFT_ORANGE;
  for (int x = 0; x < GRID_COLS; x++) {
    tft.fillRect(x*CELL_W, 0, CELL_W, CELL_H, wallColor);
    tft.fillRect(x*CELL_W, (GRID_ROWS-1)*CELL_H, CELL_W, CELL_H, wallColor);
  }
  for (int y = 0; y < GRID_ROWS; y++) {
    tft.fillRect(0, y*CELL_H, CELL_W, CELL_H, wallColor);
    tft.fillRect((GRID_COLS-1)*CELL_W, y*CELL_H, CELL_W, CELL_H, wallColor);
  }
}

