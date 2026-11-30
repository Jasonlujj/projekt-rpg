#include "Postac.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Postac::Postac(string nazwa, int hp, int mana, int sila, int obrona, int zrecznosc, int kryt):
    nazwa(nazwa),
    poziom(1),
    zloto(0),
    liczbaPrzedmiotow(0),
    hp(hp),
    maxHp(hp),
    mana(mana),
    maxMana(mana),
    sila(sila),
    obrona(obrona),
    zrecznosc(zrecznosc),
    kryt(kryt),
    nalozylOgluszenie(false),
    obnizonaObrona(0)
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

int Postac::getKryt() const{
    return kryt;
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
    obrona = obrona + obnizonaObrona;
    obnizonaObrona = 0;
}

void Postac::obnizObroneTymczasowo(int wartosc){
    int ileOdjac = wartosc;
    if (obrona - ileOdjac < 0){
        ileOdjac = obrona;
    }

    if (ileOdjac > 0){
        obrona = obrona - ileOdjac;
        obnizonaObrona = obnizonaObrona + ileOdjac;
        cout << getNazwa() << " traci " << ileOdjac << " obrony do konca walki! (Aktualna obrona: " << obrona << ")\n";
    }
    else{
        cout << "Obrona " << getNazwa() << " nie moze juz spasc nizej (0)!\n";
    }
}

bool Postac::czyNalozylOgluszenie() const{
    return nalozylOgluszenie;
}

void Postac::resetujOgluszenie(){
    nalozylOgluszenie = false;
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

void Postac::dodajBonusy(const Przedmiot& p){
    maxHp = maxHp + p.getBonusHp();
    hp = hp + p.getBonusHp();
    maxMana = maxMana + p.getBonusMana();
    mana = mana + p.getBonusMana();
    sila = sila + p.getBonusSila();
    obrona = obrona + p.getBonusObrona();
    zrecznosc = zrecznosc + p.getBonusZrecznosc();
    kryt = kryt + p.getBonusKryt();
}

void Postac::odejmijBonusy(const Przedmiot& p){
    maxHp = maxHp - p.getBonusHp();
    setHp(hp);
    maxMana = maxMana - p.getBonusMana();
    setMana(mana);
    sila = sila - p.getBonusSila();
    obrona = obrona - p.getBonusObrona();
    zrecznosc = zrecznosc - p.getBonusZrecznosc();
    kryt = kryt - p.getBonusKryt();
}

bool Postac::czyPelnyEkwipunek() const{
    if (liczbaPrzedmiotow >= 5){
        return true;
    }
    else{
        return false;
    }
}

bool Postac::czyPosiadaPrzedmiot(const Przedmiot& p) const{
    for (int i = 0; i < liczbaPrzedmiotow; i++){
        if (ekwipunek[i] == p){
            return true;
        }
    }
    return false;
}

bool Postac::dodajPrzedmiot(const Przedmiot& p){
    if (czyPelnyEkwipunek()){
        return false;
    }
    if (czyPosiadaPrzedmiot(p)){
        return false;
    }

    ekwipunek[liczbaPrzedmiotow] = p;
    liczbaPrzedmiotow = liczbaPrzedmiotow + 1;
    dodajBonusy(p);
    return true;
}

bool Postac::sprzedajPrzedmiot(string nazwaPrzedmiotu){
    for (int i = 0; i < liczbaPrzedmiotow; i++){
        if (ekwipunek[i].getNazwa() == nazwaPrzedmiotu){
            int zwrot = ekwipunek[i].getCena() * 0.3;
            dodajZloto(zwrot);
            odejmijBonusy(ekwipunek[i]);

            cout << "Sprzedano: " << ekwipunek[i].getNazwa() << " za " << zwrot << " zlota.\n";

            for (int j = i; j < liczbaPrzedmiotow - 1; j++){
                ekwipunek[j] = ekwipunek[j + 1];
            }

            liczbaPrzedmiotow = liczbaPrzedmiotow - 1;
            return true;
        }
    }
    return false;
}

void Postac::pokazEkwipunek() const{
    cout << "=== Ekwipunek (" << liczbaPrzedmiotow << "/5) ===\n";

    if (liczbaPrzedmiotow == 0){
        cout << "Ekwipunek jest pusty.\n";
        return;
    }

    for (int i = 0; i < liczbaPrzedmiotow; i++){
        cout << i + 1 << ". " << ekwipunek[i] << "\n";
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
    cout << "Szansa na kryt: " << kryt << "%\n";
    cout << "Zloto: " << zloto << "\n";
}