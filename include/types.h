// include/Types.h
#ifndef TYPES_H
#define TYPES_H

#include <stdint.h>

// pantalla / grid (ajusta si cambias)
constexpr uint16_t SCREEN_W = 480;
constexpr uint16_t SCREEN_H = 320;
constexpr uint8_t GRID_COLS = 24;
constexpr uint8_t GRID_ROWS = 16;
constexpr uint8_t CELL_W = SCREEN_W / GRID_COLS;
constexpr uint8_t CELL_H = SCREEN_H / GRID_ROWS;

enum Dir { UP=0, RIGHT=1, DOWN=2, LEFT=3, NONE=4 };

struct Point {
  int16_t x;
  int16_t y;
  bool operator==(const Point &o) const { return x==o.x && y==o.y; }
};

struct ADCThresholds {
  int t_right = 300;
  int t_up    = 800;
  int t_down  = 1600;
  int t_left  = 2400;
  int t_start = 3500;
};

#endif // TYPES_H