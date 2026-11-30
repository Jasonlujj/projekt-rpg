#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include "Postac.h"
#include "Bohaterowie.h"

using namespace std;

int main(){
    srand(time(0));

    string imie;
    int wybor = 0;

    cout << "Podaj imie swojego bohatera :) : ";
    getline(cin, imie);

    cout << "\nWybierz klase:\n";
    cout << "1. Wojownik (HP: 250, Mana: 100, Obrona: 25, Sila: 15, Zrecznosc: 0%)\n";
    cout << "2. Mag      (HP: 100, Mana: 250, Obrona: 10, Sila: 0,  Zrecznosc: 10%, Inteligencja: 10)\n";
    cout << "3. Lucznik  (HP: 100, Mana: 100, Obrona: 10, Sila: 10, Zrecznosc: 25%, Kryt: 25%)\n";
    cout << "Wybor: ";
    cin >> wybor;

    Postac* gracz = nullptr;

    if (wybor == 1){
        if (imie == ""){
            gracz = new Wojownik();
        }
        else{
            gracz = new Wojownik(imie);
        }
    }
    else if (wybor == 2){
        if (imie == ""){
            gracz = new Mag();
        }
        else{
            gracz = new Mag(imie);
        }
    }
    else{
        if (imie == ""){
            gracz = new Lucznik();
        }
        else{
            gracz = new Lucznik(imie);
        }
    }

    cout << "\nPostac zostala utworzona!\n";
    gracz->pokazStatystyki();

    int kosztAwansu = gracz->getPoziom() * 100;
    cout << "\nTest awansu (koszt: " << kosztAwansu << " zlota)...\n";

    if (gracz->wydajZloto(kosztAwansu)){
        gracz->awansuj();
        cout << "Awansowano na wyzszy poziom!\n";
        gracz->pokazStatystyki();
    }
    else{
        cout << "Za malo zlota!\n";
    }

    cout << "\nTest ataku:\n";
    int obrazenia = gracz->wykonajAtak();
    cout << "Zadane obrazenia: " << obrazenia << "\n";

    delete gracz;

    return 0;
}