#ifndef POSTAC_H
#define POSTAC_H

#include <string>
#include "Przedmiot.h"

class Postac{
private:
    std::string nazwa;
    int poziom;
    int zloto;
    Przedmiot ekwipunek[5];
    int liczbaPrzedmiotow;

protected:
    int hp;
    int maxHp;
    int mana;
    int maxMana;
    int sila;
    int obrona;
    int zrecznosc;
    bool nalozylOgluszenie;
    int kryt;
    int obnizonaObrona;

    virtual void dodajBonusy(const Przedmiot& p);
    virtual void odejmijBonusy(const Przedmiot& p);

public:
    Postac(std::string nazwa, int hp, int mana, int sila, int obrona, int zrecznosc, int kryt);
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
    int getKryt() const;

    void setHp(int noweHp);
    void setMana(int nowaMana);
    virtual void wyleczDoPelna();
    bool czyNalozylOgluszenie() const;
    void resetujOgluszenie();
    void obnizObroneTymczasowo(int wartosc);
    bool zuzyjMane(int koszt);
    void dodajZloto(int ilosc);
    bool wydajZloto(int ilosc);
    void otrzymajObrazenia(int obrazenia);
    bool czyZyje() const;

    bool czyPelnyEkwipunek() const;
    bool czyPosiadaPrzedmiot(const Przedmiot& p) const;
    bool dodajPrzedmiot(const Przedmiot& p);
    bool sprzedajPrzedmiot(std::string nazwaPrzedmiotu);
    void pokazEkwipunek() const;

    virtual void awansuj();
    virtual void pokazStatystyki() const;
    virtual int wykonajAtak() = 0;
};

#endif