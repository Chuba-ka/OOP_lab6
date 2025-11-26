#pragma once
#include <string>

class NPC
{
protected:
    std::string name;
    int x, y;

public:
    NPC(const std::string &name, int x, int y);
    virtual ~NPC() = default;

    const std::string &getName() const;
    int getX() const;
    int getY() const;
    virtual std::string getType() const = 0;

    double distanceTo(const NPC *other) const;

    virtual bool acceptKillFrom(const class Knight &) const = 0;
    virtual bool acceptKillFrom(const class Druid &) const = 0;
    virtual bool acceptKillFrom(const class Elf &) const = 0;

    bool isKilledBy(const NPC &attacker) const;
};

class Knight : public NPC
{
public:
    Knight(const std::string &name, int x, int y);
    std::string getType() const override;

    bool acceptKillFrom(const Knight &) const override;
    bool acceptKillFrom(const Druid &) const override;
    bool acceptKillFrom(const Elf &) const override;
};

class Druid : public NPC
{
public:
    Druid(const std::string &name, int x, int y);
    std::string getType() const override;

    bool acceptKillFrom(const Knight &) const override;
    bool acceptKillFrom(const Druid &) const override;
    bool acceptKillFrom(const Elf &) const override;
};

class Elf : public NPC
{
public:
    Elf(const std::string &name, int x, int y);
    std::string getType() const override;

    bool acceptKillFrom(const Knight &) const override;
    bool acceptKillFrom(const Druid &) const override;
    bool acceptKillFrom(const Elf &) const override;
};