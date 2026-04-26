#pragma once

#include <raylib.h>

class Snake {
 public:
  Vector2 position;
  Vector2 oldPosition;
  Vector2 size = {30, 30};
  Color color = {255, 255, 255, 255};
  enum DIRECTION { LEFT, RIGHT, UP, DOWN };
  enum DIRECTION direction = RIGHT;
  enum DIRECTION prevDirection = RIGHT;

  Snake(Vector2 position);
  Snake(Vector2 position, Color color);
  void Draw();
  void Update();
};