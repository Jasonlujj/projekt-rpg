#include "Przedmiot.h"

using namespace std;


Przedmiot::Przedmiot():
    nazwa(""),
    cena(0),
    bonusHp(0),
    bonusMana(0),
    bonusSila(0),
    bonusObrona(0),
    bonusZrecznosc(0),
    bonusInteligencja(0),
    bonusKryt(0)
{
}

Przedmiot::Przedmiot(string nazwa, int cena, int hp, int mana, int sila, int obrona, int zrecznosc, int inteligencja, int kryt):
    nazwa(nazwa),
    cena(cena),
    bonusHp(hp),
    bonusMana(mana),
    bonusSila(sila),
    bonusObrona(obrona),
    bonusZrecznosc(zrecznosc),
    bonusInteligencja(inteligencja),
    bonusKryt(kryt)
{
}

string Przedmiot::getNazwa() const{
    return nazwa;
}

int Przedmiot::getCena() const{
    return cena;
}

int Przedmiot::getBonusHp() const{
    return bonusHp;
}

int Przedmiot::getBonusMana() const{
    return bonusMana;
}

int Przedmiot::getBonusSila() const{
    return bonusSila;
}

int Przedmiot::getBonusObrona() const{
    return bonusObrona;
}

int Przedmiot::getBonusZrecznosc() const{
    return bonusZrecznosc;
}

int Przedmiot::getBonusInteligencja() const{
    return bonusInteligencja;
}

int Przedmiot::getBonusKryt() const{
    return bonusKryt;
}

bool Przedmiot::operator==(const Przedmiot& inny) const{
    if (nazwa == inny.nazwa){
        return true;
    }
    else{
        return false;
    }
}

ostream& operator<<(ostream& os, const Przedmiot& p){
    os << p.nazwa << " (" << p.cena << " zlota) |";

    if (p.bonusHp > 0){
        os << " +" << p.bonusHp << " HP";
    }
    if (p.bonusMana > 0){
        os << " +" << p.bonusMana << " Mana";
    }
    if (p.bonusSila > 0){
        os << " +" << p.bonusSila << " Sila";
    }
    if (p.bonusObrona > 0){
        os << " +" << p.bonusObrona << " Obrona";
    }
    if (p.bonusZrecznosc > 0){
        os << " +" << p.bonusZrecznosc << "% Zrecznosc";
    }
    if (p.bonusInteligencja > 0){
        os << " +" << p.bonusInteligencja << " Inteligencja";
    }
    if (p.bonusKryt > 0){
        os << " +" << p.bonusKryt << "% Kryt";
    }

    return os;
}