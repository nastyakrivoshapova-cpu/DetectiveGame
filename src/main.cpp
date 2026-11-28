
#include <SFML/Graphics.hpp>
#include <optional>
#include <iostream>

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800, 600 }),
        U"Тайна последнего письма"
    );

    // Загружаем изображение для фона
    sf::Texture backgroundTexture;

    if (!backgroundTexture.loadFromFile("assets/menu.png"))
    {
        std::cout << "Не удалось загрузить изображение!" << std::endl;
        return 1;
    }

    sf::Sprite background(backgroundTexture);

    window.setFramerateLimit(60);

    bool fullscreen = false;

    // Состояние игры
    bool gameStarted = false;

    // Шрифт
    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        return 1;
    }

    // Название игры
    sf::Text title(font, U"ТАЙНА ПОСЛЕДНЕГО ПИСЬМА", 36);
    title.setFillColor(sf::Color(220, 200, 240));
    title.setPosition({ 130.f, 100.f });

    // Кнопка "Новая игра"
    sf::RectangleShape newGameButton({ 260.f, 55.f });
    newGameButton.setPosition({ 270.f, 255.f });
    newGameButton.setFillColor(sf::Color(35, 30, 55));
    newGameButton.setOutlineThickness(2.f);
    newGameButton.setOutlineColor(sf::Color(160, 130, 190));

    // Кнопка "Продолжить"
    sf::RectangleShape continueButton({ 260.f, 55.f });
    continueButton.setPosition({ 270.f, 325.f });
    continueButton.setFillColor(sf::Color(35, 30, 55));
    continueButton.setOutlineThickness(2.f);
    continueButton.setOutlineColor(sf::Color(160, 130, 190));

    // Кнопка "Выход"
    sf::RectangleShape exitButton({ 260.f, 55.f });
    exitButton.setPosition({ 270.f, 395.f });
    exitButton.setFillColor(sf::Color(35, 30, 55));
    exitButton.setOutlineThickness(2.f);
    exitButton.setOutlineColor(sf::Color(160, 130, 190));

    // Текст кнопок
    sf::Text newGame(font, U"НОВАЯ ИГРА", 28);
    newGame.setFillColor(sf::Color::White);

    sf::Text continueGame(font, U"ПРОДОЛЖИТЬ", 28);
    continueGame.setFillColor(sf::Color::White);

    sf::Text exitGame(font, U"ВЫХОД", 28);
    exitGame.setFillColor(sf::Color::White);

    // Сообщение для игрока
    sf::Text message(font, U"", 22);
    message.setFillColor(sf::Color(220, 200, 240));
    message.setPosition({ 200.f, 500.f });

    // Заголовок первой сцены
    sf::Text introTitle(font, U"НАЧАЛО РАССЛЕДОВАНИЯ", 32);
    introTitle.setFillColor(sf::Color(220, 200, 240));

    // Вступление к истории
    sf::Text introText(
        font,
        U"Всё началось с одного загадочного письма...\n"
        U"В нём скрывалась тайна, которую предстоит раскрыть.",
        22
    );

    introText.setFillColor(sf::Color::White);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            // Закрытие окна
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }

            // Переключение режима клавишей F11
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::F11)
                {
                    fullscreen = !fullscreen;

                    if (fullscreen)
                    {
                        window.create(
                            sf::VideoMode::getDesktopMode(),
                            U"Тайна последнего письма",
                            sf::State::Fullscreen
                        );
                    }
                    else
                    {
                        window.create(
                            sf::VideoMode({ 800, 600 }),
                            U"Тайна последнего письма",
                            sf::State::Windowed
                        );
                    }

                    window.setFramerateLimit(60);
                }
            }

            // Обработка нажатия мыши
            if (!gameStarted)
            {
                if (const auto* mouse =
                    event->getIf<sf::Event::MouseButtonPressed>())
                {
                    if (mouse->button == sf::Mouse::Button::Left)
                    {
                        sf::Vector2f mousePosition =
                            window.mapPixelToCoords(mouse->position);

                        if (newGameButton.getGlobalBounds().contains(mousePosition))
                        {
                            gameStarted = true;
                        }
                        else if (continueButton.getGlobalBounds().contains(mousePosition))
                        {
                            message.setString(U"Сохранений пока нет");
                        }
                        else if (exitButton.getGlobalBounds().contains(mousePosition))
                        {
                            window.close();
                        }
                    }
                }
            }
        }

        // Настройка игровой области под размер окна
        sf::Vector2u windowSize = window.getSize();

        float ratio = static_cast<float>(windowSize.x) / windowSize.y;
        float viewWidth = 600.f * ratio;

        sf::View view(sf::FloatRect(
            { 0.f, 0.f },
            { 800.f, 600.f }
        ));

        view.setSize({ viewWidth, 600.f });
        view.setCenter({ 400.f, 300.f });

        window.setView(view);

        // Растягиваем изображение на весь экран
        background.setScale({
            viewWidth / backgroundTexture.getSize().x,
            600.f / backgroundTexture.getSize().y
            });

        background.setPosition({
            400.f - viewWidth / 2.f,
            0.f
            });

        // Центрируем элементы меню
        title.setPosition({
            400.f - title.getLocalBounds().size.x / 2.f,
            100.f
            });

        newGame.setPosition({
            400.f - newGame.getLocalBounds().size.x / 2.f,
            270.f
            });

        continueGame.setPosition({
            400.f - continueGame.getLocalBounds().size.x / 2.f,
            340.f
            });

        exitGame.setPosition({
            400.f - exitGame.getLocalBounds().size.x / 2.f,
            410.f
            });

        // Центрируем элементы первой сцены
        introTitle.setPosition({
            400.f - introTitle.getLocalBounds().size.x / 2.f,
            150.f
            });

        introText.setPosition({
            400.f - introText.getLocalBounds().size.x / 2.f,
            250.f
            });

        // Получаем положение мыши
        sf::Vector2i mousePixel = sf::Mouse::getPosition(window);
        sf::Vector2f mousePosition = window.mapPixelToCoords(mousePixel);

        // Подсветка кнопок главного меню
        if (!gameStarted)
        {
            if (newGameButton.getGlobalBounds().contains(mousePosition))
            {
                newGameButton.setFillColor(sf::Color(90, 65, 120));
                newGameButton.setOutlineColor(sf::Color(220, 190, 250));
            }
            else
            {
                newGameButton.setFillColor(sf::Color(35, 30, 55));
                newGameButton.setOutlineColor(sf::Color(160, 130, 190));
            }

            if (continueButton.getGlobalBounds().contains(mousePosition))
            {
                continueButton.setFillColor(sf::Color(90, 65, 120));
                continueButton.setOutlineColor(sf::Color(220, 190, 250));
            }
            else
            {
                continueButton.setFillColor(sf::Color(35, 30, 55));
                continueButton.setOutlineColor(sf::Color(160, 130, 190));
            }

            if (exitButton.getGlobalBounds().contains(mousePosition))
            {
                exitButton.setFillColor(sf::Color(90, 65, 120));
                exitButton.setOutlineColor(sf::Color(220, 190, 250));
            }
            else
            {
                exitButton.setFillColor(sf::Color(35, 30, 55));
                exitButton.setOutlineColor(sf::Color(160, 130, 190));
            }
        }

        // Отображение
        window.clear();

        window.draw(background);

        if (!gameStarted)
        {
            window.draw(newGameButton);
            window.draw(continueButton);
            window.draw(exitButton);

            window.draw(title);
            window.draw(newGame);
            window.draw(continueGame);
            window.draw(exitGame);
            window.draw(message);
        }
        else
        {
            window.draw(introTitle);
            window.draw(introText);
        }

        window.display();
    }

    return 0;
}

