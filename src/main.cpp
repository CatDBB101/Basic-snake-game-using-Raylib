#include <raylib.h>

#include <iostream>

#include "src/game.hpp"

int main() {
  const Color darkGreen = {0, 0, 0, 255};

  constexpr int screenWidth = 600;
  constexpr int screenHeight = 800;

  InitWindow(screenWidth, screenHeight, "Snake Game");
  SetTargetFPS(60);

  Game World = Game();

  World.GenerateApple();

  while (!WindowShouldClose()) {
    // Handle Input
    World.HandleInput();

    // Update
    World.Update();

    // Draw
    BeginDrawing();
    ClearBackground(darkGreen);

    World.Draw();

    EndDrawing();

    World.CheckSnakeCollsion();

    // std::cout << "Score : " << World.score << std::endl;
  }

  CloseWindow();
}