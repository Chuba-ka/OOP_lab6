#pragma once

#include "NPC.h"
#include "Observer.h"
#include <memory>
#include <vector>
#include <set>

class FightVisitor
{
private:
    double range;
    std::set<NPC *> &dead;
    std::vector<Observer *> &observers;

    void notify(const std::string &msg);

    void fight(NPC &a, NPC &b);

public:
    FightVisitor(double r, std::set<NPC *> &d, std::vector<Observer *> &o)
        : range(r), dead(d), observers(o) {}

    virtual void visit(Knight &k) {}
    virtual void visit(Druid &d) {}
    virtual void visit(Elf &e) {}

    virtual ~FightVisitor() = default;

    void performAllBattles(const std::vector<std::unique_ptr<NPC>> &npcs);
};