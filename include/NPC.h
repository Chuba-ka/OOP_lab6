#pragma once
#include <string>
#include <cmath>

class FightVisitor;

class NPC
{
protected:
    std::string name;
    int x, y;

public:
    NPC(const std::string &n, int xx, int yy) : name(n), x(xx), y(yy) {}
    virtual ~NPC() = default;

    virtual std::string getType() const = 0;
    const std::string &getName() const { return name; }
    int getX() const { return x; }
    int getY() const { return y; }

    double distanceTo(const NPC *other) const
    {
        int dx = x - other->x;
        int dy = y - other->y;
        return std::sqrt(dx * dx + dy * dy);
    }

    virtual void accept(FightVisitor &visitor) = 0;
};

class Knight : public NPC
{
public:
    Knight(const std::string &n, int x, int y) : NPC(n, x, y) {}
    std::string getType() const override { return "Странствующий рыцарь"; }
    void accept(FightVisitor &v) override;
};

class Druid : public NPC
{
public:
    Druid(const std::string &n, int x, int y) : NPC(n, x, y) {}
    std::string getType() const override { return "Друид"; }
    void accept(FightVisitor &v) override;
};

class Elf : public NPC
{
public:
    Elf(const std::string &n, int x, int y) : NPC(n, x, y) {}
    std::string getType() const override { return "Эльф"; }
    void accept(FightVisitor &v) override;
};