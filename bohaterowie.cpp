#include "Bohaterowie.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Wojownik::Wojownik():
    Postac("Wojownik", 250, 100, 15, 25, 0, 0)
{
    dodajZloto(500);
}

Wojownik::Wojownik(string nazwa):
    Postac(nazwa, 250, 100, 15, 25, 0, 0)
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
    nalozylOgluszenie = false;

    while (true){
        int wybor = 0;
        cout << "\nWybierz atak (Mana: " << mana << "/" << maxMana << "):\n";
        cout << "1. Pchniecie mieczem (0 many, 1x sila)\n";
        cout << "2. Spartanska Technika (40 many, 1.5x sila, 25% na ogluszenie)\n";
        cout << "3. Okrzyk Bitewny (50 many, leczy 15% max HP)\n";
        cout << "Wybor: ";
        cin >> wybor;

        if (wybor == 1){
            int obrazenia = sila;
            int losKryt = (rand() % 100) + 1;

            if (losKryt <= kryt){
                obrazenia = obrazenia * 2;
                cout << getNazwa() << " uzywa: Pchniecie mieczem - TRAFIENIE KRYTYCZNE!\n";
            }
            else{
                cout << getNazwa() << " uzywa: Pchniecie mieczem!\n";
            }
            return obrazenia;
        }
        else if (wybor == 2){
            if (zuzyjMane(40)){
                int obrazenia = sila * 1.5;
                int losKryt = (rand() % 100) + 1;

                if (losKryt <= kryt){
                    obrazenia = obrazenia * 2;
                    cout << getNazwa() << " uzywa: Spartanska Technika - TRAFIENIE KRYTYCZNE!\n";
                }
                else{
                    cout << getNazwa() << " uzywa: Spartanska Technika!\n";
                }

                int losOgluszenie = (rand() % 100) + 1;
                if (losOgluszenie <= 25){
                    nalozylOgluszenie = true;
                    cout << "Przeciwnik zostaje ogluszony!\n";
                }
                return obrazenia;
            }
            else{
                cout << "Za malo many! Wybierz inny ruch.\n";
            }
        }
        else if (wybor == 3){
            if (zuzyjMane(50)){
                int leczenie = maxHp * 0.15;
                setHp(hp + leczenie);
                cout << getNazwa() << " uzywa: Okrzyk Bitewny i leczy sie o " << leczenie << " HP!\n";
                return 0;
            }
            else{
                cout << "Za malo many! Wybierz inny ruch.\n";
            }
        }
        else{
            cout << "Niepoprawny wybor! Wpisz 1, 2 lub 3.\n";
        }
    }
}

Mag::Mag():
    Postac("Mag", 100, 250, 0, 10, 10, 0),
    inteligencja(10)
{
    dodajZloto(500);
}

Mag::Mag(string nazwa):
    Postac(nazwa, 100, 250, 0, 10, 10, 0),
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
    inteligencja = inteligencja + 10;
    wyleczDoPelna();
}

void Mag::pokazStatystyki() const{
    Postac::pokazStatystyki();
    cout << "Inteligencja: " << inteligencja << "\n";
}

int Mag::wykonajAtak(){
    nalozylOgluszenie = false;

    while (true){
        int wybor = 0;
        cout << "\nWybierz zaklecie (Mana: " << mana << "/" << maxMana << "):\n";
        cout << "1. Kula ognia (25 many, 1.2x inteligencja)\n";
        cout << "2. Boskie blogoslawienstwo (0 many, +15% many i +5% HP)\n";
        cout << "3. Soniczna blyskawica (75 many, 2x inteligencja, 25% na ogluszenie)\n";
        cout << "Wybor: ";
        cin >> wybor;

        if (wybor == 1){
            if (zuzyjMane(25)){
                int obrazenia = inteligencja * 1.2;
                int losKryt = (rand() % 100) + 1;

                if (losKryt <= kryt){
                    obrazenia = obrazenia * 2;
                    cout << getNazwa() << " rzuca: Kula ognia - TRAFIENIE KRYTYCZNE!\n";
                }
                else{
                    cout << getNazwa() << " rzuca: Kula ognia!\n";
                }
                return obrazenia;
            }
            else{
                cout << "Za malo many! Uzyj Boskiego blogoslawienstwa.\n";
            }
        }
        else if (wybor == 2){
            int odnowionaMana = maxMana * 0.15;
            int leczenie = maxHp * 0.05;
            setMana(mana + odnowionaMana);
            setHp(hp + leczenie);
            cout << getNazwa() << " uzywa: Boskie blogoslawienstwo (+" << odnowionaMana << " many, +" << leczenie << " HP)!\n";
            return 0;
        }
        else if (wybor == 3){
            if (zuzyjMane(75)){
                int obrazenia = inteligencja * 2;
                int losKryt = (rand() % 100) + 1;

                if (losKryt <= kryt){
                    obrazenia = obrazenia * 2;
                    cout << getNazwa() << " rzuca: Soniczna blyskawica - TRAFIENIE KRYTYCZNE!\n";
                }
                else{
                    cout << getNazwa() << " rzuca: Soniczna blyskawica!\n";
                }

                int losOgluszenie = (rand() % 100) + 1;
                if (losOgluszenie <= 25){
                    nalozylOgluszenie = true;
                    cout << "Przeciwnik zostaje ogluszony!\n";
                }
                return obrazenia;
            }
            else{
                cout << "Za malo many! Wybierz inny ruch.\n";
            }
        }
        else{
            cout << "Niepoprawny wybor! Wpisz 1, 2 lub 3.\n";
        }
    }
}

