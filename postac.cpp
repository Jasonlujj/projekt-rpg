#include "Postac.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Postac::Postac(string nazwa, int hp, int mana, int sila, int obrona, int zrecznosc):
    nazwa(nazwa),
    poziom(1),
    zloto(0),
    hp(hp),
    maxHp(hp),
    mana(mana),
    maxMana(mana),
    sila(sila),
    obrona(obrona),
    zrecznosc(zrecznosc)
{
}

Postac::~Postac(){
}

string Postac::getNazwa() const{
    return nazwa;
}

int Postac::getPoziom() const{
    return poziom;
}

int Postac::getZloto() const{
    return zloto;
}

int Postac::getHp() const{
    return hp;
}

int Postac::getMaxHp() const{
    return maxHp;
}

int Postac::getMana() const{
    return mana;
}

int Postac::getMaxMana() const{
    return maxMana;
}

int Postac::getSila() const{
    return sila;
}

int Postac::getObrona() const{
    return obrona;
}

int Postac::getZrecznosc() const{
    return zrecznosc;
}

void Postac::setHp(int noweHp){
    if (noweHp > maxHp){
        hp = maxHp;
    }
    else if (noweHp < 0){
        hp = 0;
    }
    else{
        hp = noweHp;
    }
}

void Postac::setMana(int nowaMana){
    if (nowaMana > maxMana){
        mana = maxMana;
    }
    else if (nowaMana < 0){
        mana = 0;
    }
    else{
        mana = nowaMana;
    }
}

void Postac::wyleczDoPelna(){
    hp = maxHp;
    mana = maxMana;
}

bool Postac::zuzyjMane(int koszt){
    if (koszt >= 0 && mana >= koszt){
        mana = mana - koszt;
        return true;
    }
    else{
        return false;
    }
}

void Postac::dodajZloto(int ilosc){
    if (ilosc > 0){
        zloto = zloto + ilosc;
    }
}

bool Postac::wydajZloto(int ilosc){
    if (ilosc > 0 && zloto >= ilosc){
        zloto = zloto - ilosc;
        return true;
    }
    else{
        return false;
    }
}

void Postac::otrzymajObrazenia(int obrazenia){
    int los = (rand() % 100) + 1;

    if (los <= zrecznosc){
        cout << nazwa << " unika ataku!\n";
        return;
    }

    double redukcja = obrona / (obrona + 100.0);
    int realneObrazenia = obrazenia * (1.0 - redukcja);

    if (realneObrazenia < 1){
        realneObrazenia = 1;
    }

    setHp(hp - realneObrazenia);
    cout << nazwa << " otrzymuje " << realneObrazenia << " obrazen.\n";
}

bool Postac::czyZyje() const{
    if (hp > 0){
        return true;
    }
    else{
        return false;
    }
}

void Postac::awansuj(){
    poziom = poziom + 1;
}

void Postac::pokazStatystyki() const{
    cout << "=== " << nazwa << " (Poziom " << poziom << ") ===\n";
    cout << "HP: " << hp << "/" << maxHp << "\n";
    cout << "Mana: " << mana << "/" << maxMana << "\n";
    cout << "Sila: " << sila << "\n";
    cout << "Obrona: " << obrona << "\n";
    cout << "Zrecznosc: " << zrecznosc << "%\n";
    cout << "Zloto: " << zloto << "\n";
}