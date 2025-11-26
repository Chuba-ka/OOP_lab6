#include "DungeonEditor.h"
#include "Observer.h"
#include <iostream>

int main()
{
    DungeonEditor editor;

    ConsoleObserver console;
    FileObserver fileLog;

    editor.addObserver(&console);
    editor.addObserver(&fileLog);

    editor.addNPC("Странствующий рыцарь", "Артур", 100, 100);
    editor.addNPC("Эльф", "Леголас", 105, 105);
    editor.addNPC("Друид", "Мерлин", 110, 110);
    editor.addNPC("Друид", "Радагост", 108, 108);

    editor.printAll();

    std::cout << "\n=== НАЧИНАЕТСЯ БИТВА (дистанция 20 м) ===\n";
    editor.startBattle(20.0);

    std::cout << "\n=== Выжившие ===\n";
    editor.printAll();

    editor.saveToFile("dungeon_save.txt");

    return 0;
}