// include/InputManager.h
#ifndef INPUT_MANAGER_H
#define INPUT_MANAGER_H

#include "Types.h"

class InputManager {
public:
  InputManager(int adcPin);
  void begin();
  int readRaw();
  Dir readDirection();
  bool readStart();
  void calibrateInteractive();

private:
  int readPulse(int ms);
  const int pin;
  ADCThresholds adcTh;
};

#endif // INPUT_MANAGER_H
