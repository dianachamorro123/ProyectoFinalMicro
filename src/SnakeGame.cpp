// src/SnakeGame.cpp
#include "SnakeGame.h"
#include <Arduino.h>
#include <vector>


extern QueueHandle_t qSound;
extern bool inMenu;

SnakeGame::SnakeGame() { reset(); }

void SnakeGame::reset() {
  snake.clear();
  Point mid = { (int16_t)(GRID_COLS/2), (int16_t)(GRID_ROWS/2) };
  snake.push_back(mid);
  snake.push_back({(int16_t)(mid.x-1), mid.y});
  snake.push_back({(int16_t)(mid.x-2), mid.y});
  dir = RIGHT; score = 0; running = false; gameOver = false;
  spawnFood();
}

void SnakeGame::start() { reset(); running = true; }

void SnakeGame::toggleRunning() {
  if (inMenu) { start(); inMenu = false; 
    int cmd = 3; xQueueSend(qSound, &cmd, 0);
    return; 
  }
  if (gameOver) { reset(); running = true; 
    int cmd = 3; xQueueSend(qSound, &cmd, 0);
    return; 
  }
  running = !running;
}

void SnakeGame::changeDirection(Dir d) {
  if (d==NONE) return;
  if ((dir==UP && d==DOWN) || (dir==DOWN && d==UP) ||
      (dir==LEFT && d==RIGHT) || (dir==RIGHT && d==LEFT)) return;
  dir = d;
}

void SnakeGame::update() {
  if (!running || gameOver) return;
  Point head = snake[0], nh = head;
  if (dir == UP) nh.y--;
  else if (dir == DOWN) nh.y++;
  else if (dir == LEFT) nh.x--;
  else if (dir == RIGHT) nh.x++;

  if (nh.x <= 0 || nh.x >= GRID_COLS-1 || nh.y <= 0 || nh.y >= GRID_ROWS-1) {
    gameOver = true; running = false;
    int cmd = 2; xQueueSend(qSound, &cmd, 0);
    int cmd2 = 4; xQueueSend(qSound, &cmd2, 0);
    return;
  }

  for (auto &s : snake) if (s == nh) {
    gameOver = true; running = false;
    int cmd = 2; xQueueSend(qSound, &cmd, 0);
    int cmd2 = 4; xQueueSend(qSound, &cmd2, 0);
    return;
  }

  snake.insert(snake.begin(), nh);

  if (nh == food) {
    score += 10; spawnFood();
    int cmd = 1; xQueueSend(qSound, &cmd, 0);
  } else snake.pop_back();
}

const std::vector<Point>& SnakeGame::getSnake() const { return snake; }
Point SnakeGame::getFood() const { return food; }
int SnakeGame::getScore() const { return score; }
bool SnakeGame::isRunning() const { return running; }
bool SnakeGame::isGameOver() const { return gameOver; }

void SnakeGame::spawnFood() {
  Point p; bool ok=false;
  int attempts = 0;
  while (!ok && attempts < 1000) {
    p.x = random(1, GRID_COLS-1);
    p.y = random(1, GRID_ROWS-1);
    ok = true;
    for (auto &s : snake) if (s == p) { ok = false; break; }
    attempts++;
  }
  if (!ok) p = {(int16_t)((snake[0].x+3)%(GRID_COLS-2)+1), snake[0].y};
  food = p;
}

bool SnakeGame::occupied(int x, int y) {
  for (auto &s : snake) if (s.x==x && s.y==y) return true;
  return false;
}
