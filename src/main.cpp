
#include <SFML/Graphics.hpp>
#include <iostream>
#include <string>
#include <array>
#include <optional>
#include <algorithm>
#include <sstream>
#include <vector>
enum class GameState
{
    Menu,
    Intro,
    Letter,
    LivingRoom,
    Kitchen,
    Bathroom,
    Bedroom,
    Inspect,
    Journal,
    Interrogation,
    FinalInvestigation,
    Ending,
    FinalScene
};

int main()
{
    sf::RenderWindow window(
        sf::VideoMode({ 800u, 600u }),
        "The Mystery of the Last Letter"
    );

    window.setFramerateLimit(60);

    // --------------------------------------------------
    // ШРИФТ
    // --------------------------------------------------

    sf::Font font;

    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
    {
        std::cout << "Cannot load font!\n";
        return 1;
    }

    // --------------------------------------------------
    // ТЕКСТУРЫ
    // --------------------------------------------------

    sf::Texture menuTexture;
    sf::Texture livingRoomTexture;
    sf::Texture kitchenTexture;
    sf::Texture bathroomTexture;
    sf::Texture bedroomTexture;

    std::array<sf::Texture, 12> clueTextures;

    if (!menuTexture.loadFromFile("assets/menu.png"))
    {
        std::cout << "Cannot load menu.png\n";
        return 1;
    }

    if (!livingRoomTexture.loadFromFile("assets/living_room.png"))
    {
        std::cout << "Cannot load living_room.png\n";
        return 1;
    }

    if (!kitchenTexture.loadFromFile("assets/kitchen.png"))
    {
        std::cout << "Cannot load kitchen.png\n";
        return 1;
    }

    if (!bathroomTexture.loadFromFile("assets/bathroom.png"))
    {
        std::cout << "Cannot load bathroom.png\n";
        return 1;
    }

    if (!bedroomTexture.loadFromFile("assets/bedroom.png"))
    {
        std::cout << "Cannot load bedroom.png\n";
        return 1;
    }

    const std::array<std::string, 12> clueFiles =
    {
        "assets/broken_cup.png",
        "assets/old_photo.png",
        "assets/hidden_letter.png",
        "assets/green_powder.png",
        "assets/recipe_book.png",
        "assets/kitchen_note.png",
        "assets/dirty_footprints.png",
        "assets/black_cloth.png",
        "assets/fogged_mirror.png",
        "assets/personal_diary.png",
        "assets/james_portrait.png",
        "assets/secret_documents.png"
    };

    for (int i = 0; i < 12; i++)
    {
        if (!clueTextures[i].loadFromFile(clueFiles[i]))
        {
            std::cout << "Cannot load: " << clueFiles[i] << "\n";
            return 1;
        }
    }

    // --------------------------------------------------
    // СОСТОЯНИЕ ИГРЫ
    //
    // --------------------------------------------------
    GameState state = GameState::Menu;

    // Состояние, в котором игрок остановился
    GameState savedGameState = GameState::Intro;

    // Есть ли сохранённый прогресс
    bool hasSavedProgress = false;

    bool fullscreen = false;

    std::array<bool, 12> foundClues = {};

    int selectedClue = 0;
    GameState journalReturnState = GameState::LivingRoom;
    // --------------------------------------------------
// СИСТЕМА ДОПРОСОВ
// --------------------------------------------------

// 0 — Томас
// 1 — Элеонора
// 2 — миссис Финч
// 3 — повторный допрос Томаса
// 4 — финальное расследование

    int interrogationStage = 0;

    // Номер текущей реплики
    int dialogueLine = 0;

    // Выборы игрока в финале
    int selectedSuspect = -1;
    int selectedMotive = -1;
    int selectedEvidence = -1;
    bool goodEnding = false;
    int finalDialogueLine = 0;
    // Реплики текущего допроса
    std::vector<std::wstring> currentDialogue;
    std::wstring interrogationTitle = L"Допрос Томаса Рида";
    // СОХРАНЕНИЕ ПРОГРЕССА
    std::array<bool, 12> savedFoundClues = {};
    int savedSelectedClue = 0;
    GameState savedJournalReturnState = GameState::LivingRoom;

    int savedInterrogationStage = 0;
    int savedDialogueLine = 0;
    int savedSelectedSuspect = -1;
    int savedSelectedMotive = -1;
    int savedSelectedEvidence = -1;

    bool savedGoodEnding = false;
    int savedFinalDialogueLine = 0;

    std::vector<std::wstring> savedCurrentDialogue;
    std::wstring savedInterrogationTitle;
    // Первый допрос Томаса
    const std::vector<std::wstring> thomasDialogue =
    {
        L"Детектив: Мистер Рид, замечали ли вы что-нибудь необычное перед исчезновением Генри?",
        L"Томас: Нет, сэр. В доме всё шло как обычно. Мистер Блэквуд часто просил приготовить ему особый чай.",
        L"Детектив: А что вы знаете о зелёном порошке, найденном на кухне?",
        L"Томас: Ничего. Я не знаю, откуда он взялся.",
        L"Детектив: В записке Генри сказано, что нельзя доверять тому, кто прислуживает в доме. Что вы об этом думаете?",
        L"Томас: Не понимаю, к чему вы ведёте... Я лишь выполняю свою работу."
    };

    // Допрос Элеоноры
    const std::vector<std::wstring> eleanorDialogue =
    {
        L"Детектив: Когда вы в последний раз видели Генри?",
        L"Элеонора: Вечером 13 октября. Он выглядел встревоженным и попросил меня не выходить из комнаты.",
        L"Детектив: Он объяснил почему?",
        L"Элеонора: Сказал, что кто-то в доме хочет причинить ему вред. Но имени не назвал.",
        L"Детектив: Вы узнаёте людей на старой семейной фотографии?",
        L"Элеонора: Кажется, да. Но фотография слишком старая, я не могу сказать наверняка.",
        L"Детектив: Вы знали о документах, спрятанных за шкафом?",
        L"Элеонора: Нет. И наследство здесь ни при чём. Я не причинила бы Генри вреда.",
        L"Детектив: Вы упомянули что-нибудь подозрительное?",
        L"Элеонора: Томас часто задерживался возле кабинета Генри. Однажды я слышала, как они спорили о каком-то Джеймсе."
    };

    // Допрос миссис Финч
    const std::vector<std::wstring> finchDialogue =
    {
        L"Детектив: Миссис Финч, кто готовил чай для мистера Блэквуда?",
        L"Миссис Финч: Обычно я, сэр. Но в тот вечер Томас сам распорядился приготовить особый чай.",
        L"Детектив: Кто отнёс поднос Генри?",
        L"Миссис Финч: Томас. Он сказал, что сам отнесёт его хозяину.",
        L"Детектив: Вы видели баночку с зелёным порошком?",
        L"Миссис Финч: Да. Она появилась на кухне примерно за неделю до исчезновения. Томас сказал, что это лекарство.",
        L"Детектив: Вы слышали что-нибудь ночью?",
        L"Миссис Финч: Около полуночи раздался громкий звук из спальни. А потом кто-то прошёл по коридору с тяжёлым предметом."
    };

    // Повторный допрос Томаса
    const std::vector<std::wstring> thomasSecondDialogue =
    {
        L"Детектив: Миссис Финч утверждает, что именно вы принесли порошок и отнесли чай Генри.",
        L"Томас: Я всего лишь выполнял распоряжения. Миссис Финч могла что-то перепутать.",
        L"Детектив: В дневнике Генри упоминается ваше имя. Он боялся, что вы узнаете правду о Джеймсе Блэквуде.",
        L"Томас: Значит, он всё-таки собирался рассказать...",
        L"Детектив: Кто такой Джеймс для вас?",
        L"Томас: Джеймс был моим отцом. Я сын младшего брата Генри. Я пришёл в этот дом не только ради работы. Я хотел узнать правду о своей семье.",
        L"Детектив: Что произошло с Генри?",
        L"Томас: Я не хотел его убивать. Он жив. Я спрятал его в тайной комнате за старой стеной в спальне. Он должен был рассказать мне правду."
    };
    // ФИНАЛЬНЫЙ ДИАЛОГ
    const std::vector<std::wstring> finalDialogue =
    {
        L"Генри: Томас... Значит, всё это время ты был рядом со мной?",
        L"Томас: Да. Я пришёл сюда, чтобы узнать правду о своём отце.",
        L"Генри: Я должен был рассказать тебе о Джеймсе гораздо раньше.",
        L"Томас: Я потерял столько лет, пытаясь понять, кем был мой отец.",
        L"Генри: Прости меня. Я больше не стану скрывать правду.",
        L"Детектив: Тайна семьи Блэквуд наконец раскрыта. Генри спасён, а Томас узнал правду о своём происхождении."
    };
    // --------------------------------------------------
    // НАЗВАНИЯ УЛИК
    // --------------------------------------------------

    const std::array<std::wstring, 12> clueNames =
    {
        L"\u0420\u0430\u0437\u0431\u0438\u0442\u0430\u044f \u0447\u0430\u0448\u043a\u0430",
        L"\u0421\u0442\u0430\u0440\u0430\u044f \u0444\u043e\u0442\u043e\u0433\u0440\u0430\u0444\u0438\u044f",
        L"\u0421\u043f\u0440\u044f\u0442\u0430\u043d\u043d\u043e\u0435 \u043f\u0438\u0441\u044c\u043c\u043e",
        L"\u0411\u0430\u043d\u043e\u0447\u043a\u0430 \u0441 \u0437\u0435\u043b\u0451\u043d\u044b\u043c \u043f\u043e\u0440\u043e\u0448\u043a\u043e\u043c",
        L"\u0421\u0442\u0430\u0440\u0430\u044f \u043a\u0443\u043b\u0438\u043d\u0430\u0440\u043d\u0430\u044f \u043a\u043d\u0438\u0433\u0430",
        L"\u0417\u0430\u043f\u0438\u0441\u043a\u0430 \u044d\u043a\u043e\u043d\u043e\u043c\u043a\u0438",
        L"\u0413\u0440\u044f\u0437\u043d\u044b\u0435 \u0441\u043b\u0435\u0434\u044b",
        L"\u041e\u0431\u0440\u044b\u0432\u043e\u043a \u0442\u043a\u0430\u043d\u0438",
        L"\u0417\u0430\u043f\u043e\u0442\u0435\u0432\u0448\u0435\u0435 \u0437\u0435\u0440\u043a\u0430\u043b\u043e",
        L"\u041b\u0438\u0447\u043d\u044b\u0439 \u0434\u043d\u0435\u0432\u043d\u0438\u043a \u0413\u0435\u043d\u0440\u0438",
        L"\u041f\u043e\u0440\u0442\u0440\u0435\u0442 \u0414\u0436\u0435\u0439\u043c\u0441\u0430 \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u0430",
        L"\u0422\u0430\u0439\u043d\u0430\u044f \u043d\u0438\u0448\u0430 \u0438 \u0434\u043e\u043a\u0443\u043c\u0435\u043d\u0442\u044b"
    };

    // --------------------------------------------------
    // ОПИСАНИЯ УЛИК
    // --------------------------------------------------

    const std::array<std::wstring, 12> clueDescriptions =
    {
        L"\u041d\u0430 \u043e\u0441\u043a\u043e\u043b\u043a\u0430\u0445 \u0447\u0430\u0448\u043a\u0438 \u0437\u0430\u043c\u0435\u0442\u043d\u044b \u0441\u043b\u0435\u0434\u044b \u0442\u0451\u043c\u043d\u043e-\u0437\u0435\u043b\u0451\u043d\u043e\u0433\u043e \u0432\u0435\u0449\u0435\u0441\u0442\u0432\u0430. \u0412\u043e\u0437\u043c\u043e\u0436\u043d\u043e, \u0432 \u0447\u0430\u0448\u043a\u0443 \u0447\u0442\u043e-\u0442\u043e \u043f\u043e\u0434\u043c\u0435\u0448\u0430\u043b\u0438.",

        L"\u041d\u0430 \u0444\u043e\u0442\u043e\u0433\u0440\u0430\u0444\u0438\u0438 \u0432\u0438\u0434\u043d\u0430 \u0441\u0435\u043c\u044c\u044f \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u043e\u0432. \u041d\u043e \u0432 \u0433\u043b\u0443\u0431\u0438\u043d\u0435 \u0441\u043d\u0438\u043c\u043a\u0430 \u0435\u0441\u0442\u044c \u043d\u0435\u0437\u043d\u0430\u043a\u043e\u043c\u044b\u0439 \u0447\u0435\u043b\u043e\u0432\u0435\u043a.",

        L"\u041f\u043e\u0434 \u0434\u0438\u0432\u0430\u043d\u043e\u043c \u043d\u0430\u0439\u0434\u0435\u043d\u043e \u043f\u0438\u0441\u044c\u043c\u043e. \u0412 \u043d\u0451\u043c \u043d\u0430\u043f\u0438\u0441\u0430\u043d\u043e: \u00ab\u0415\u0441\u043b\u0438 \u0441\u043e \u043c\u043d\u043e\u0439 \u0447\u0442\u043e-\u043d\u0438\u0431\u0443\u0434\u044c \u0441\u043b\u0443\u0447\u0438\u0442\u0441\u044f, \u0438\u0449\u0438\u0442\u0435 \u043f\u0440\u0430\u0432\u0434\u0443 \u0432 \u0442\u0430\u0439\u043d\u0438\u043a\u0435\u00bb.",

        L"\u0412 \u0448\u043a\u0430\u0444\u0443 \u043d\u0430\u0439\u0434\u0435\u043d\u0430 \u0431\u0430\u043d\u043e\u0447\u043a\u0430 \u0441 \u0442\u0451\u043c\u043d\u043e-\u0437\u0435\u043b\u0451\u043d\u044b\u043c \u043f\u043e\u0440\u043e\u0448\u043a\u043e\u043c. \u0412\u043e\u0437\u043c\u043e\u0436\u043d\u043e, \u044d\u0442\u043e \u0442\u043e \u0436\u0435 \u0432\u0435\u0449\u0435\u0441\u0442\u0432\u043e, \u0441\u043b\u0435\u0434\u044b \u043a\u043e\u0442\u043e\u0440\u043e\u0433\u043e \u0431\u044b\u043b\u0438 \u043d\u0430 \u0447\u0430\u0448\u043a\u0435.",

        L"\u041c\u0435\u0436\u0434\u0443 \u0441\u0442\u0440\u0430\u043d\u0438\u0446\u0430\u043c\u0438 \u043a\u043d\u0438\u0433\u0438 \u043d\u0430\u0439\u0434\u0435\u043d\u0430 \u0437\u0430\u043f\u0438\u0441\u043a\u0430. \u0412 \u043d\u0435\u0439 \u0443\u043a\u0430\u0437\u0430\u043d\u043e, \u0447\u0442\u043e \u0447\u0430\u0439 \u0434\u043b\u044f \u043c\u0438\u0441\u0442\u0435\u0440\u0430 \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u0430 \u043d\u0443\u0436\u043d\u043e \u0433\u043e\u0442\u043e\u0432\u0438\u0442\u044c \u043e\u0442\u0434\u0435\u043b\u044c\u043d\u043e.",

        L"\u0412 \u044f\u0449\u0438\u043a\u0435 \u043d\u0430\u0439\u0434\u0435\u043d\u0430 \u0437\u0430\u043f\u0438\u0441\u043a\u0430: \u00ab\u0427\u0430\u0439 \u0434\u043b\u044f \u043c\u0438\u0441\u0442\u0435\u0440\u0430 \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u0430 \u0433\u043e\u0442\u043e\u0432\u0438\u0442\u044c \u043e\u0442\u0434\u0435\u043b\u044c\u043d\u043e. \u0414\u043e\u0431\u0430\u0432\u043b\u044f\u0442\u044c \u0442\u043e\u043b\u044c\u043a\u043e \u043f\u043e \u0440\u0430\u0441\u043f\u043e\u0440\u044f\u0436\u0435\u043d\u0438\u044e \u0422. \u0420.\u00bb",

        L"\u041d\u0430 \u043f\u043e\u043b\u0443 \u0432\u0438\u0434\u043d\u044b \u0433\u0440\u044f\u0437\u043d\u044b\u0435 \u043e\u0442\u043f\u0435\u0447\u0430\u0442\u043a\u0438 \u043e\u0431\u0443\u0432\u0438. \u0421\u043b\u0435\u0434\u044b \u0432\u0435\u0434\u0443\u0442 \u043a \u0441\u0442\u0435\u043d\u0435, \u0437\u0430 \u043a\u043e\u0442\u043e\u0440\u043e\u0439 \u043f\u043e \u043f\u043b\u0430\u043d\u0443 \u0434\u043e\u043c\u0430 \u043d\u0430\u0445\u043e\u0434\u0438\u0442\u0441\u044f \u043a\u043e\u0440\u0438\u0434\u043e\u0440 \u0434\u043b\u044f \u043f\u0440\u0438\u0441\u043b\u0443\u0433\u0438.",

        L"\u041d\u0430 \u0440\u0443\u0447\u043a\u0435 \u0441\u0442\u0430\u0440\u043e\u0433\u043e \u0448\u043a\u0430\u0444\u0430 \u0437\u0430\u0446\u0435\u043f\u0438\u043b\u0441\u044f \u043e\u0431\u0440\u044b\u0432\u043e\u043a \u0447\u0451\u0440\u043d\u043e\u0439 \u0442\u043a\u0430\u043d\u0438. \u041e\u043d \u043f\u043e\u0445\u043e\u0436 \u043d\u0430 \u043c\u0430\u0442\u0435\u0440\u0438\u0430\u043b \u0444\u043e\u0440\u043c\u044b \u0434\u0432\u043e\u0440\u0435\u0446\u043a\u043e\u0433\u043e.",

        L"\u041d\u0430 \u0437\u0430\u043f\u043e\u0442\u0435\u0432\u0448\u0435\u043c \u0437\u0435\u0440\u043a\u0430\u043b\u0435 \u043e\u0431\u043d\u0430\u0440\u0443\u0436\u0435\u043d\u044b \u0441\u043b\u0435\u0434\u044b \u043f\u0430\u043b\u044c\u0446\u0435\u0432. \u041a\u0442\u043e-\u0442\u043e \u043d\u0430\u043f\u0438\u0441\u0430\u043b: \u00ab\u041e\u043d \u043d\u0435 \u0442\u043e\u0442, \u0437\u0430 \u043a\u043e\u0433\u043e \u0441\u0435\u0431\u044f \u0432\u044b\u0434\u0430\u0451\u0442\u00bb. \u0422\u043e\u043c\u0430\u0441 \u0441\u043a\u0440\u044b\u0432\u0430\u0435\u0442 \u0441\u0432\u043e\u044e \u043d\u0430\u0441\u0442\u043e\u044f\u0449\u0443\u044e \u043b\u0438\u0447\u043d\u043e\u0441\u0442\u044c.",

        L"\u0412 \u0434\u043d\u0435\u0432\u043d\u0438\u043a\u0435 \u0437\u0430\u043f\u0438\u0441\u0438 \u043e\u0442 3, 8 \u0438 13 \u043e\u043a\u0442\u044f\u0431\u0440\u044f. \u0413\u0435\u043d\u0440\u0438 \u043f\u0438\u0448\u0435\u0442, \u0447\u0442\u043e \u0422\u043e\u043c\u0430\u0441 \u0441\u043b\u0438\u0448\u043a\u043e\u043c \u043c\u043d\u043e\u0433\u043e \u0441\u043f\u0440\u0430\u0448\u0438\u0432\u0430\u0435\u0442 \u043e \u0431\u0440\u0430\u0442\u0435. \u0413\u0435\u043d\u0440\u0438 \u0431\u043e\u0438\u0442\u0441\u044f, \u0447\u0442\u043e \u0422\u043e\u043c\u0430\u0441 \u043d\u0430\u0439\u0434\u0451\u0442 \u0434\u043e\u043a\u0443\u043c\u0435\u043d\u0442\u044b.",

        L"\u041d\u0430 \u043f\u043e\u0440\u0442\u0440\u0435\u0442\u0435 \u0438\u0437\u043e\u0431\u0440\u0430\u0436\u0451\u043d \u0414\u0436\u0435\u0439\u043c\u0441 \u0411\u043b\u044d\u043a\u0432\u0443\u0434, \u043c\u043b\u0430\u0434\u0448\u0438\u0439 \u0431\u0440\u0430\u0442 \u0413\u0435\u043d\u0440\u0438. \u0414\u0435\u0442\u0435\u043a\u0442\u0438\u0432 \u0437\u0430\u043c\u0435\u0447\u0430\u0435\u0442 \u0441\u0445\u043e\u0434\u0441\u0442\u0432\u043e \u0441 \u043d\u0435\u0437\u043d\u0430\u043a\u043e\u043c\u0446\u0435\u043c \u043d\u0430 \u0441\u0442\u0430\u0440\u043e\u0439 \u0444\u043e\u0442\u043e\u0433\u0440\u0430\u0444\u0438\u0438.",

        L"\u0417\u0430 \u0448\u043a\u0430\u0444\u043e\u043c \u043e\u0431\u043d\u0430\u0440\u0443\u0436\u0435\u043d\u0430 \u0442\u0430\u0439\u043d\u0430\u044f \u043d\u0438\u0448\u0430. \u0412 \u043d\u0435\u0439 \u043b\u0435\u0436\u0430\u0442 \u0434\u043e\u043a\u0443\u043c\u0435\u043d\u0442\u044b, \u0441\u0442\u0430\u0440\u044b\u0439 \u043a\u043b\u044e\u0447 \u0438 \u043f\u0438\u0441\u044c\u043c\u043e. \u041e\u043d\u043e \u0434\u043e\u043a\u0430\u0437\u044b\u0432\u0430\u0435\u0442, \u0447\u0442\u043e \u0422\u043e\u043c\u0430\u0441 \u0420\u0438\u0434 \u2014 \u0441\u044b\u043d \u0414\u0436\u0435\u0439\u043c\u0441\u0430. \u0413\u0435\u043d\u0440\u0438 \u0441\u043a\u0440\u044b\u043b \u043e\u0431\u0441\u0442\u043e\u044f\u0442\u0435\u043b\u044c\u0441\u0442\u0432\u0430 \u0435\u0433\u043e \u0441\u043c\u0435\u0440\u0442\u0438 \u0438 \u043d\u0435 \u043f\u0440\u0438\u0437\u043d\u0430\u043b \u043f\u043b\u0435\u043c\u044f\u043d\u043d\u0438\u043a\u0430. \u0422\u043e\u043c\u0430\u0441 \u043f\u0440\u0438\u0448\u0451\u043b \u0432 \u043e\u0441\u043e\u0431\u043d\u044f\u043a \u043f\u043e\u0434 \u0447\u0443\u0436\u043e\u0439 \u0444\u0430\u043c\u0438\u043b\u0438\u0435\u0439, \u0447\u0442\u043e\u0431\u044b \u0443\u0437\u043d\u0430\u0442\u044c \u043f\u0440\u0430\u0432\u0434\u0443."
    };

    // --------------------------------------------------
    // ЦВЕТА
    // --------------------------------------------------

    sf::Color backgroundColor(24, 19, 20);
    sf::Color goldColor(190, 145, 85);
    sf::Color textColor(235, 220, 190);

    // --------------------------------------------------
    // ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ
    // --------------------------------------------------

    // Текст автоматически переносится по словам и не выходит за заданную ширину.
    auto drawText = [&](const std::wstring& string,
        unsigned int size, float x, float y, float maxWidth = 680.f)
        {
            std::wstringstream words(string);
            std::wstring word;
            std::wstring line;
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

    auto drawCenteredText = [&](const std::wstring& string,
        unsigned int size, float x, float y)
        {
            sf::Text text(font, string, size);
            while (text.getLocalBounds().size.x > 720.f && size > 12)
            {
                --size;
                text.setCharacterSize(size);
            }

            text.setFillColor(textColor);
            sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin({
                bounds.position.x + bounds.size.x / 2.f,
                bounds.position.y + bounds.size.y / 2.f
                });
            text.setPosition({ x, y });
            window.draw(text);
        };

    auto drawPanel = [&](float x, float y,
        float width, float height)
        {
            sf::RectangleShape panel({ width, height });

            panel.setPosition({ x, y });
            panel.setFillColor(sf::Color(30, 23, 21, 245));
            panel.setOutlineColor(goldColor);
            panel.setOutlineThickness(2.f);

            window.draw(panel);
        };

    auto drawButton = [&](float x, float y,
        float width, float height,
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

            // Уменьшаем шрифт, если надпись не помещается в кнопку.
            while (text.getLocalBounds().size.x > width - 18.f && fontSize > 11)
            {
                --fontSize;
                text.setCharacterSize(fontSize);
            }

            text.setFillColor(textColor);
            sf::FloatRect bounds = text.getLocalBounds();
            text.setOrigin({
                bounds.position.x + bounds.size.x / 2.f,
                bounds.position.y + bounds.size.y / 2.f
                });
            text.setPosition({ x + width / 2.f, y + height / 2.f });
            window.draw(text);
        };

    auto isInside = [](sf::Vector2f mouse,
        float x, float y, float width, float height)
        {
            return mouse.x >= x &&
                mouse.x <= x + width &&
                mouse.y >= y &&
                mouse.y <= y + height;
        };

    auto drawBackground = [&](sf::Texture& texture)
        {
            sf::Sprite sprite(texture);

            sf::Vector2u size = texture.getSize();

            sprite.setScale({
                800.f / static_cast<float>(size.x),
                600.f / static_cast<float>(size.y)
                });

            window.draw(sprite);
        };

    auto drawClueImage = [&](int index)
        {
            sf::Sprite sprite(clueTextures[index]);

            sf::Vector2u size = clueTextures[index].getSize();

            float scaleX = 440.f / static_cast<float>(size.x);
            float scaleY = 285.f / static_cast<float>(size.y);

            float scale = std::min(scaleX, scaleY);

            sprite.setScale({ scale, scale });

            float width = static_cast<float>(size.x) * scale;
            float height = static_cast<float>(size.y) * scale;

            sprite.setPosition({
                400.f - width / 2.f,
                130.f + (285.f - height) / 2.f
                });

            window.draw(sprite);
        };

    auto countClues = [&]()
        {
            int count = 0;

            for (bool found : foundClues)
            {
                if (found)
                    count++;
            }

            return count;
        };

    // --------------------------------------------------
    // ИГРОВОЙ ЦИКЛ
    // --------------------------------------------------

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();

            // КЛАВИАТУРА
            if (const auto* key = event->getIf<sf::Event::KeyPressed>())
            {
                if (key->code == sf::Keyboard::Key::F11)
                {
                    fullscreen = !fullscreen;

                    if (fullscreen)
                    {
                        window.create(
                            sf::VideoMode({ 800u, 600u }),
                            "The Mystery of the Last Letter",
                            sf::State::Fullscreen
                        );
                    }
                    else
                    {
                        window.create(
                            sf::VideoMode({ 800u, 600u }),
                            "The Mystery of the Last Letter",
                            sf::State::Windowed
                        );
                    }

                    window.setFramerateLimit(60);
                }

                if (key->code == sf::Keyboard::Key::Escape)
                {
                    if (state != GameState::Menu)
                    {
                        savedGameState = state;

                        savedFoundClues = foundClues;
                        savedSelectedClue = selectedClue;
                        savedJournalReturnState = journalReturnState;

                        savedInterrogationStage = interrogationStage;
                        savedDialogueLine = dialogueLine;
                        savedSelectedSuspect = selectedSuspect;
                        savedSelectedMotive = selectedMotive;
                        savedSelectedEvidence = selectedEvidence;

                        savedGoodEnding = goodEnding;
                        savedFinalDialogueLine = finalDialogueLine;

                        savedCurrentDialogue = currentDialogue;
                        savedInterrogationTitle = interrogationTitle;

                        hasSavedProgress = true;

                        state = GameState::Menu;

                        std::cout << "PROGRESS SAVED! State: "
                            << static_cast<int>(savedGameState) << std::endl;
                    }
                }
            } 

            // МЫШЬ
            if (const auto* mouse =
                event->getIf<sf::Event::MouseButtonPressed>())
            {
                if (mouse->button != sf::Mouse::Button::Left)
                    continue;

                sf::Vector2f position =
                    window.mapPixelToCoords(mouse->position);

                // ГЛАВНОЕ МЕНЮ
                // На картинке menu.png кнопки уже нарисованы.
                // Здесь только обработка нажатий по ним.

                if (state == GameState::Menu)
                {
                    // Кнопка «Продолжить»
                    if (isInside(position, 310.f, 320.f, 175.f, 55.f))
                    {
                        std::cout << "MENU CLICK DETECTED!" << std::endl;
                        std::cout << "CONTINUE CLICKED. Saved progress: "
                            << hasSavedProgress << std::endl;
                        if (hasSavedProgress)
                        {
                            std::cout << "SAVE EXISTS!" << std::endl;

                            state = savedGameState;
                            foundClues = savedFoundClues;
                            selectedClue = savedSelectedClue;
                            journalReturnState = savedJournalReturnState;

                            interrogationStage = savedInterrogationStage;
                            dialogueLine = savedDialogueLine;
                            selectedSuspect = savedSelectedSuspect;
                            selectedMotive = savedSelectedMotive;
                            selectedEvidence = savedSelectedEvidence;

                            goodEnding = savedGoodEnding;
                            finalDialogueLine = savedFinalDialogueLine;

                            currentDialogue = savedCurrentDialogue;
                            interrogationTitle = savedInterrogationTitle;

                            std::cout << "RESTORED STATE: "
                                << static_cast<int>(state) << std::endl;
                        }
                        else
                        {
                            std::cout << "NO SAVE!" << std::endl;
                            state = GameState::Intro;
                        }
                    }

                    // Кнопка «Новая игра»
                    else if (isInside(position, 310.f, 395.f, 175.f, 55.f))
                    {
                        foundClues.fill(false);
                        selectedClue = 0;

                        interrogationStage = 0;
                        dialogueLine = 0;
                        selectedSuspect = -1;
                        selectedMotive = -1;
                        selectedEvidence = -1;

                        hasSavedProgress = false;
                        savedGameState = GameState::Intro;
                        state = GameState::Intro;
                    }

                    // Кнопка «Выход»
                    else if (isInside(position, 310.f, 455.f, 175.f, 55.f))
                    {
                        window.close();
                    }
                }

                // ВСТУПЛЕНИЕ
                else if (state == GameState::Intro)
                {
                    if (isInside(position, 285.f, 492.f, 230.f, 48.f))
                        state = GameState::Letter;
                }

                // ПИСЬМО ГЕНРИ
                else if (state == GameState::Letter)
                {
                    if (isInside(position, 285.f, 492.f, 230.f, 48.f))
                        state = GameState::LivingRoom;
                }

                // ГОСТИНАЯ
                else if (state == GameState::LivingRoom)
                {
                    if (isInside(position, 650.f, 15.f, 140.f, 48.f))
                    {
                        journalReturnState = GameState::LivingRoom;
                        state = GameState::Journal;
                    }
                    else if (isInside(position, 65.f, 385.f, 165.f, 155.f))
                    {
                        selectedClue = 0;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 575.f, 55.f, 155.f, 190.f))
                    {
                        selectedClue = 1;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 300.f, 490.f, 280.f, 50.f))
                    {
                        selectedClue = 2;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 20.f, 15.f, 180.f, 48.f))
                    {
                        state = GameState::Kitchen;
                    }
                }

                // КУХНЯ
                else if (state == GameState::Kitchen)
                {
                    if (isInside(position, 650.f, 15.f, 140.f, 48.f))
                    {
                        journalReturnState = GameState::Kitchen;
                        state = GameState::Journal;
                    }
                    else if (isInside(position, 55.f, 120.f, 175.f, 190.f))
                    {
                        selectedClue = 3;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 300.f, 330.f, 200.f, 200.f))
                    {
                        selectedClue = 4;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 575.f, 120.f, 175.f, 190.f))
                    {
                        selectedClue = 5;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 20.f, 15.f, 180.f, 48.f))
                    {
                        state = GameState::LivingRoom;
                    }
                    else if (isInside(position, 300.f, 540.f, 200.f, 48.f))
                    {
                        state = GameState::Bathroom;
                    }
                }

                // ВАННАЯ
                else if (state == GameState::Bathroom)
                {
                    if (isInside(position, 650.f, 15.f, 140.f, 48.f))
                    {
                        journalReturnState = GameState::Bathroom;
                        state = GameState::Journal;
                    }
                    else if (isInside(position, 200.f, 330.f, 230.f, 190.f))
                    {
                        selectedClue = 6;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 500.f, 150.f, 220.f, 230.f))
                    {
                        selectedClue = 7;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 280.f, 75.f, 230.f, 240.f))
                    {
                        selectedClue = 8;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 20.f, 15.f, 180.f, 48.f))
                    {
                        state = GameState::Kitchen;
                    }
                    else if (isInside(position, 300.f, 540.f, 200.f, 48.f))
                    {
                        state = GameState::Bedroom;
                    }
                }

                // СПАЛЬНЯ
                else if (state == GameState::Bedroom)
                {
                    if (isInside(position, 650.f, 15.f, 140.f, 48.f))
                    {
                        journalReturnState = GameState::Bedroom;
                        state = GameState::Journal;
                    }
                    else if (isInside(position, 105.f, 135.f, 190.f, 210.f))
                    {
                        selectedClue = 9;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 650.f, 95.f, 100.f, 100.f))
                    {
                        selectedClue = 10;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 450.f, 70.f, 200.f, 200.f))
                    {
                        selectedClue = 11;
                        state = GameState::Inspect;
                    }
                    else if (isInside(position, 20.f, 15.f, 180.f, 48.f))
                    {
                        state = GameState::Bathroom;
                    }
                    else if (countClues() == 12 && isInside(position, 290.f, 540.f, 220.f, 48.f))
                    {
                        state = GameState::Interrogation;

                        interrogationStage = 0;
                        dialogueLine = 0;
                        currentDialogue = thomasDialogue;
                    }
                }

                // ДОПРОС
                else if (state == GameState::Interrogation)
                {
                    if (isInside(position, 285.f, 510.f, 230.f, 48.f))
                    {
                        if (dialogueLine < static_cast<int>(currentDialogue.size()) - 1)
                        {
                            dialogueLine++;
                        }
                        else
                        {
                            interrogationStage++;
                            dialogueLine = 0;

                            if (interrogationStage == 1)
                            {
                                currentDialogue = eleanorDialogue;
                                interrogationTitle = L"Допрос Элеоноры Блэквуд";
                            }
                            else if (interrogationStage == 2)
                            {
                                currentDialogue = finchDialogue;
                                interrogationTitle = L"Допрос миссис Финч";
                            }
                            else if (interrogationStage == 3)
                            {
                                currentDialogue = thomasSecondDialogue;
                                interrogationTitle = L"Повторный допрос Томаса";
                            }
                            else if (interrogationStage == 4)
                            {
                                state = GameState::FinalInvestigation;
                                selectedSuspect = -1;
                                selectedMotive = -1;
                                selectedEvidence = -1;
                            }
                        }
                    }
                }

                // ФИНАЛЬНОЕ РАССЛЕДОВАНИЕ
                else if (state == GameState::FinalInvestigation)
                {
                    // Подозреваемый
                    if (isInside(position, 70.f, 205.f, 205.f, 42.f))
                        selectedSuspect = 0;
                    else if (isInside(position, 297.f, 205.f, 205.f, 42.f))
                        selectedSuspect = 1;
                    else if (isInside(position, 525.f, 205.f, 205.f, 42.f))
                        selectedSuspect = 2;

                    // Мотив
                    else if (isInside(position, 70.f, 295.f, 205.f, 42.f))
                        selectedMotive = 0;
                    else if (isInside(position, 297.f, 295.f, 205.f, 42.f))
                        selectedMotive = 1;
                    else if (isInside(position, 525.f, 295.f, 205.f, 42.f))
                        selectedMotive = 2;

                    // Главная улика
                    else if (isInside(position, 70.f, 385.f, 205.f, 42.f))
                        selectedEvidence = 0;
                    else if (isInside(position, 297.f, 385.f, 205.f, 42.f))
                        selectedEvidence = 1;
                    else if (isInside(position, 525.f, 385.f, 205.f, 42.f))
                        selectedEvidence = 2;

                    // Завершить расследование
                    else if (isInside(position, 305.f, 495.f, 190.f, 45.f))
                    {
                        if (selectedSuspect != -1 &&
                            selectedMotive != -1 &&
                            selectedEvidence != -1)
                        {
                            goodEnding = (selectedSuspect == 0 &&
                                selectedMotive == 0 &&
                                selectedEvidence == 0);
                            state = GameState::Ending;
                        }
                    }
                }
                // ВОЗВРАТ К РАССЛЕДОВАНИЮ
                else if (state == GameState::Ending)
                {
                    if (!goodEnding &&
                        isInside(position, 285.f, 445.f, 230.f, 48.f))
                    {
                        state = GameState::FinalInvestigation;
                    }
                    if (goodEnding &&
                        isInside(position, 285.f, 445.f, 230.f, 48.f))
                    {
                        finalDialogueLine = 0;
                        state = GameState::FinalScene;
                    }
}
// ФИНАЛЬНАЯ СЦЕНА
                else if (state == GameState::FinalScene)
                {
                    if (finalDialogueLine < static_cast<int>(finalDialogue.size()) - 1)
                    {
                        if (isInside(position, 285.f, 455.f, 230.f, 48.f))
                        {
                            finalDialogueLine++;
                        }
                    }
                    else if (isInside(position, 115.f, 455.f, 250.f, 48.f))
                    {
                        foundClues.fill(false);
                        selectedClue = 0;
                        interrogationStage = 0;
                        dialogueLine = 0;
                        selectedSuspect = -1;
                        selectedMotive = -1;
                        selectedEvidence = -1;
                        goodEnding = false;
                        finalDialogueLine = 0;
                        currentDialogue = thomasDialogue;
                        interrogationTitle = L"Допрос Томаса Рида";

                        state = GameState::Intro;;
                    }
                    else if (isInside(position, 435.f, 455.f, 250.f, 48.f))
                    {
                        state = GameState::Menu;
                    }
                    }
                // ОСМОТР УЛИКИ
                else if (state == GameState::Inspect)
                {
                    if (isInside(position, 270.f, 500.f, 260.f, 48.f))
                    {
                        foundClues[selectedClue] = true;
                    }
                    else if (isInside(position, 35.f, 520.f, 180.f, 48.f))
                    {
                        if (selectedClue < 3)
                            state = GameState::LivingRoom;
                        else if (selectedClue < 6)
                            state = GameState::Kitchen;
                        else if (selectedClue < 9)
                            state = GameState::Bathroom;
                        else
                            state = GameState::Bedroom;
                    }
                    else if (isInside(position, 585.f, 520.f, 180.f, 48.f))
                    {
                        journalReturnState = selectedClue < 3 ? GameState::LivingRoom :
                            (selectedClue < 6 ? GameState::Kitchen :
                                (selectedClue < 9 ? GameState::Bathroom : GameState::Bedroom));
                        state = GameState::Journal;
                    }
                }

                // ЖУРНАЛ
                else if (state == GameState::Journal)
                {
                    if (isInside(position, 35.f, 520.f, 180.f, 48.f))
                    {
                        state = journalReturnState;
                    }
                }
            }
        }

        window.clear(backgroundColor);

        // --------------------------------------------------
        // ГЛАВНОЕ МЕНЮ
        // --------------------------------------------------

        if (state == GameState::Menu)
        {
            drawBackground(menuTexture);

            // Заголовок и кнопки не рисуем повторно:
            // они уже находятся на изображении menu.png.
        }

        // --------------------------------------------------
        // ВСТУПЛЕНИЕ
        // --------------------------------------------------

        else if (state == GameState::Intro)
        {
            drawPanel(85.f, 95.f, 630.f, 410.f);

            drawCenteredText(
                L"\u041e\u0441\u043e\u0431\u043d\u044f\u043a \u0411\u043b\u044d\u043a\u0432\u0443\u0434",
                30, 400.f, 145.f
            );

            drawText(
                L"\u041e\u043a\u0442\u044f\u0431\u0440\u044c 1897 \u0433\u043e\u0434\u0430.",
                22, 130.f, 205.f
            );

            drawText(
                L"\u0412\u044b \u043f\u043e\u043b\u0443\u0447\u0438\u043b\u0438 \u043f\u0438\u0441\u044c\u043c\u043e",
                19, 130.f, 260.f, 530.f
            );

            drawText(
                L"\u043e\u0442 \u0445\u043e\u0437\u044f\u0438\u043d\u0430 \u0441\u0442\u0430\u0440\u043e\u0433\u043e \u043e\u0441\u043e\u0431\u043d\u044f\u043a\u0430.",
                19, 130.f, 295.f, 530.f
            );

            drawText(
                L"\u0413\u0435\u043d\u0440\u0438 \u0411\u043b\u044d\u043a\u0432\u0443\u0434 \u0431\u0435\u0441\u0441\u043b\u0435\u0434\u043d\u043e",
                19, 130.f, 345.f, 530.f
            );

            drawText(
                L"\u0438\u0441\u0447\u0435\u0437. \u0412\u0430\u043c \u043f\u0440\u0435\u0434\u0441\u0442\u043e\u0438\u0442 \u043d\u0430\u0439\u0442\u0438 \u0435\u0433\u043e.",
                19, 130.f, 380.f, 530.f
            );

            drawButton(285.f, 492.f, 230.f, 48.f,
                L"\u0414\u0430\u043b\u0435\u0435");
        }

        // --------------------------------------------------
        // ПИСЬМО
        // --------------------------------------------------

        else if (state == GameState::Letter)
        {
            drawPanel(70.f, 55.f, 660.f, 490.f);

            drawCenteredText(
                L"\u041f\u0438\u0441\u044c\u043c\u043e \u0413\u0435\u043d\u0440\u0438 \u0411\u043b\u044d\u043a\u0432\u0443\u0434\u0430",
                27, 400.f, 100.f
            );

            drawText(
                L"\u041e\u0441\u043e\u0431\u043d\u044f\u043a \u0411\u043b\u044d\u043a\u0432\u0443\u0434. 14 \u043e\u043a\u0442\u044f\u0431\u0440\u044f 1897 \u0433\u043e\u0434\u0430.",
                16, 110.f, 160.f
            );

            drawText(
                L"\u0423\u0432\u0430\u0436\u0430\u0435\u043c\u044b\u0439 \u0433\u043e\u0441\u043f\u043e\u0434\u0438\u043d \u0434\u0435\u0442\u0435\u043a\u0442\u0438\u0432!",
                18, 110.f, 220.f
            );

            drawText(
                L"\u0412 \u043c\u043e\u0451\u043c \u0434\u043e\u043c\u0435 \u043f\u0440\u043e\u0438\u0441\u0445\u043e\u0434\u0438\u0442 \u0447\u0442\u043e-\u0442\u043e \u0441\u0442\u0440\u0430\u043d\u043d\u043e\u0435.",
                17, 110.f, 270.f, 570.f
            );

            drawText(
                L"\u042f \u0431\u043e\u043b\u044c\u0448\u0435 \u043d\u0435 \u043c\u043e\u0433\u0443 \u0434\u043e\u0432\u0435\u0440\u044f\u0442\u044c",
                17, 110.f, 305.f, 570.f
            );

            drawText(
                L"\u0434\u0430\u0436\u0435 \u0442\u0435\u043c, \u043a\u0442\u043e \u0436\u0438\u0432\u0451\u0442 \u0440\u044f\u0434\u043e\u043c.",
                17, 110.f, 340.f, 570.f
            );

            drawText(
                L"\u041d\u0435 \u0434\u043e\u0432\u0435\u0440\u044f\u0439\u0442\u0435 \u0442\u043e\u043c\u0443, \u043a\u0442\u043e \u0432\u0441\u0442\u0440\u0435\u0442\u0438\u0442 \u0432\u0430\u0441 \u0443 \u0434\u0432\u0435\u0440\u0435.",
                15, 110.f, 390.f, 570.f
            );

            drawText(
                L"\u0413\u0435\u043d\u0440\u0438 \u0411\u043b\u044d\u043a\u0432\u0443\u0434",
                18, 110.f, 440.f
            );

            drawButton(285.f, 492.f, 230.f, 48.f,
                L"\u041d\u0430\u0447\u0430\u0442\u044c \u043e\u0441\u043c\u043e\u0442\u0440");
        }

        // --------------------------------------------------
        // ГОСТИНАЯ
        // --------------------------------------------------

        else if (state == GameState::LivingRoom)
        {
            drawBackground(livingRoomTexture);

            drawPanel(210.f, 10.f, 380.f, 55.f);

            drawText(
                L"\u0413\u043e\u0441\u0442\u0438\u043d\u0430\u044f: \u0438\u0449\u0438\u0442\u0435 \u0443\u043b\u0438\u043a\u0438",
                17, 225.f, 24.f
            );

            drawButton(650.f, 15.f, 140.f, 48.f,
                L"\u0416\u0443\u0440\u043d\u0430\u043b");

            drawButton(20.f, 15.f, 180.f, 48.f,
                L"\u041d\u0430 \u043a\u0443\u0445\u043d\u044e");

            drawText(
                L"\u041d\u0430\u0439\u0434\u0435\u043d\u043e: " +
                std::to_wstring(countClues()) + L"/12",
                17, 20.f, 555.f
            );
        }

        // --------------------------------------------------
        // КУХНЯ
        // --------------------------------------------------

        else if (state == GameState::Kitchen)
        {
            drawBackground(kitchenTexture);

            drawPanel(210.f, 10.f, 380.f, 55.f);

            drawText(
                L"\u041a\u0443\u0445\u043d\u044f: \u0438\u0449\u0438\u0442\u0435 \u0443\u043b\u0438\u043a\u0438",
                18, 225.f, 24.f
            );

            drawButton(650.f, 15.f, 140.f, 48.f,
                L"\u0416\u0443\u0440\u043d\u0430\u043b");

            drawButton(20.f, 15.f, 180.f, 48.f,
                L"\u0412 \u0433\u043e\u0441\u0442\u0438\u043d\u0443\u044e");

            drawButton(300.f, 540.f, 200.f, 48.f,
                L"\u0412 \u0432\u0430\u043d\u043d\u0443\u044e");

            drawText(
                L"\u041d\u0430\u0439\u0434\u0435\u043d\u043e: " +
                std::to_wstring(countClues()) + L"/12",
                17, 20.f, 555.f
            );
        }

        // --------------------------------------------------
        // ВАННАЯ
        // --------------------------------------------------

        else if (state == GameState::Bathroom)
        {
            drawBackground(bathroomTexture);

            drawPanel(210.f, 10.f, 380.f, 55.f);
            drawText(
                L"\u0412\u0430\u043d\u043d\u0430\u044f: \u0438\u0449\u0438\u0442\u0435 \u0443\u043b\u0438\u043a\u0438",
                18, 225.f, 24.f, 350.f
            );

            drawButton(20.f, 15.f, 180.f, 48.f,
                L"\u0412 \u043a\u0443\u0445\u043d\u044e");
            drawButton(650.f, 15.f, 140.f, 48.f,
                L"\u0416\u0443\u0440\u043d\u0430\u043b");
            drawButton(300.f, 540.f, 200.f, 48.f,
                L"\u0412 \u0441\u043f\u0430\u043b\u044c\u043d\u044e");

            drawText(
                L"\u041d\u0430\u0439\u0434\u0435\u043d\u043e: " +
                std::to_wstring(countClues()) + L"/12",
                17, 20.f, 555.f
            );
        }

        // --------------------------------------------------
        // СПАЛЬНЯ
        // --------------------------------------------------

        else if (state == GameState::Bedroom)
        {
            drawBackground(bedroomTexture);
            drawPanel(210.f, 10.f, 380.f, 55.f);
            drawText(L"\u0421\u043f\u0430\u043b\u044c\u043d\u044f: \u0438\u0449\u0438\u0442\u0435 \u0443\u043b\u0438\u043a\u0438", 18, 225.f, 24.f, 350.f);
            drawButton(20.f, 15.f, 180.f, 48.f, L"\u0412 \u0432\u0430\u043d\u043d\u0443\u044e");
            drawButton(650.f, 15.f, 140.f, 48.f, L"\u0416\u0443\u0440\u043d\u0430\u043b");
            drawText(L"\u041d\u0430\u0439\u0434\u0435\u043d\u043e: " + std::to_wstring(countClues()) + L"/12", 17, 20.f, 555.f);
            if (countClues() == 12)
                drawButton(290.f, 540.f, 220.f, 48.f, L"\u041d\u0430\u0447\u0430\u0442\u044c \u0434\u043e\u043f\u0440\u043e\u0441");
        }

        // --------------------------------------------------
        // ДОПРОС И РАЗВЯЗКА
        // --------------------------------------------------

        else if (state == GameState::Interrogation)
        {
            drawPanel(55.f, 45.f, 690.f, 510.f);

            drawCenteredText(
                interrogationTitle,
                27, 400.f, 90.f
            );

            drawText(
                currentDialogue[dialogueLine],
                19, 100.f, 180.f, 600.f
            );

            drawButton(
                285.f, 510.f, 230.f, 48.f,
                L"Далее"
            );
        }
        // --------------------------------------------------
