#ifndef BOSS_H
#define BOSS_H

#include "Postac.h"
#include <string>

class Boss : public Postac{
private:
    int nagrodaZloto;

public:
    Boss(std::string nazwa, int hp, int sila, int obrona, int zrecznosc, int nagrodaZloto);

    int getNagrodaZloto() const;
    void pokazStatystyki() const override;
};

class WynaturzonyLeonidas : public Boss{
public:
    WynaturzonyLeonidas();

    int wykonajAtak() override;
};

#endif