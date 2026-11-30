#include "bohaterowie.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Wojownik::Wojownik():
    Postac("Wojownik", 250, 100, 15, 25, 0)
{
    dodajZloto(500);
}

Wojownik::Wojownik(string nazwa):
    Postac(nazwa, 250, 100, 15, 25, 0)
{
    dodajZloto(500);
}

void Wojownik::awansuj(){
    Postac::awansuj();
    maxHp = maxHp + 30;
    maxMana = maxMana + 10;
    sila = sila + 5;
    obrona = obrona + 5;
    wyleczDoPelna();
}

int Wojownik::wykonajAtak(){
    cout << getNazwa() << " uderza mieczem!\n";
    return sila;
}

Mag::Mag():
    Postac("Mag", 100, 250, 0, 10, 10),
    inteligencja(10)
{
    dodajZloto(500);
}

Mag::Mag(string nazwa):
    Postac(nazwa, 100, 250, 0, 10, 10),
    inteligencja(10)
{
    dodajZloto(500);
}

int Mag::getInteligencja() const{
    return inteligencja;
}

void Mag::dodajBonusy(const Przedmiot& p){
    Postac::dodajBonusy(p);
    inteligencja = inteligencja + p.getBonusInteligencja();
}

void Mag::odejmijBonusy(const Przedmiot& p){
    Postac::odejmijBonusy(p);
    inteligencja = inteligencja - p.getBonusInteligencja();
}

void Mag::awansuj(){
    Postac::awansuj();
    maxHp = maxHp + 10;
    maxMana = maxMana + 30;
    obrona = obrona + 2;
    zrecznosc = zrecznosc + 2;
    inteligencja = inteligencja + 5;
    wyleczDoPelna();
}

void Mag::pokazStatystyki() const{
    Postac::pokazStatystyki();
    cout << "Inteligencja: " << inteligencja << "\n";
}

int Mag::wykonajAtak(){
    int bazoweObrazenia = 20;
    int obrazenia = bazoweObrazenia * (1.0 + inteligencja / 100.0);
    cout << getNazwa() << " rzuca podstawowe zaklecie!\n";
    return obrazenia;
}

Lucznik::Lucznik():
    Postac("Lucznik", 100, 100, 10, 10, 25),
    kryt(25)
{
    dodajZloto(500);
}

Lucznik::Lucznik(string nazwa):
    Postac(nazwa, 100, 100, 10, 10, 25),
    kryt(25)
{
    dodajZloto(500);
}

int Lucznik::getKryt() const{
    return kryt;
}

void Lucznik::dodajBonusy(const Przedmiot& p){
    Postac::dodajBonusy(p);
    kryt = kryt + p.getBonusKryt();
}

void Lucznik::odejmijBonusy(const Przedmiot& p){
    Postac::odejmijBonusy(p);
    kryt = kryt - p.getBonusKryt();
}

void Lucznik::awansuj(){
    Postac::awansuj();
    maxHp = maxHp + 15;
    maxMana = maxMana + 15;
    sila = sila + 4;
    obrona = obrona + 2;
    zrecznosc = zrecznosc + 3;
    kryt = kryt + 2;
    wyleczDoPelna();
}

void Lucznik::pokazStatystyki() const{
    Postac::pokazStatystyki();
    cout << "Szansa na kryt: " << kryt << "%\n";
}

int Lucznik::wykonajAtak(){
    int los = (rand() % 100) + 1;

    if (los <= kryt){
        int obrazenia = sila * 2.5;
        cout << getNazwa() << " trafia KRYTYCZNIE!\n";
        return obrazenia;
    }
    else{
        cout << getNazwa() << " strzela z luku!\n";
        return sila;
    }
}