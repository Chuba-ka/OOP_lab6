#include "FightVisitor.h"

void FightVisitor::notify(const std::string &msg)
{
    for (Observer *obs : observers)
    {
        obs->onKill(msg);
    }
}

void FightVisitor::fight(NPC &a, NPC &b)
{
    if (a.distanceTo(&b) > range)
        return;

    bool a_kills_b = false;
    bool b_kills_a = false;

    if ((dynamic_cast<Knight *>(&a) && dynamic_cast<Elf *>(&b)) ||
        (dynamic_cast<Elf *>(&a) && dynamic_cast<Knight *>(&b)))
    {
        a_kills_b = b_kills_a = true;
    }

    if (dynamic_cast<Elf *>(&a) && dynamic_cast<Druid *>(&b))
    {
        a_kills_b = true;
    }
    if (dynamic_cast<Druid *>(&a) && dynamic_cast<Elf *>(&b))
    {
        b_kills_a = true;
    }

    if (dynamic_cast<Druid *>(&a) && dynamic_cast<Druid *>(&b))
    {
        a_kills_b = b_kills_a = true;
    }

    if (a_kills_b && b_kills_a)
    {
        notify(a.getName() + " и " + b.getName() + " убили друг друга!");
        dead.insert(&a);
        dead.insert(&b);
    }
    else if (a_kills_b)
    {
        notify(a.getName() + " убил " + b.getName() + "!");
        dead.insert(&b);
    }
    else if (b_kills_a)
    {
        notify(b.getName() + " убил " + a.getName() + "!");
        dead.insert(&a);
    }
}

void FightVisitor::performAllBattles(const std::vector<std::unique_ptr<NPC>> &npcs_list)
{
    for (size_t i = 0; i < npcs_list.size(); ++i)
    {
        NPC *a = npcs_list[i].get();
        if (dead.count(a))
            continue;

        for (size_t j = i + 1; j < npcs_list.size(); ++j)
        {
            NPC *b = npcs_list[j].get();
            if (dead.count(b))
                continue;

            fight(*a, *b);
        }
    }
}