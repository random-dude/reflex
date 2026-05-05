#ifndef BUTTONS_H
#define BUTTONS_H

struct ButtonsStatus {
  bool isPlusButtonPressed;
  bool isMinusButtonPressed;
  bool isActionButtonPressed;
};

void setupButtons();
ButtonsStatus readAllButtons();
#endif