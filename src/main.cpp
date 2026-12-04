#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <array>
#include <optional>
#include <algorithm>
#include <sstream>

// Этап 3: гостиная и 3 активные улики; осмотр и журнал.
int main()
{
    constexpr int ACTIVE_CLUES = 3;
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
    std::array<sf::Texture, 3> clueTextures;

    if (!livingRoomTexture.loadFromFile("assets/living_room.png"))
    {
        std::cout << "Cannot load assets/living_room.png\n";
        return 1;
    }

    const std::array<std::string, 3> clueFiles = {
        "assets/broken_cup.png",
        "assets/old_photo.png",
        "assets/hidden_letter.png"
    };

    for (int i = 0; i < ACTIVE_CLUES; ++i)
    {
        if (!clueTextures[i].loadFromFile(clueFiles[i]))
        {
            std::cout << "Cannot load: " << clueFiles[i] << "\n";
            return 1;
        }
    }

    const std::array<std::wstring, 3> clueNames = {
        L"Разбитая чашка",
        L"Старая фотография",
        L"Спрятанное письмо"
    };

    const std::array<std::wstring, 3> clueDescriptions = {
        L"На осколках чашки заметны следы тёмно-зелёного вещества. Возможно, в чашку что-то подмешали.",
        L"На фотографии видна семья Блэквудов. Но в глубине снимка есть незнакомый человек.",
        L"Под диваном найдено письмо. В нём написано: «Если со мной что-нибудь случится, ищите правду в тайнике»."
    };

    enum class Screen { LivingRoom, Inspect, Journal };
    Screen screen = Screen::LivingRoom;

    std::array<bool, 3> foundClues = {};
    int selectedClue = 0;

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

    auto drawButton = [&](float x, float y, float width, float height,
        const std::wstring& label)
        {
            sf::RectangleShape button({ width, height });
            button.setPosition({ x, y });
            button.setFillColor(sf::Color(65, 38, 35));
            button.setOutlineColor(goldColor);
            button.setOutlineThickness(2.f);
            window.draw(button);

            unsigned int fontSize = 18;
            sf::Text text(font, label, fontSize);
            while (text.getLocalBounds().size.x > width - 18.f && fontSize > 11)
            {
                --fontSize;
                text.setCharacterSize(fontSize);
            }
            text.setFillColor(textColor);
            const auto bounds = text.getLocalBounds();
            text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                             bounds.position.y + bounds.size.y / 2.f });
            text.setPosition({ x + width / 2.f, y + height / 2.f });
            window.draw(text);
        };

    auto isInside = [](sf::Vector2f mouse, float x, float y,
        float width, float height)
        {
            return mouse.x >= x && mouse.x <= x + width &&
                mouse.y >= y && mouse.y <= y + height;
        };

    auto countClues = [&]()
        {
            int count = 0;
            for (bool found : foundClues)
                if (found) ++count;
            return count;
        };

    auto drawClueImage = [&](int index)
        {
            sf::Sprite sprite(clueTextures[index]);
            const sf::Vector2u size = clueTextures[index].getSize();
            const float scale = std::min(440.f / static_cast<float>(size.x),
                285.f / static_cast<float>(size.y));
            sprite.setScale({ scale, scale });
            const float width = static_cast<float>(size.x) * scale;
            const float height = static_cast<float>(size.y) * scale;
            sprite.setPosition({ 400.f - width / 2.f,
                                 130.f + (285.f - height) / 2.f });
            window.draw(sprite);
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
                {
                    if (screen == Screen::Inspect || screen == Screen::Journal)
                        screen = Screen::LivingRoom;
                    else
                        window.close();
                }
            }

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button != sf::Mouse::Button::Left)
                    continue;

                const sf::Vector2f position = window.mapPixelToCoords(mouse->position);

                if (screen == Screen::LivingRoom)
                {
                    if (isInside(position, 650.f, 15.f, 140.f, 48.f))
                    {
                        screen = Screen::Journal;
                    }
                    else if (isInside(position, 65.f, 385.f, 165.f, 155.f))
                    {
                        selectedClue = 0;
                        screen = Screen::Inspect;
                    }
                    else if (isInside(position, 575.f, 55.f, 155.f, 190.f))
                    {
                        selectedClue = 1;
                        screen = Screen::Inspect;
                    }
                    else if (isInside(position, 300.f, 490.f, 280.f, 50.f))
                    {
                        selectedClue = 2;
                        screen = Screen::Inspect;
                    }
                }
                else if (screen == Screen::Inspect)
                {
                    if (isInside(position, 270.f, 500.f, 260.f, 48.f))
                    {
                        foundClues[selectedClue] = true;
                    }
                    else if (isInside(position, 35.f, 520.f, 180.f, 48.f))
                    {
                        screen = Screen::LivingRoom;
                    }
                    else if (isInside(position, 585.f, 520.f, 180.f, 48.f))
                    {
                        screen = Screen::Journal;
                    }
                }
                else if (screen == Screen::Journal)
                {
                    if (isInside(position, 35.f, 520.f, 180.f, 48.f))
                        screen = Screen::LivingRoom;
                }
            }
        }

        window.clear(backgroundColor);

        if (screen == Screen::LivingRoom)
        {
            sf::Sprite background(livingRoomTexture);
            const sf::Vector2u size = livingRoomTexture.getSize();
            background.setScale({ 800.f / static_cast<float>(size.x),
                                  600.f / static_cast<float>(size.y) });
            window.draw(background);

            drawPanel(210.f, 10.f, 380.f, 55.f);
            drawText(L"Гостиная: ищите улики", 17, 225.f, 24.f);
            drawButton(650.f, 15.f, 140.f, 48.f, L"Журнал");

            const int found = countClues();
            drawText(L"Улики в гостиной: " + std::to_wstring(found) + L"/" + std::to_wstring(ACTIVE_CLUES),
                17, 20.f, 555.f);

            // Невидимые области взаимодействия расположены поверх предметов на фоне.
            // Нажмите на место предмета, соответствующее его области.
        }
        else if (screen == Screen::Inspect)
        {
            drawPanel(25.f, 15.f, 750.f, 570.f);
            drawCenteredText(clueNames[selectedClue], 24, 400.f, 65.f);
            drawClueImage(selectedClue);
            drawText(clueDescriptions[selectedClue], 15, 65.f, 430.f, 670.f);
            drawButton(35.f, 520.f, 180.f, 48.f, L"Назад");
            drawButton(270.f, 500.f, 260.f, 48.f,
                foundClues[selectedClue] ? L"Уже в журнале" : L"Добавить в журнал");
            drawButton(585.f, 520.f, 180.f, 48.f, L"Журнал");
        }
        else if (screen == Screen::Journal)
        {
            drawPanel(55.f, 35.f, 690.f, 530.f);
            drawCenteredText(L"Журнал расследования", 26, 400.f, 75.f);
            float y = 135.f;
            for (int i = 0; i < ACTIVE_CLUES; ++i)
            {
                if (foundClues[i])
                {
                    drawText(L"• " + clueNames[i], 17, 100.f, y, 580.f);
                    y += 35.f;
                }
            }
            if (countClues() == 0)
                drawText(L"Пока нет найденных улик.", 19, 110.f, 150.f);
            drawText(L"Найдено: " + std::to_wstring(countClues()) + L"/" + std::to_wstring(ACTIVE_CLUES),
                19, 100.f, 475.f);
            drawButton(35.f, 520.f, 180.f, 48.f, L"Назад");
        }

        window.display();
    }

    return 0;
}
