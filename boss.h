#ifndef BOSS_H
#define BOSS_H

#include "Postac.h"
#include <string>

class Boss : public Postac{
private:
    int nagrodaZloto;

protected:
    int obnizenieObronyCelu;

public:
    Boss(std::string nazwa, int hp, int sila, int obrona, int zrecznosc, int nagrodaZloto);

    int getNagrodaZloto() const;
    int getObnizenieObronyCelu() const;
    void resetujObnizenieObronyCelu();
    void pokazStatystyki() const override;
};

class WynaturzonyLeonidas : public Boss{
public:
    WynaturzonyLeonidas();

    int wykonajAtak() override;
};

class EdwardinioGierek : public Boss{
public:
    EdwardinioGierek();

    int wykonajAtak() override;
};

#endif