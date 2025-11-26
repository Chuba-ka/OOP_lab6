#include "NPC.h"
#include <cmath>

NPC::NPC(const std::string &n, int x, int y) : name(n), x(x), y(y) {}

const std::string &NPC::getName() const { return name; }
int NPC::getX() const { return x; }
int NPC::getY() const { return y; }

double NPC::distanceTo(const NPC *other) const
{
    int dx = x - other->x;
    int dy = y - other->y;
    return std::sqrt(dx * dx + dy * dy);
}

bool NPC::isKilledBy(const NPC &attacker) const
{
    if (const Knight *k = dynamic_cast<const Knight *>(&attacker))
        return acceptKillFrom(*k);
    if (const Druid *d = dynamic_cast<const Druid *>(&attacker))
        return acceptKillFrom(*d);
    if (const Elf *e = dynamic_cast<const Elf *>(&attacker))
        return acceptKillFrom(*e);
    return false;
}

Knight::Knight(const std::string &n, int x, int y) : NPC(n, x, y) {}
std::string Knight::getType() const { return "Странствующий рыцарь"; }

bool Knight::acceptKillFrom(const Knight &) const { return false; }
bool Knight::acceptKillFrom(const Druid &) const { return false; }
bool Knight::acceptKillFrom(const Elf &) const { return true; }

Druid::Druid(const std::string &n, int x, int y) : NPC(n, x, y) {}
std::string Druid::getType() const { return "Друид"; }

bool Druid::acceptKillFrom(const Knight &) const { return false; }
bool Druid::acceptKillFrom(const Druid &) const { return true; }
bool Druid::acceptKillFrom(const Elf &) const { return true; }

Elf::Elf(const std::string &n, int x, int y) : NPC(n, x, y) {}
std::string Elf::getType() const { return "Эльф"; }

bool Elf::acceptKillFrom(const Knight &) const { return true; }
bool Elf::acceptKillFrom(const Druid &) const { return false; }
bool Elf::acceptKillFrom(const Elf &) const { return false; }