#ifndef POSTAC_H
#define POSTAC_H

#include <string>

class Postac
{
private:
    std::string nazwa;
    int poziom;
    int zloto;

protected:
    int hp;
    int maxHp;
    int mana;
    int maxMana;
    int sila;
    int obrona;
    int zrecznosc;

public:
    Postac(std::string nazwa, int hp, int mana, int sila, int obrona, int zrecznosc);
    virtual ~Postac();

    std::string getNazwa() const;
    int getPoziom() const;
    int getZloto() const;
    int getHp() const;
    int getMaxHp() const;
    int getMana() const;
    int getMaxMana() const;
    int getSila() const;
    int getObrona() const;
    int getZrecznosc() const;

    void setHp(int noweHp);
    void setMana(int nowaMana);
    void wyleczDoPelna();
    bool zuzyjMane(int koszt);
    void dodajZloto(int ilosc);
    bool wydajZloto(int ilosc);
    void otrzymajObrazenia(int obrazenia);
    bool czyZyje() const;

    virtual void awansuj();
    virtual void pokazStatystyki() const;
    virtual int wykonajAtak() = 0;
};

#endif