Lucznik::Lucznik():
    Postac("Lucznik", 100, 100, 10, 10, 25, 25),
    tymczasowaZrecznosc(0)
{
    dodajZloto(500);
}

Lucznik::Lucznik(string nazwa):
    Postac(nazwa, 100, 100, 10, 10, 25, 25),
    tymczasowaZrecznosc(0)
{
    dodajZloto(500);
}

void Lucznik::wyleczDoPelna(){
    Postac::wyleczDoPelna();
    zrecznosc = zrecznosc - tymczasowaZrecznosc;
    tymczasowaZrecznosc = 0;
}

void Lucznik::awansuj(){
    Postac::awansuj();
    maxHp = maxHp + 15;
    maxMana = maxMana + 15;
    sila = sila + 4;
    obrona = obrona + 2;
    zrecznosc = zrecznosc + 3;
    kryt = kryt + 3;
    wyleczDoPelna();
}

int Lucznik::wykonajAtak(){
    nalozylOgluszenie = false;

    while (true){
        int wybor = 0;
        cout << "\nWybierz atak (Mana: " << mana << "/" << maxMana << "):\n";
        cout << "1. Strzal z beltu (0 many, 1.3x sila + 0.2x zrecznosc)\n";
        cout << "2. Strzal w dziesiatke (50 many, 1.7x sila + 0.3x zrecznosc)\n";
        cout << "3. Skupienie Lowcy (50 many, leczy 20% max HP i +3% zrecznosci do konca walki)\n";
        cout << "Wybor: ";
        cin >> wybor;

        if (wybor == 1){
            int obrazenia = sila * 1.3 + zrecznosc * 0.2;
            int losKryt = (rand() % 100) + 1;

            if (losKryt <= kryt){
                obrazenia = obrazenia * 2.5;
                cout << getNazwa() << " uzywa: Strzal z beltu - TRAFIENIE KRYTYCZNE!\n";
            }
            else{
                cout << getNazwa() << " uzywa: Strzal z beltu!\n";
            }
            return obrazenia;
        }
        else if (wybor == 2){
            if (zuzyjMane(50)){
                int obrazenia = sila * 1.7 + zrecznosc * 0.3;
                int losKryt = (rand() % 100) + 1;

                if (losKryt <= kryt){
                    obrazenia = obrazenia * 2.5;
                    cout << getNazwa() << " uzywa: Strzal w dziesiatke - TRAFIENIE KRYTYCZNE!\n";
                }
                else{
                    cout << getNazwa() << " uzywa: Strzal w dziesiatke!\n";
                }
                return obrazenia;
            }
            else{
                cout << "Za malo many! Wybierz inny ruch.\n";
            }
        }
        else if (wybor == 3){
            if (zuzyjMane(50)){
                int leczenie = maxHp * 0.2;
                setHp(hp + leczenie);
                zrecznosc = zrecznosc + 3;
                tymczasowaZrecznosc = tymczasowaZrecznosc + 3;
                cout << getNazwa() << " uzywa: Skupienie Lowcy (+" << leczenie << " HP, +3% zrecznosci do konca walki)!\n";
                return 0;
            }
            else{
                cout << "Za malo many! Wybierz inny ruch.\n";
            }
        }
        else{
            cout << "Niepoprawny wybor! Wpisz 1, 2 lub 3.\n";
        }
    }
}