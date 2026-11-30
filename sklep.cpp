#include "Sklep.h"
#include <iostream>
#include <stdexcept>

using namespace std;

Sklep::Sklep():
    liczbaPrzedmiotow(8)
{
    oferta[0] = Przedmiot("Toskanski Topor", 250, 15, 0, 15, 5, 0, 0, 5);
    oferta[1] = Przedmiot("Wynaturzony Kostur Destrukcji", 250, 0, 75, 0, 0, 0, 15, 0);
    oferta[2] = Przedmiot("Plaszcz Negacji", 500, 10, 25, 0, 10, 10, 5, 0);
    oferta[3] = Przedmiot("Przekuty Luk Bloczkowy", 350, 0, 0, 15, 0, 10, 0, 15);
    oferta[4] = Przedmiot("Zweihander", 650, 10, 0, 35, 5, 0, 0, 10);
    oferta[5] = Przedmiot("Wiktorianski Helm Bojowy", 400, 25, 0, 5, 10, 0, 0, 0);
    oferta[6] = Przedmiot("Elficka Kamizelka", 500, 10, 10, 5, 5, 5, 0, 5);
    oferta[7] = Przedmiot("Kostur Przekletego Krola", 1000, 0, 100, 5, 0, 5, 30, 0);
}

void Sklep::pokazOferte() const{
    cout << "=== SKLEP ===\n";

    for (int i = 0; i < liczbaPrzedmiotow; i++){
        cout << i + 1 << ". " << oferta[i] << "\n";
    }
}

void Sklep::kupPrzedmiot(Postac* gracz, int numer){
    if (numer < 1 || numer > liczbaPrzedmiotow){
        throw runtime_error("Nie ma przedmiotu o takim numerze!");
    }

    Przedmiot wybrany = oferta[numer - 1];

    if (gracz->czyPelnyEkwipunek()){
        throw runtime_error("Masz pelny ekwipunek (5/5)!");
    }

    if (gracz->czyPosiadaPrzedmiot(wybrany)){
        throw runtime_error("Juz posiadasz ten przedmiot!");
    }

    if (gracz->wydajZloto(wybrany.getCena()) == false){
        throw runtime_error("Za malo zlota na ten przedmiot!");
    }

    gracz->dodajPrzedmiot(wybrany);
    cout << "Kupiono: " << wybrany.getNazwa() << "!\n";
}