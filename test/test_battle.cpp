#include <gtest/gtest.h> // ЭТА СТРОКА ОБЯЗАТЕЛЬНА!
#include "DungeonEditor.h"
#include "Observer.h"

// Вспомогательный наблюдатель
class TestObserver : public Observer
{
public:
    std::vector<std::string> messages;
    void onKill(const std::string &msg) override
    {
        messages.push_back(msg);
    }
};

TEST(Battle, KnightAndElfMutualKill)
{
    DungeonEditor editor;
    TestObserver obs;
    editor.addObserver(&obs);

    ASSERT_TRUE(editor.addNPC("Странствующий рыцарь", "Артур", 100, 100));
    ASSERT_TRUE(editor.addNPC("Эльф", "Леголас", 102, 102));

    editor.startBattle(10.0);

    testing::internal::CaptureStdout();
    editor.printAll();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("(пусто)") != std::string::npos)
        << "После боя список должен быть пустым! Вывод:\n"
        << output;

    bool hasKill = false;
    for (const auto &msg : obs.messages)
    {
        if (msg.find("Артур") != std::string::npos && msg.find("Леголас") != std::string::npos)
        {
            hasKill = true;
        }
    }
    EXPECT_TRUE(hasKill) << "Не было сообщения о взаимном убийстве!";
}

TEST(Battle, FarNPCsDoNotFight)
{
    DungeonEditor editor;

    editor.addNPC("Друид", "Мерлин", 0, 0);
    editor.addNPC("Друид", "Радагост", 400, 400);

    editor.startBattle(10.0);

    testing::internal::CaptureStdout();
    editor.printAll();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Мерлин") != std::string::npos);
    EXPECT_TRUE(output.find("Радагост") != std::string::npos);
}