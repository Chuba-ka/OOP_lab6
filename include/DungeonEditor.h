#pragma once
#include "NPC.h"
#include "Factory.h"
#include "Observer.h"
#include <vector>
#include <memory>
#include <set>

class DungeonEditor
{
private:
    std::vector<Observer *> &getObservers() { return observers; }
    const std::vector<std::unique_ptr<NPC>> &getNPCs() const { return npcs; }

    std::vector<std::unique_ptr<NPC>> npcs;
    std::vector<Observer *> observers;
    NPCFactory factory;

    bool isNameUnique(const std::string &name) const;

    void notifyObservers(const std::string &msg);

public:
    ~DungeonEditor();

    void addObserver(Observer *obs);

    bool addNPC(const std::string &type, const std::string &name, int x, int y);

    void printAll() const;

    void saveToFile(const std::string &filename) const;
    void loadFromFile(const std::string &filename);

    void startBattle(double range);
};