#include "boss.h"
#include <iostream>
#include <cstdlib>

using namespace std;

Boss::Boss(string nazwa, int hp, int sila, int obrona, int zrecznosc, int nagrodaZloto):
    Postac(nazwa, hp, 0, sila, obrona, zrecznosc, 0),
    nagrodaZloto(nagrodaZloto),
    obnizenieObronyCelu(0)
{
}

int Boss::getNagrodaZloto() const{
    return nagrodaZloto;
}

int Boss::getObnizenieObronyCelu() const{
    return obnizenieObronyCelu;
}

void Boss::resetujObnizenieObronyCelu(){
    obnizenieObronyCelu = 0;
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
    Boss("Wynaturzony Leonidas", 220, 20, 15, 5, 800)
{
}

int WynaturzonyLeonidas::wykonajAtak(){
    obnizenieObronyCelu = 0;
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

EdwardinioGierek::EdwardinioGierek():
    Boss("Edwardinio Gierek", 340, 25, 20, 10, 1200)
{
}

int EdwardinioGierek::wykonajAtak(){
    obnizenieObronyCelu = 0;
    int los = (rand() % 100) + 1;

    if (los <= 20){
        obnizenieObronyCelu = 5;
        cout << getNazwa() << " uzywa: Wielkie zadluzenie! (30 obrazen i -5 obrony)\n";
        return 30;
    }
    else if (los <= 30){
        int suma = 0;
        cout << getNazwa() << " wysyla: ZOMO! (";
        for (int i = 0; i < 5; i++){
            int cios = (rand() % 11) + 5;
            suma = suma + cios;
            cout << cios;
            if (i < 4){
                cout << " + ";
            }
        }
        cout << ")\n";
        return suma;
    }
    else if (los <= 60 && hp < maxHp){
        setHp(hp + 30);
        cout << getNazwa() << " krzyczy: POMOZECIE? Leczy sie o 30 HP!\n";
        return 0;
    }
    else{
        int obrazenia = (rand() % 11) + 10;
        cout << getNazwa() << " uzywa: Wiatr wielkich zmian!\n";
        return obrazenia;
    }
}