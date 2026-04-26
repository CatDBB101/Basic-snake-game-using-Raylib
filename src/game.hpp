#pragma once

#include <raylib.h>
#include <string.h>

#include <random>
#include <vector>

#include "src/apple.hpp"
#include "src/snake.hpp"

class Game {
 private:
  double snakeMoveInterval = 0.15;
  double lastSnakeMove = 0;
  int lastInput = -1;

  void Reset();

 public:
  int score = 0;

  std::vector<Snake> snake = {Snake({60, 60})};
  Apple apple = Apple({0, 0});

  void Draw();
  void Update();
  void CheckSnakeCollsion();
  void GenerateApple();
  void HandleInput();
};