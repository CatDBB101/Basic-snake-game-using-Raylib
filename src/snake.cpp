#include "snake.hpp"

#include <iostream>

Snake::Snake(Vector2 position) {
  this->position = position;
  this->oldPosition = position;
}

Snake::Snake(Vector2 position, Color color) {
  this->position = position;
  this->oldPosition = position;
  this->color = color;
}

void Snake::Draw() { DrawRectangleV(position, size, color); }

void Snake::Update() {
  oldPosition = position;

  switch (this->direction) {
    case this->LEFT:
      position.x -= size.x;
      break;
    case this->RIGHT:
      position.x += size.x;
      break;
    case this->UP:
      position.y -= size.y;
      break;
    case this->DOWN:
      position.y += size.y;
      break;
  }
}
