#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <array>
#include <optional>
#include <algorithm>
#include <sstream>

// Этап 1: базовая гостиная без улик.
int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800u, 600u }),
        "The Mystery of the Last Letter - Living Room"
    );
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cout << "Cannot load font!\n";
        return 1;
    }

    sf::Texture livingRoomTexture;

    if (!livingRoomTexture.loadFromFile("assets/living_room.png"))
    {
        std::cout << "Cannot load assets/living_room.png\n";
        return 1;
    }





    const sf::Color goldColor(190, 145, 85);
    const sf::Color textColor(235, 220, 190);
    const sf::Color backgroundColor(24, 19, 20);

    auto drawText = [&](const std::wstring& value, unsigned int size,
        float x, float y, float maxWidth = 680.f)
        {
            std::wstringstream words(value);
            std::wstring word, line;
            float lineY = y;

            while (words >> word)
            {
                std::wstring candidate = line.empty() ? word : line + L" " + word;
                sf::Text measure(font, candidate, size);
                if (!line.empty() && measure.getLocalBounds().size.x > maxWidth)
                {
                    sf::Text text(font, line, size);
                    text.setFillColor(textColor);
                    text.setPosition({ x, lineY });
                    window.draw(text);
                    line = word;
                    lineY += font.getLineSpacing(size) * 1.18f;
                }
                else
                {
                    line = candidate;
                }
            }

            if (!line.empty())
            {
                sf::Text text(font, line, size);
                text.setFillColor(textColor);
                text.setPosition({ x, lineY });
                window.draw(text);
            }
        };

    auto drawCenteredText = [&](const std::wstring& value, unsigned int size,
        float centerX, float centerY)
        {
            sf::Text text(font, value, size);
            text.setFillColor(textColor);
            const auto bounds = text.getLocalBounds();
            text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                             bounds.position.y + bounds.size.y / 2.f });
            text.setPosition({ centerX, centerY });
            window.draw(text);
        };

    auto drawPanel = [&](float x, float y, float width, float height)
        {
            sf::RectangleShape panel({ width, height });
            panel.setPosition({ x, y });
            panel.setFillColor(sf::Color(30, 23, 21, 245));
            panel.setOutlineColor(goldColor);
            panel.setOutlineThickness(2.f);
            window.draw(panel);
        };


    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::Escape)
                    window.close();
            }
        }

        window.clear(backgroundColor);

        {
            sf::Sprite background(livingRoomTexture);
            const sf::Vector2u size = livingRoomTexture.getSize();
            background.setScale({ 800.f / static_cast<float>(size.x),
                                  600.f / static_cast<float>(size.y) });
            window.draw(background);

            drawPanel(210.f, 10.f, 380.f, 55.f);
            drawText(L"Гостиная", 20, 225.f, 24.f);
        }

        window.display();
    }

    return 0;
}
