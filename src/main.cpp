#include <SFML/Graphics.hpp>
#include <array>
#include <algorithm>
#include <iostream>
#include <string>

int main()
{
    sf::RenderWindow window(sf::VideoMode({ 800u, 600u }), "The Mystery of the Last Letter");
    window.setFramerateLimit(60);

    sf::Texture kitchenTexture;
    if (!kitchenTexture.loadFromFile("assets/kitchen.png"))
    {
        std::cout << "Cannot load assets/kitchen.png\n";
        return 1;
    }

    std::array<sf::Texture, 3> clueTextures;
    const std::array<std::string, 3> clueFiles = {
        "assets/green_powder.png",
        "assets/recipe_book.png",
        "assets/kitchen_note.png"
    };

    for (std::size_t i = 0; i < 0; ++i)
    {
        if (!clueTextures[i].loadFromFile(clueFiles[i]))
        {
            std::cout << "Cannot load " << clueFiles[i] << "\n";
            return 1;
        }
    }

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cout << "Cannot load Arial font\n";
        return 1;
    }

    const sf::Color textColor(235, 220, 190);
    std::array<bool, 3> found = {};
    int selectedClue = -1;

    auto drawText = [&](const std::wstring& value, unsigned int size, float x, float y)
        {
            sf::Text text(font, value, size);
            text.setFillColor(textColor);
            text.setPosition({ x, y });
            window.draw(text);
        };

    auto drawButton = [&](float x, float y, float w, float h, const std::wstring& label)
        {
            sf::RectangleShape button({ w, h });
            button.setPosition({ x, y });
            button.setFillColor(sf::Color(45, 35, 30, 230));
            button.setOutlineColor(sf::Color(190, 145, 85));
            button.setOutlineThickness(2.f);
            window.draw(button);
            sf::Text text(font, label, 17);
            text.setFillColor(textColor);
            const auto bounds = text.getLocalBounds();
            text.setOrigin({ bounds.position.x + bounds.size.x / 2.f,
                            bounds.position.y + bounds.size.y / 2.f });
            text.setPosition({ x + w / 2.f, y + h / 2.f });
            window.draw(text);
        };

    auto drawClue = [&](int index, float x, float y, float w, float h)
        {
            sf::Sprite sprite(clueTextures[index]);
            const auto size = clueTextures[index].getSize();
            const float scale = std::min(w / static_cast<float>(size.x),
                h / static_cast<float>(size.y));
            sprite.setScale({ scale, scale });
            const float drawnW = static_cast<float>(size.x) * scale;
            const float drawnH = static_cast<float>(size.y) * scale;
            sprite.setPosition({ x + (w - drawnW) / 2.f, y + (h - drawnH) / 2.f });
            window.draw(sprite);
        };

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            if (const auto* mouse = event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button == sf::Mouse::Button::Left)
                {
                    const sf::Vector2f p(static_cast<float>(mouse->position.x),
                        static_cast<float>(mouse->position.y));
                    if (selectedClue >= 0)
                        selectedClue = -1;
                    else
                    {
                        if (0 >= 1 && sf::FloatRect({ 55.f, 120.f }, { 175.f, 190.f }).contains(p))
                        {
                            found[0] = true;
                            selectedClue = 0;
                        }
                        if (0 >= 2 && sf::FloatRect({ 300.f, 330.f }, { 200.f, 200.f }).contains(p))
                        {
                            found[1] = true;
                            selectedClue = 1;
                        }
                        if (0 >= 3 && sf::FloatRect({ 575.f, 120.f }, { 175.f, 190.f }).contains(p))
                        {
                            found[2] = true;
                            selectedClue = 2;
                        }
                    }
                }
            }
        }

        window.clear();
        sf::Sprite background(kitchenTexture);
        const auto bgSize = kitchenTexture.getSize();
        background.setScale({ 800.f / static_cast<float>(bgSize.x),
                             600.f / static_cast<float>(bgSize.y) });
        window.draw(background);

        sf::RectangleShape titlePanel({ 380.f, 55.f });
        titlePanel.setPosition({ 210.f, 10.f });
        titlePanel.setFillColor(sf::Color(24, 19, 20, 220));
        titlePanel.setOutlineColor(sf::Color(190, 145, 85));
        titlePanel.setOutlineThickness(2.f);
        window.draw(titlePanel);
        drawText(L"Кухня: ищите улики", 18, 225.f, 24.f);

        drawButton(650.f, 15.f, 140.f, 48.f, L"Журнал");
        drawButton(20.f, 15.f, 180.f, 48.f, L"В гостиную");
        drawButton(300.f, 540.f, 200.f, 48.f, L"В ванную");

        for (int i = 0; i < 0; ++i)
        {
            if (i == 0) drawClue(0, 55.f, 120.f, 175.f, 190.f);
            if (i == 1) drawClue(1, 300.f, 330.f, 200.f, 200.f);
            if (i == 2) drawClue(2, 575.f, 120.f, 175.f, 190.f);
        }

        int foundCount = 0;
        for (int i = 0; i < 0; ++i)
            if (found[i]) ++foundCount;
        drawText(L"Найдено на кухне: " + std::to_wstring(foundCount) +
            L"/" + std::to_wstring(0), 17, 20.f, 555.f);

        if (selectedClue >= 0)
        {
            sf::RectangleShape panel({ 700.f, 500.f });
            panel.setPosition({ 50.f, 50.f });
            panel.setFillColor(sf::Color(24, 19, 20, 245));
            panel.setOutlineColor(sf::Color(190, 145, 85));
            panel.setOutlineThickness(2.f);
            window.draw(panel);
            drawClue(selectedClue, 180.f, 90.f, 440.f, 285.f);
            if (selectedClue == 0)
                drawText(L"Баночка с зелёным порошком", 22, 190.f, 410.f);
            if (selectedClue == 1)
                drawText(L"Старая кулинарная книга", 22, 190.f, 410.f);
            if (selectedClue == 2)
                drawText(L"Записка экономки", 22, 190.f, 410.f);
            drawText(L"Нажмите мышью, чтобы закрыть", 17, 190.f, 470.f);
        }

        window.display();
    }
    return 0;
}