// ФИНАЛЬНОЕ РАССЛЕДОВАНИЕ
// --------------------------------------------------

        else if (state == GameState::FinalInvestigation)
        {
            drawPanel(55.f, 25.f, 690.f, 550.f);

            drawCenteredText(
                L"Последнее расследование",
                26, 400.f, 55.f
            );

            drawText(
                L"Кто виновен, каков его мотив и какая улика это доказывает?",
                16, 85.f, 105.f, 630.f
            );

            drawText(L"Подозреваемый:", 17, 85.f, 175.f);
            drawButton(70.f, 205.f, 205.f, 42.f,
                selectedSuspect == 0 ? L"✓ Томас Рид" : L"Томас Рид");
            drawButton(297.f, 205.f, 205.f, 42.f,
                selectedSuspect == 1 ? L"✓ Элеонора" : L"Элеонора");
            drawButton(525.f, 205.f, 205.f, 42.f,
                selectedSuspect == 2 ? L"✓ Миссис Финч" : L"Миссис Финч");

            drawText(L"Мотив:", 17, 85.f, 265.f);
            drawButton(70.f, 295.f, 205.f, 42.f,
                selectedMotive == 0 ? L"✓ Правда об отце" : L"Правда об отце");
            drawButton(297.f, 295.f, 205.f, 42.f,
                selectedMotive == 1 ? L"✓ Наследство" : L"Наследство");
            drawButton(525.f, 295.f, 205.f, 42.f,
                selectedMotive == 2 ? L"✓ Месть" : L"Месть");

            drawText(L"Главная улика:", 17, 85.f, 355.f);
            drawButton(70.f, 385.f, 205.f, 42.f,
                selectedEvidence == 0 ? L"✓ Тайные документы" : L"Тайные документы");
            drawButton(297.f, 385.f, 205.f, 42.f,
                selectedEvidence == 1 ? L"✓ Дневник Генри" : L"Дневник Генри");
            drawButton(525.f, 385.f, 205.f, 42.f,
                selectedEvidence == 2 ? L"✓ Записка на кухне" : L"Записка на кухне");

            drawButton(305.f, 495.f, 190.f, 45.f,
                L"Завершить расследование");
        }

        // КОНЦОВКА
        else if (state == GameState::Ending)
        {
            drawPanel(55.f, 35.f, 690.f, 530.f);

            if (goodEnding)
            {
                drawCenteredText(L"Тайна раскрыта!", 30, 400.f, 105.f);
                drawButton(285.f, 445.f, 230.f, 48.f,
                    L"Посмотреть финал");
                drawText(L"Вы правильно определили виновника — Томаса Рида.",
                    19, 105.f, 205.f, 590.f);
                drawText(L"Он хотел узнать правду о своём отце Джеймсе.",
                    19, 105.f, 260.f, 590.f);
                drawText(L"Тайные документы подтвердили его родство с Джеймсом.",
                    18, 105.f, 315.f, 590.f);
                drawText(L"Генри найден живым, а семейная тайна раскрыта.",
                    18, 105.f, 370.f, 590.f);
            }
            else
            {
                drawCenteredText(L"Расследование не завершено", 27, 400.f, 105.f);
                drawText(L"Ваш вывод оказался неверным.",
                    19, 105.f, 220.f, 590.f);
                drawText(L"Вспомните признание Томаса и документы, найденные в тайнике.",
                    18, 105.f, 275.f, 590.f);
                drawText(L"Истинный мотив Томаса — узнать правду о своём отце.",
                    18, 105.f, 330.f, 590.f);
                drawButton(285.f, 445.f, 230.f, 48.f,
                    L"Вернуться к расследованию");
            }
        }
        // --------------------------------------------------
