#include "boss.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Boss::Boss(string nazwa, int hp, int sila, int obrona, int zrecznosc, int nagrodaZloto):
    Postac(nazwa, hp, 0, sila, obrona, zrecznosc, 0),
    nagrodaZloto(nagrodaZloto)
{
}

int Boss::getNagrodaZloto() const{
    return nagrodaZloto;
}

void Boss::pokazStatystyki() const{
    cout << "=== BOSS: " << getNazwa() << " ===\n";
    cout << "HP: " << hp << "/" << maxHp << "\n";
    cout << "Sila: " << sila << "\n";
    cout << "Obrona: " << obrona << "\n";
    cout << "Zrecznosc: " << zrecznosc << "%\n";
    cout << "Nagroda: " << nagrodaZloto << " zlota\n";
}

WynaturzonyLeonidas::WynaturzonyLeonidas():
    Boss("Wynaturzony Leonidas", 220, 20, 15, 5, 350)
{
}

int WynaturzonyLeonidas::wykonajAtak(){
    int los = (rand() % 100) + 1;

    if (los <= 25){
        int cios1 = (rand() % 16) + 15;
        int cios2 = (rand() % 16) + 15;
        int cios3 = (rand() % 16) + 15;
        int suma = cios1 + cios2 + cios3;

        cout << getNazwa() << " uzywa: Wirujace ostrze! (" << cios1 << " + " << cios2 << " + " << cios3 << ")\n";
        return suma;
    }
    else if (los <= 45 && hp < maxHp){
        int leczenie = maxHp * 0.1;
        setHp(hp + leczenie);

        cout << getNazwa() << " uzywa: Spartanska furia! Leczy sie o " << leczenie << " HP!\n";
        return 0;
    }
    else{
        int obrazenia = (rand() % 11) + 15;
        cout << getNazwa() << " uzywa: Pchniecie mieczem!\n";
        return obrazenia;
    }
}