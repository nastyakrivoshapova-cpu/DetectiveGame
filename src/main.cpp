#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <array>
#include <optional>

enum class GameState
{
    Menu,
    Intro,
    Letter,
    LivingRoom,
    Inspect,
    Journal
};

enum class Clue
{
    Cup,
    Photo,
    HiddenLetter
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800u, 600u }),
        "The Blackwood Mystery"
    );

    window.setFramerateLimit(60);

    // Шрифт
    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cout << "Cannot load font!\n";
        return 1;
    }

    // Текстуры
    sf::Texture menuTexture;
    sf::Texture roomTexture;
    sf::Texture cupTexture;
    sf::Texture photoTexture;
    sf::Texture letterTexture;

    if (!menuTexture.loadFromFile("assets/menu.png"))
        std::cout << "Warning: menu.png not found\n";

    if (!roomTexture.loadFromFile("assets/living_room.png"))
    {
        std::cout << "Cannot load living_room.png\n";
        return 1;
    }

    if (!cupTexture.loadFromFile("assets/broken_cup.png"))
    {
        std::cout << "Cannot load broken_cup.png\n";
        return 1;
    }

    if (!photoTexture.loadFromFile("assets/old_photo.png"))
    {
        std::cout << "Cannot load old_photo.png\n";
        return 1;
    }

    if (!letterTexture.loadFromFile("assets/hidden_letter.png"))
    {
        std::cout << "Cannot load hidden_letter.png\n";
        return 1;
    }

    // Спрайты
    sf::Sprite roomSprite(roomTexture);
    sf::Sprite cupSprite(cupTexture);
    sf::Sprite photoSprite(photoTexture);
    sf::Sprite letterSprite(letterTexture);

    std::optional<sf::Sprite> menuSprite;

    if (menuTexture.getSize().x > 0)
        menuSprite.emplace(menuTexture);

    // Масштабирование изображений
    auto scaleSprite = [](sf::Sprite& sprite,
        float x, float y, float width, float height)
        {
            sf::Vector2u size = sprite.getTexture().getSize();

            sprite.setPosition({ x, y });

            sprite.setScale({
                width / static_cast<float>(size.x),
                height / static_cast<float>(size.y)
                });
        };

    scaleSprite(roomSprite, 0.f, 0.f, 800.f, 600.f);
    scaleSprite(cupSprite, 175.f, 125.f, 450.f, 300.f);
    scaleSprite(photoSprite, 175.f, 125.f, 450.f, 300.f);
    scaleSprite(letterSprite, 175.f, 125.f, 450.f, 300.f);

    if (menuSprite)
        scaleSprite(*menuSprite, 0.f, 0.f, 800.f, 600.f);

    // Состояние игры
    GameState state = GameState::Menu;
    Clue selectedClue = Clue::Cup;

    bool fullscreen = false;

    bool foundCup = false;
    bool foundPhoto = false;
    bool foundLetter = false;

    sf::Color backgroundColor(35, 25, 22);
    sf::Color goldColor(190, 145, 85);
    sf::Color textColor(235, 220, 190);

    // Названия улик
    std::array<std::wstring, 3> clueNames =
    {
        L"\u0420\u0430\u0437\u0431\u0438\u0442\u0430\u044f \u0447\u0430\u0448\u043a\u0430",
        L"\u0421\u0442\u0430\u0440\u0430\u044f \u0444\u043e\u0442\u043e\u0433\u0440\u0430\u0444\u0438\u044f",
        L"\u0421\u043f\u0440\u044f\u0442\u0430\u043d\u043d\u043e\u0435 \u043f\u0438\u0441\u044c\u043c\u043e"
    };

    // Описания улик
    std::array<std::wstring, 3> clueDescriptions =
    {
        L"\u041d\u0430 \u043e\u0441\u043a\u043e\u043b\u043a\u0430\u0445 \u0447\u0430\u0448\u043a\u0438 \u0437\u0430\u043c\u0435\u0442\u043d\u044b \u0441\u043b\u0435\u0434\u044b \u0442\u0451\u043c\u043d\u043e-\u0437\u0435\u043b\u0451\u043d\u043e\u0433\u043e \u0432\u0435\u0449\u0435\u0441\u0442\u0432\u0430. \u0412\u043e\u0437\u043c\u043e\u0436\u043d\u043e, \u0432 \u0447\u0430\u0448\u043a\u0443 \u0447\u0442\u043e-\u0442\u043e \u043f\u043e\u0434\u043c\u0435\u0448\u0430\u043b\u0438.",

        L"\u041d\u0430 \u0441\u0442\u0430\u0440\u043e\u0439 \u0444\u043e\u0442\u043e\u0433\u0440\u0430\u0444\u0438\u0438 \u0432\u0438\u0434\u043d\u0430 \u0441\u0435\u043c\u044c\u044f \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u043e\u0432. \u041d\u043e \u0432 \u0433\u043b\u0443\u0431\u0438\u043d\u0435 \u0441\u043d\u0438\u043c\u043a\u0430 \u0435\u0441\u0442\u044c \u043b\u0438\u0448\u043d\u0438\u0439 \u0447\u0435\u043b\u043e\u0432\u0435\u043a. \u041a\u0442\u043e \u043e\u043d?",

        L"\u041f\u043e\u0434 \u0434\u0438\u0432\u0430\u043d\u043e\u043c \u043d\u0430\u0439\u0434\u0435\u043d\u043e \u043f\u0438\u0441\u044c\u043c\u043e \u0441 \u043f\u0435\u0447\u0430\u0442\u044c\u044e \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u043e\u0432. \u0412\u043d\u0443\u0442\u0440\u0438 \u043d\u0430\u043f\u0438\u0441\u0430\u043d\u043e: \u00ab\u041d\u0435 \u0432\u0435\u0440\u044c\u0442\u0435 \u0442\u043e\u043c\u0443, \u043a\u0442\u043e \u0436\u0438\u0432\u0451\u0442 \u0432 \u044d\u0442\u043e\u043c \u0434\u043e\u043c\u0435\u00bb."
    };

    // Рисование текста
    auto drawText = [&](const std::wstring& string,
        unsigned int size, float x, float y)
        {
            sf::Text text(font, string, size);
            text.setFillColor(textColor);
            text.setPosition({ x, y });
            window.draw(text);
        };

    // Текст по центру
    auto drawCenteredText = [&](const std::wstring& string,
        unsigned int size, float x, float y)
        {
            sf::Text text(font, string, size);
            text.setFillColor(textColor);

            sf::FloatRect bounds = text.getLocalBounds();

            text.setOrigin({
                bounds.position.x + bounds.size.x / 2.f,
                bounds.position.y + bounds.size.y / 2.f
                });

            text.setPosition({ x, y });
            window.draw(text);
        };

    // Панель
    auto drawPanel = [&](float x, float y,
        float width, float height)
        {
            sf::RectangleShape panel({ width, height });

            panel.setPosition({ x, y });
            panel.setFillColor(sf::Color(30, 23, 21, 240));
            panel.setOutlineColor(goldColor);
            panel.setOutlineThickness(2.f);

            window.draw(panel);
        };

    // Кнопка
    auto drawButton = [&](float x, float y,
        float width, float height,
        const std::wstring& label)
        {
            sf::RectangleShape button({ width, height });

            button.setPosition({ x, y });
            button.setFillColor(sf::Color(75, 43, 34));
            button.setOutlineColor(goldColor);
            button.setOutlineThickness(2.f);

            window.draw(button);

            sf::Text text(font, label, 19);
            text.setFillColor(textColor);

            sf::FloatRect bounds = text.getLocalBounds();

            text.setOrigin({
                bounds.position.x + bounds.size.x / 2.f,
                bounds.position.y + bounds.size.y / 2.f
                });

            text.setPosition({
                x + width / 2.f,
                y + height / 2.f
                });

            window.draw(text);
        };

    // Проверка нажатия
    auto isInside = [](sf::Vector2f mouse,
        float x, float y, float width, float height)
        {
            return mouse.x >= x &&
                mouse.x <= x + width &&
                mouse.y >= y &&
                mouse.y <= y + height;
        };

    // Количество найденных улик
    auto countClues = [&]()
        {
            int count = 0;

            if (foundCup) count++;
            if (foundPhoto) count++;
            if (foundLetter) count++;

            return count;
        };

    // Игровой цикл
    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // Клавиатура
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                // Полноэкранный режим F11
                if (key->code == sf::Keyboard::Key::F11)
                {
                    fullscreen = !fullscreen;

                    if (fullscreen)
                    {
                        window.create(
                            sf::VideoMode({ 800u, 600u }),
                            "The Blackwood Mystery",
                            sf::State::Fullscreen
                        );
                    }
                    else
                    {
                        window.create(
                            sf::VideoMode({ 800u, 600u }),
                            "The Blackwood Mystery",
                            sf::State::Windowed
                        );
                    }

                    window.setFramerateLimit(60);
                }

                // Escape
                if (key->code == sf::Keyboard::Key::Escape)
                {
                    if (state == GameState::Inspect ||
                        state == GameState::Journal)
                    {
                        state = GameState::LivingRoom;
                    }
                    else if (state == GameState::LivingRoom)
                    {
                        state = GameState::Letter;
                    }
                    else if (state == GameState::Letter)
                    {
                        state = GameState::Intro;
                    }
                    else if (state == GameState::Intro)
                    {
                        state = GameState::Menu;
                    }
                    else
                    {
                        window.close();
                    }
                }
            }

            // Мышь
            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button != sf::Mouse::Button::Left)
                    continue;

                sf::Vector2f position =
                    window.mapPixelToCoords(mouse->position);

                // Главное меню
                if (state == GameState::Menu)
                {
                    if (isInside(position, 285.f, 365.f, 230.f, 55.f))
                        state = GameState::Intro;

                    else if (isInside(position, 285.f, 435.f, 230.f, 55.f))
                        window.close();
                }

                // Вступление
                else if (state == GameState::Intro)
                {
                    if (isInside(position, 285.f, 490.f, 230.f, 55.f))
                        state = GameState::Letter;
                }

                // Письмо Генри
                else if (state == GameState::Letter)
                {
                    if (isInside(position, 285.f, 490.f, 230.f, 55.f))
                        state = GameState::LivingRoom;
                }

                // Гостиная
                else if (state == GameState::LivingRoom)
                {
                    if (isInside(position, 650.f, 18.f, 135.f, 42.f))
                    {
                        state = GameState::Journal;
                    }
                    else if (isInside(position, 65.f, 385.f, 165.f, 155.f))
                    {
                        selectedClue = Clue::Cup;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 575.f, 55.f, 155.f, 190.f))
                    {
                        selectedClue = Clue::Photo;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 300.f, 525.f, 280.f, 70.f))
                    {
                        selectedClue = Clue::HiddenLetter;
                        state = GameState::Inspect;
                    }
                }

                // Осмотр улики
                else if (state == GameState::Inspect)
                {
                    if (isInside(position, 270.f, 505.f, 260.f, 55.f))
                    {
                        if (selectedClue == Clue::Cup)
                            foundCup = true;

                        if (selectedClue == Clue::Photo)
                            foundPhoto = true;

                        if (selectedClue == Clue::HiddenLetter)
                            foundLetter = true;
                    }
                    else if (isInside(position, 35.f, 520.f, 180.f, 50.f))
                    {
                        state = GameState::LivingRoom;
                    }
                    else if (isInside(position, 585.f, 520.f, 180.f, 50.f))
                    {
                        state = GameState::Journal;
                    }
                }

                // Журнал
                else if (state == GameState::Journal)
                {
                    if (isInside(position, 35.f, 520.f, 180.f, 50.f))
                        state = GameState::LivingRoom;
                }
            }
        }

        window.clear(backgroundColor);

        // ГЛАВНОЕ МЕНЮ
        if (state == GameState::Menu)
        {
            if (menuSprite)
                window.draw(*menuSprite);

            drawPanel(210.f, 280.f, 380.f, 235.f);

            drawCenteredText(
                L"\u0422\u0430\u0439\u043d\u0430 \u0434\u043e\u043c\u0430 \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u043e\u0432",
                27, 400.f, 320.f
            );

            drawButton(285.f, 365.f, 230.f, 55.f,
                L"\u041d\u0430\u0447\u0430\u0442\u044c \u0438\u0433\u0440\u0443");

            drawButton(285.f, 435.f, 230.f, 55.f,
                L"\u0412\u044b\u0445\u043e\u0434");
        }

        // ВСТУПЛЕНИЕ
        else if (state == GameState::Intro)
        {
            drawPanel(85.f, 95.f, 630.f, 410.f);

            drawCenteredText(
                L"\u041e\u0441\u043e\u0431\u043d\u044f\u043a \u0411\u043b\u044d\u043a\u0432\u0443\u0434",
                30, 400.f, 145.f
            );

            drawText(
                L"\u041e\u043a\u0442\u044f\u0431\u0440\u044c 1897 \u0433\u043e\u0434\u0430.",
                23, 130.f, 205.f
            );

            drawText(
                L"\u0412\u044b \u043f\u043e\u043b\u0443\u0447\u0438\u043b\u0438 \u043f\u0440\u0438\u0433\u043b\u0430\u0448\u0435\u043d\u0438\u0435 \u0432 \u0441\u0442\u0430\u0440\u044b\u0439",
                18, 130.f, 260.f
            );

            drawText(
                L"\u043e\u0441\u043e\u0431\u043d\u044f\u043a \u0441\u0435\u043c\u044c\u0438 \u0411\u043b\u044d\u043a\u0432\u0443\u0434.",
                18, 130.f, 295.f
            );

            drawText(
                L"\u0425\u043e\u0437\u044f\u0438\u043d \u0434\u043e\u043c\u0430 \u0438\u0441\u0447\u0435\u0437 \u043f\u0440\u0438",
                18, 130.f, 330.f
            );

            drawText(
                L"\u0442\u0430\u0438\u043d\u0441\u0442\u0432\u0435\u043d\u043d\u044b\u0445 \u043e\u0431\u0441\u0442\u043e\u044f\u0442\u0435\u043b\u044c\u0441\u0442\u0432\u0430\u0445.",
                18, 130.f, 365.f
            );

            drawText(
                L"\u0412\u0430\u043c \u043f\u0440\u0435\u0434\u0441\u0442\u043e\u0438\u0442 \u0432\u044b\u044f\u0441\u043d\u0438\u0442\u044c, \u0447\u0442\u043e \u043f\u0440\u043e\u0438\u0437\u043e\u0448\u043b\u043e.",
                18, 130.f, 400.f
            );

            drawButton(285.f, 490.f, 230.f, 55.f,
                L"\u0414\u0430\u043b\u0435\u0435");
        }

        // ПИСЬМО
        else if (state == GameState::Letter)
        {
            drawPanel(70.f, 55.f, 660.f, 490.f);

            drawCenteredText(
                L"\u041f\u0438\u0441\u044c\u043c\u043e \u0413\u0435\u043d\u0440\u0438 \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u0430",
                27, 400.f, 100.f
            );

            drawText(
                L"\u041e\u0441\u043e\u0431\u043d\u044f\u043a \u0411\u043b\u044d\u043a\u0432\u0443\u0434. 14 \u043e\u043a\u0442\u044f\u0431\u0440\u044f 1897 \u0433\u043e\u0434\u0430.",
                17, 110.f, 160.f
            );

            drawText(
                L"\u0423\u0432\u0430\u0436\u0430\u0435\u043c\u044b\u0439 \u0434\u0440\u0443\u0433,",
                19, 110.f, 220.f
            );

            drawText(
                L"\u0415\u0441\u043b\u0438 \u044d\u0442\u043e \u043f\u0438\u0441\u044c\u043c\u043e \u0434\u043e\u0448\u043b\u043e \u0434\u043e \u0432\u0430\u0441,",
                18, 110.f, 265.f
            );

            drawText(
                L"\u0437\u043d\u0430\u0447\u0438\u0442, \u043c\u043e\u0438 \u043e\u043f\u0430\u0441\u0435\u043d\u0438\u044f \u043e\u043f\u0440\u0430\u0432\u0434\u0430\u043b\u0438\u0441\u044c.",
                18, 110.f, 300.f
            );

            drawText(
                L"\u0412 \u044d\u0442\u043e\u043c \u0434\u043e\u043c\u0435 \u043a\u0442\u043e-\u0442\u043e \u0441\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u043f\u0440\u0430\u0432\u0434\u0443.",
                18, 110.f, 335.f
            );

            drawText(
                L"\u041d\u0435 \u0434\u043e\u0432\u0435\u0440\u044f\u0439\u0442\u0435 \u043d\u0438\u043a\u043e\u043c\u0443.",
                18, 110.f, 370.f
            );

            drawText(
                L"\u0413\u0435\u043d\u0440\u0438 \u0411\u043b\u044d\u043a\u0432\u0443\u0434",
                19, 110.f, 420.f
            );

            drawButton(285.f, 490.f, 230.f, 55.f,
                L"\u041d\u0430\u0447\u0430\u0442\u044c \u043e\u0441\u043c\u043e\u0442\u0440");
        }

        // ГОСТИНАЯ
        else if (state == GameState::LivingRoom)
        {
            window.draw(roomSprite);

            drawPanel(10.f, 10.f, 360.f, 55.f);

            drawText(
                L"\u0413\u043e\u0441\u0442\u0438\u043d\u0430\u044f: \u0438\u0449\u0438\u0442\u0435 \u0443\u043b\u0438\u043a\u0438",
                18, 22.f, 24.f
            );

            drawButton(650.f, 18.f, 135.f, 42.f,
                L"\u0416\u0443\u0440\u043d\u0430\u043b");

            drawText(
                L"\u041d\u0430\u0439\u0434\u0435\u043d\u043e: " +
                std::to_wstring(countClues()) + L"/3",
                18, 20.f, 565.f
            );
        }

        // ОСМОТР УЛИКИ
        else if (state == GameState::Inspect)
        {
            drawPanel(35.f, 25.f, 730.f, 550.f);

            int index = static_cast<int>(selectedClue);

            drawCenteredText(
                clueNames[index],
                25, 400.f, 65.f
            );

            if (selectedClue == Clue::Cup)
                window.draw(cupSprite);

            else if (selectedClue == Clue::Photo)
                window.draw(photoSprite);

            else if (selectedClue == Clue::HiddenLetter)
                window.draw(letterSprite);

            drawText(
                clueDescriptions[index],
                15, 75.f, 455.f
            );

            drawButton(35.f, 520.f, 180.f, 50.f,
                L"\u041d\u0430\u0437\u0430\u0434");

            bool alreadyFound =
                (selectedClue == Clue::Cup && foundCup) ||
                (selectedClue == Clue::Photo && foundPhoto) ||
                (selectedClue == Clue::HiddenLetter && foundLetter);

            if (alreadyFound)
            {
                drawButton(270.f, 505.f, 260.f, 55.f,
                    L"\u0423\u0436\u0435 \u0432 \u0436\u0443\u0440\u043d\u0430\u043b\u0435");
            }
            else
            {
                drawButton(270.f, 505.f, 260.f, 55.f,
                    L"\u0414\u043e\u0431\u0430\u0432\u0438\u0442\u044c \u0432 \u0436\u0443\u0440\u043d\u0430\u043b");
            }

            drawButton(585.f, 520.f, 180.f, 50.f,
                L"\u0416\u0443\u0440\u043d\u0430\u043b");
        }

        // ЖУРНАЛ
        else if (state == GameState::Journal)
        {
            drawPanel(65.f, 45.f, 670.f, 510.f);

            drawCenteredText(
                L"\u0416\u0443\u0440\u043d\u0430\u043b \u0440\u0430\u0441\u0441\u043b\u0435\u0434\u043e\u0432\u0430\u043d\u0438\u044f",
                27, 400.f, 90.f
            );

            float y = 165.f;

            if (foundCup)
            {
                drawText(L"\u2022 " + clueNames[0], 20, 115.f, y);
                y += 55.f;
            }

            if (foundPhoto)
            {
                drawText(L"\u2022 " + clueNames[1], 20, 115.f, y);
                y += 55.f;
            }

            if (foundLetter)
            {
                drawText(L"\u2022 " + clueNames[2], 20, 115.f, y);
                y += 55.f;
            }

            if (countClues() == 0)
            {
                drawText(
                    L"\u041f\u043e\u043a\u0430 \u043d\u0435\u0442 \u0434\u043e\u0431\u0430\u0432\u043b\u0435\u043d\u043d\u044b\u0445 \u0443\u043b\u0438\u043a.",
                    20, 115.f, 170.f
                );
            }

            drawText(
                L"\u0412\u0441\u0435\u0433\u043e: " +
                std::to_wstring(countClues()) + L"/3",
                19, 115.f, 440.f
            );

            drawButton(35.f, 520.f, 180.f, 50.f,
                L"\u0412 \u0433\u043e\u0441\u0442\u0438\u043d\u0443\u044e");
        }

        window.display();
    }

    return 0;
}
