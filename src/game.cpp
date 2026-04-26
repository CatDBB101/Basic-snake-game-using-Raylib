#include "game.hpp"

#include <iostream>

void Game::Draw() {
  for (auto& s : snake) {
    s.Draw();
  }
  apple.Draw();

  DrawLine(0, 30 * 21, 30 * 20, 30 * 21, WHITE);

  int textWidth = MeasureText(TextFormat("SCORE : %d", score), 50);
  DrawText(TextFormat("SCORE : %d", score), (600 / 2) - textWidth / 2,
           30 * 22 + 30, 50, WHITE);
}

void Game::Update() {
  double time = GetTime();

  if (time - lastSnakeMove > snakeMoveInterval) {
    int i = 0;
    Vector2 prevPosition;
    for (auto& s : snake) {
      if (i == 0) {
        s.Update();
        prevPosition = s.oldPosition;

      } else {
        Vector2 currentPosition = s.position;
        s.position = prevPosition;
        prevPosition = currentPosition;
      }

      i++;
    }

    lastSnakeMove = GetTime();
    lastInput = -1;
  }
}

void Game::CheckSnakeCollsion() {
  Snake& s = snake[0];

  if (s.position.x < 0 || s.position.x > 600 - s.size.x || s.position.y < 0 ||
      s.position.y > 600) {
    // std::cout << "GAME OVER" << std::endl;
    Reset();
  }

  if (s.position.x == apple.position.x && s.position.y == apple.position.y) {
    score++;
    GenerateApple();
    snake.push_back(Snake(s.oldPosition, GRAY));
  }

  int i = 0;
  for (auto& b : snake) {
    if (i != 0) {
      if (s.position.x == b.position.x && s.position.y == b.position.y) {
        // std::cout << "GAME OVER" << std::endl;
        Reset();
        break;
      }
    }

    i++;
  }
}

void Game::HandleInput() {
  Snake& s = snake[0];

  if (IsKeyPressed(KEY_R)) {
    Reset();
    return;
  }

  if (lastInput != -1) {
    return;
  }

  if (IsKeyPressed(KEY_A) && s.direction != Snake::RIGHT) {
    // std::cout << "LEFT" << std::endl;
    s.prevDirection = s.direction;
    s.direction = s.LEFT;
    lastInput = s.LEFT;
  } else if (IsKeyPressed(KEY_D) && s.direction != Snake::LEFT) {
    // std::cout << "RIGHT" << std::endl;
    s.prevDirection = s.direction;
    s.direction = s.RIGHT;
    lastInput = s.RIGHT;
  } else if (IsKeyPressed(KEY_W) && s.direction != Snake::DOWN) {
    // std::cout << "UP" << std::endl;
    s.prevDirection = s.direction;
    s.direction = s.UP;
    lastInput = s.UP;
  } else if (IsKeyPressed(KEY_S) && s.direction != Snake::UP) {
    // std::cout << "DOWN" << std::endl;
    s.prevDirection = s.direction;
    s.direction = s.DOWN;
    lastInput = s.DOWN;
  }
}

void Game::Reset() {
  score = 0;
  snake[0].position.x = 60;
  snake[0].position.y = 60;
  snake[0].direction = Snake::RIGHT;
  snake.erase(snake.begin() + 1, snake.end());
  GenerateApple();
}

void Game::GenerateApple() {
  int xPos, yPos;
  while (true) {
    xPos = std::rand() % 20;
    yPos = std::rand() % 20;

    bool isInvalid = false;
    for (auto& s : snake) {
      if (s.position.x == xPos && s.position.y == yPos) {
        isInvalid = true;
        break;
      }
    }

    if (!isInvalid) {
      break;
    }
  }

  apple.position.x = xPos * apple.size.x;
  apple.position.y = yPos * apple.size.y;
}