// ФИНАЛЬНАЯ СЦЕНА
// --------------------------------------------------

        else if (state == GameState::FinalScene)
        {
            drawPanel(55.f, 65.f, 690.f, 470.f);

            drawCenteredText(
                L"Тайна последнего письма",
                30, 400.f, 115.f
            );

            drawText(
                finalDialogue[finalDialogueLine],
                19, 100.f, 220.f, 600.f
            );

            if (finalDialogueLine < static_cast<int>(finalDialogue.size()) - 1)
            {
                drawButton(285.f, 455.f, 230.f, 48.f,
                    L"Далее");
            }
            else
            {
                drawButton(115.f, 455.f, 250.f, 48.f,
                    L"Начать заново");

                drawButton(435.f, 455.f, 250.f, 48.f,
                    L"Главное меню");
            }
            }
        // --------------------------------------------------
        // ОСМОТР УЛИКИ
        // --------------------------------------------------

        else if (state == GameState::Inspect)
        {
            drawPanel(25.f, 15.f, 750.f, 570.f);

            drawCenteredText(
                clueNames[selectedClue],
                24, 400.f, 65.f
            );

            drawClueImage(selectedClue);

            drawText(
                clueDescriptions[selectedClue],
                15, 65.f, 430.f, 670.f
            );

            drawButton(35.f, 520.f, 180.f, 48.f,
                L"\u041d\u0430\u0437\u0430\u0434");

            if (foundClues[selectedClue])
            {
                drawButton(270.f, 500.f, 260.f, 48.f,
                    L"\u0423\u0436\u0435 \u0432 \u0436\u0443\u0440\u043d\u0430\u043b\u0435");
            }
            else
            {
                drawButton(270.f, 500.f, 260.f, 48.f,
                    L"\u0414\u043e\u0431\u0430\u0432\u0438\u0442\u044c \u0432 \u0436\u0443\u0440\u043d\u0430\u043b");
            }

            drawButton(585.f, 520.f, 180.f, 48.f,
                L"\u0416\u0443\u0440\u043d\u0430\u043b");
        }

        // --------------------------------------------------
        // ЖУРНАЛ
        // --------------------------------------------------

        else if (state == GameState::Journal)
        {
            drawPanel(55.f, 35.f, 690.f, 530.f);

            drawCenteredText(
                L"\u0416\u0443\u0440\u043d\u0430\u043b \u0440\u0430\u0441\u0441\u043b\u0435\u0434\u043e\u0432\u0430\u043d\u0438\u044f",
                26, 400.f, 75.f
            );

            float y = 125.f;

            for (int i = 0; i < 12; i++)
            {
                if (foundClues[i])
                {
                    drawText(
                        L"\u2022 " + clueNames[i],
                        15, 100.f, y, 580.f
                    );

                    y += 27.f;
                }
            }

            if (countClues() == 0)
            {
                drawText(
                    L"\u041f\u043e\u043a\u0430 \u043d\u0435\u0442 \u043d\u0430\u0439\u0434\u0435\u043d\u043d\u044b\u0445 \u0443\u043b\u0438\u043a.",
                    19, 110.f, 150.f
                );
            }

            drawText(
                L"\u0412\u0441\u0435\u0433\u043e: " +
                std::to_wstring(countClues()) + L"/12",
                19, 100.f, 475.f
            );

            drawButton(35.f, 520.f, 180.f, 48.f,
                L"\u041d\u0430\u0437\u0430\u0434");
        }

        window.display();
    }

    return 0;
}

