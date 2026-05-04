#include "Ball.h"
#include "Bat.h"
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <mach-o/dyld.h>
#include <sstream>

int main() {

  char path[1024];
  uint32_t size = sizeof(path);
  _NSGetExecutablePath(path, &size);
  std::filesystem::path exePath(path);
  std::filesystem::path fontPath = exePath.parent_path() / "fonts/DS-DIGIT.ttf";
  // may need to adjust for Mac Window
  VideoMode vm({1520, 832});
  // create and render game window
  RenderWindow window(vm, "Pong", State::Fullscreen);
  int score{0};
  int lives{3};

  // Create a bat at the bottom of the screen
  Bat bat(1520 / 2, 832 - 20);
  // ADD A BALL
  Ball ball(1520 / 2, 0);
  // a cool retro style font
  Font font;
  font.openFromFile(fontPath.string());
  // create a text object called HUD
  Text hud(font);
  hud.setCharacterSize(75);
  // choose color
  hud.setFillColor(Color::White);
  hud.setPosition({20, 20});
  // clock for timing everything
  Clock clock;
  while (window.isOpen()) {
    // TODO: HANDLE PLAYER INPUT
    while (const std::optional event = window.pollEvent()) {
      if (event->is<Event::Closed>()) {
        // quit the game when the window is closed
        window.close();
      } else if (const auto *keyPressed = event->getIf<Event::KeyPressed>()) {
        if (keyPressed->scancode == Keyboard::Scancode::Escape) {
          window.close();
        }
        if (keyPressed->scancode == Keyboard::Scancode::Left) {
          bat.moveLeft();
        } else {
          bat.stopLeft();
        }
        if (keyPressed->scancode == Keyboard::Scancode::Right) {
          bat.moveRight();
        } else {
          bat.stopRight();
        }
      }
    }
    // handle the player quitting
    // TODO: UPDATE THE BAT, BALL & HUD
    // Update the delta time
    Time dt = clock.restart();
    bat.updateTime(dt);
    ball.update(dt);
    // update the HUD time
    std::stringstream ss;
    ss << "Score: " << score << " Lives: " << lives;
    hud.setString(ss.str());
    // AABB collision detection (Axis Aligning Bounding Box)
    if (ball.getPosition().position.y > window.getSize().y) {
      // reverse the ball direction
      ball.reboundBottom();
      // remove a life
      lives--;
      // check for zero lives
      if (lives < 1) {
        // reset the score
        score = 0;
        // reset lives
        lives = 3;
      }
    }
    // handle ball hitting the top
    if (ball.getPosition().position.y < 0) {
      ball.reboundBatOrTop();
      // add a point to player score
      score++;
    }
    // handle ball hitting the sides
    if (ball.getPosition().position.x < 0 ||
        ball.getPosition().position.x + ball.getPosition().size.x >
            window.getSize().x) {
      ball.reboundSides();
    }
    // handle ball hitting the bat
    if (ball.getPosition().findIntersection(bat.getPosition())) {
      // hit detected so reverse direction
      ball.reboundBatOrTop();
    }
    // TODO: DRAW THE BAT, BALL & HUD
    window.clear();
    window.draw(hud);
    window.draw(bat.getShape());
    window.draw(ball.getShape());
    window.display();
  }
  return 0;
}
