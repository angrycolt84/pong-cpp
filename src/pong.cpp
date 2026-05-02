#include "Bat.h"
#include <SFML/Graphics.hpp>
#include <cstdlib>
#include <sstream>

int main() {
  // may need to adjust for Mac Window
  VideoMode vm({1520, 832});
  // create and render game window
  RenderWindow window(vm, "Pong", State::Fullscreen);
  int score{0};
  int lives{3};

  // Create a bat at the bottom of the screen
  Bat bat(1520 / 2, 832 - 20);
  // TODO: ADD A BALL
  // a cool retro style font
  Font font;
  font.openFromFile("DS-DIGIT.ttf");
  // create a text object called HUD
  Text hud(font);
  hud.setCharacterSize(75);
  // choose color
  hud.setFillColor(Color::White);
  hud.setPosition({100, 100});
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
    // update the HUD time
    std::stringstream ss;
    ss << "Score: " << score << " Lives: " << lives;
    hud.setString(ss.str());
    // TODO: DRAW THE BAT, BALL & HUD
    window.clear();
    window.draw(hud);
    window.draw(bat.getShape());
    window.display();
  }
  return 0;
}
