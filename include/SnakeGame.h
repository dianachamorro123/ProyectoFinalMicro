// include/SnakeGame.h
#ifndef SNAKE_GAME_H
#define SNAKE_GAME_H

#include <vector>
#include "Types.h"

class SnakeGame {
public:
  SnakeGame();
  void reset();
  void start();
  void toggleRunning();
  void changeDirection(Dir d);
  void update();

  const std::vector<Point>& getSnake() const;
  Point getFood() const;
  int getScore() const;
  bool isRunning() const;
  bool isGameOver() const;

private:
  std::vector<Point> snake;
  Point food;
  Dir dir;
  int score;
  bool running;
  bool gameOver;

  void spawnFood();
  bool occupied(int x, int y);
};

#endif // SNAKE_GAME_H
