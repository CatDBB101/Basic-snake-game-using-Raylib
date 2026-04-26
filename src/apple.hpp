#pragma once

#include <raylib.h>

class Apple {
 public:
  Vector2 position;
  Vector2 size = {30, 30};
  void Draw();
};