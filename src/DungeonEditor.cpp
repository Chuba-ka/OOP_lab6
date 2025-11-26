#include "DungeonEditor.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

bool DungeonEditor::isNameUnique(const std::string &name) const
{
    return std::none_of(npcs.begin(), npcs.end(),
                        [&name](const auto &npc)
                        { return npc->getName() == name; });
}

void DungeonEditor::notifyObservers(const std::string &msg)
{
    for (auto *obs : observers)
    {
        obs->onKill(msg);
    }
}

DungeonEditor::~DungeonEditor() = default;

void DungeonEditor::addObserver(Observer *obs)
{
    observers.push_back(obs);
}

bool DungeonEditor::addNPC(const std::string &type, const std::string &name, int x, int y)
{
    if (x < 0 || x > 500 || y < 0 || y > 500)
    {
        std::cout << "Координаты вне допустимого диапазона!\n";
        return false;
    }
    if (!isNameUnique(name))
    {
        std::cout << "Имя уже занято!\n";
        return false;
    }

    auto npc = factory.create(type, name, x, y);
    if (!npc)
    {
        std::cout << "Неизвестный тип NPC: " << type << "\n";
        return false;
    }

    npcs.push_back(std::move(npc));
    return true;
}

void DungeonEditor::printAll() const
{
    std::cout << "=== Список NPC ===\n";
    if (npcs.empty())
    {
        std::cout << "(пусто)\n";
    }
    else
    {
        for (const auto &npc : npcs)
        {
            std::cout << npc->getType() << " | " << npc->getName()
                      << " | (" << npc->getX() << ", " << npc->getY() << ")\n";
        }
    }
    std::cout << "==================\n";
}

void DungeonEditor::saveToFile(const std::string &filename) const
{
    std::ofstream f(filename);
    if (!f)
    {
        std::cout << "Ошибка записи файла: " << filename << "\n";
        return;
    }
    for (const auto &npc : npcs)
    {
        f << '"' << npc->getType() << "\" "
          << npc->getName() << " "
          << npc->getX() << " "
          << npc->getY() << '\n';
    }
    std::cout << "Сохранено в " << filename << "\n";
}

void DungeonEditor::loadFromFile(const std::string &filename)
{
    std::ifstream f(filename);
    if (!f)
    {
        std::cout << "Файл не найден: " << filename << "\n";
        return;
    }

    npcs.clear();
    std::string line;
    int count = 0;

    while (std::getline(f, line))
    {
        if (line.empty())
            continue;

        // Находим первую и последнюю кавычку
        size_t start = line.find('"');
        size_t end = line.find('"', start + 1);
        if (start == std::string::npos || end == std::string::npos)
            continue;

        std::string type = line.substr(start + 1, end - start - 1);
        std::istringstream rest(line.substr(end + 1)); // всё после закрывающей кавычки

        std::string name;
        int x, y;
        if (rest >> name >> x >> y)
        {
            if (addNPC(type, name, x, y))
            {
                count++;
            }
        }
    }

    std::cout << "Загружено " << count << " NPC из " << filename << "\n";
}

void DungeonEditor::startBattle(double range)
{
    std::set<NPC *> survivors;
    std::set<NPC *> dead;

    for (auto &npc : npcs)
    {
        survivors.insert(npc.get());
    }

    for (auto it1 = survivors.begin(); it1 != survivors.end(); ++it1)
    {
        NPC *a = *it1;
        if (dead.count(a))
            continue;

        for (auto it2 = std::next(it1); it2 != survivors.end(); ++it2)
        {
            NPC *b = *it2;
            if (dead.count(b))
                continue;

            if (a->distanceTo(b) <= range)
            {
                bool a_kills_b = b->isKilledBy(*a);
                bool b_kills_a = a->isKilledBy(*b);

                if (a_kills_b && b_kills_a)
                {
                    std::string msg = a->getName() + " и " + b->getName() + " убили друг друга!";
                    notifyObservers(msg);
                    dead.insert(a);
                    dead.insert(b);
                }
                else if (a_kills_b)
                {
                    std::string msg = a->getName() + " убил " + b->getName() + "!";
                    notifyObservers(msg);
                    dead.insert(b);
                }
                else if (b_kills_a)
                {
                    std::string msg = b->getName() + " убил " + a->getName() + "!";
                    notifyObservers(msg);
                    dead.insert(a);
                }
            }
        }
    }

    npcs.erase(
        std::remove_if(npcs.begin(), npcs.end(),
                       [&dead](const auto &ptr)
                       { return dead.count(ptr.get()); }),
        npcs.end());
}