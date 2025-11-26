// test/test_save_load.cpp
#include <gtest/gtest.h>
#include "DungeonEditor.h"
#include <filesystem>
#include <fstream>

TEST(SaveLoad, FullCycle)
{
    const std::string filename = "test_save.txt";

    // Удаляем файл, если он остался от прошлого запуска
    std::filesystem::remove(filename);

    {
        DungeonEditor editor;
        ASSERT_TRUE(editor.addNPC("Странствующий рыцарь", "Гавейн", 200, 200));
        ASSERT_TRUE(editor.addNPC("Эльф", "Тауриэль", 250, 250));
        editor.saveToFile(filename);
    }

    DungeonEditor editor2;
    editor2.loadFromFile(filename); // теперь точно загрузится 2

    testing::internal::CaptureStdout();
    editor2.printAll();
    std::string output = testing::internal::GetCapturedStdout();

    EXPECT_TRUE(output.find("Гавейн") != std::string::npos) << "Гавейн не найден!\nВывод:\n"
                                                            << output;
    EXPECT_TRUE(output.find("Тауриэль") != std::string::npos) << "Тауриэль не найден!\nВывод:\n"
                                                              << output;
    EXPECT_TRUE(output.find("Странствующий рыцарь") != std::string::npos || output.find("рыцарь") != std::string::npos);

    std::filesystem::remove(filename); // чистим за собой
}