#ifndef PRZEDMIOT_H
#define PRZEDMIOT_H

#include <string>
#include <iostream>

class Przedmiot{
private:
    std::string nazwa;
    int cena;
    int bonusHp;
    int bonusMana;
    int bonusSila;
    int bonusObrona;
    int bonusZrecznosc;
    int bonusInteligencja;
    int bonusKryt;

public:
    Przedmiot(std::string nazwa, int cena, int hp, int mana, int sila, int obrona, int zrecznosc, int inteligencja, int kryt);

    std::string getNazwa() const;
    int getCena() const;
    int getBonusHp() const;
    int getBonusMana() const;
    int getBonusSila() const;
    int getBonusObrona() const;
    int getBonusZrecznosc() const;
    int getBonusInteligencja() const;
    int getBonusKryt() const;
    Przedmiot();

    bool operator==(const Przedmiot& inny) const;
    friend std::ostream& operator<<(std::ostream& os, const Przedmiot& p);
};

#endif