#include "GUI.h"
#include "Game.h"
#include "Graphics/GLWrappers.h"
#include "Utility.h"
#include <SFML/GpuPreference.hpp>

int main()
{
    bool isMouseActive = true;

    sf::Window window;
    if (!initWindow(&window)) {
        return 1;
    }
    window.setFramerateLimit(60);
    // guiInit(window);

    Game game{window};

    Keyboard keyboard;
    while (window.isOpen()) {
        // guiBeginFrame();

        while (auto event = window.pollEvent()) {
            // ImGui::SFML::ProcessEvent(window, *event);
            keyboard.update(*event);
            if (event->is<sf::Event::Closed>()) {
                window.close();
            }
            else if (auto* key = event->getIf<sf::Event::KeyPressed>()) {
                switch (key->code) {
                    case sf::Keyboard::Key::Escape:
                        window.close();
                        break;
                    case sf::Keyboard::Key::L:
                        isMouseActive = !isMouseActive;
                        window.setMouseCursorVisible(!isMouseActive);
                        break;

                    default:
                        break;
                }
            }
        }

        game.onInput(keyboard, window, isMouseActive);
        game.onUpdate();

        glEnable(GL_DEPTH_TEST);
        game.onRender(window);
        game.onGUI();
        // guiEndFrame();

        window.display();
    }
    // guiShutdown();
}