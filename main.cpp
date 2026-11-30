#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <stdexcept>
#include "Postac.h"
#include "Bohaterowie.h"
#include "Sklep.h"
#include "boss.h"

using namespace std;

void przeprowadzWalke(Postac* gracz, Boss* boss){
    cout << "\n=== ROZPOCZYNA SIE WALKA ===\n";
    boss->pokazStatystyki();

    int tura = 1;

    while (gracz->czyZyje() && boss->czyZyje()){
        cout << "\n--- TURA " << tura << " ---\n";
        cout << gracz->getNazwa() << " - HP: " << gracz->getHp() << "/" << gracz->getMaxHp() << " | Mana: " << gracz->getMana() << "/" << gracz->getMaxMana() << "\n";
        cout << boss->getNazwa() << " - HP: " << boss->getHp() << "/" << boss->getMaxHp() << "\n";

        int obrazeniaGracza = gracz->wykonajAtak();
        if (obrazeniaGracza > 0){
            boss->otrzymajObrazenia(obrazeniaGracza);
        }

        if (boss->czyZyje() == false){
            break;
        }

        cout << "\n";
        if (gracz->czyNalozylOgluszenie()){
            cout << boss->getNazwa() << " jest ogluszony i traci swoja ture!\n";
            gracz->resetujOgluszenie();
        }
        else{
            int obrazeniaBossa = boss->wykonajAtak();
            if (obrazeniaBossa > 0){
                gracz->otrzymajObrazenia(obrazeniaBossa);
            }
            if (gracz->czyZyje() && boss->getObnizenieObronyCelu() > 0){
                gracz->obnizObroneTymczasowo(boss->getObnizenieObronyCelu());
                boss->resetujObnizenieObronyCelu();
            }
        }

        tura = tura + 1;
    }

    cout << "\n=== KONIEC WALKI ===\n";
    if (gracz->czyZyje()){
        int nagroda = boss->getNagrodaZloto();
        gracz->dodajZloto(nagroda);
        cout << "ZWYCIESTWO! Pokonales " << boss->getNazwa() << "!\n";
        cout << "Otrzymujesz " << nagroda << " zlota.\n";
    }
    else{
        cout << "PORAZKA! " << boss->getNazwa() << " okazal sie silniejszy. Na otarcie lez po drodze znalazles 30 monet.\n";
        gracz->dodajZloto(30);
        cout << "Wracasz do obozu, aby sie wzmocnic i sprobowac ponownie.\n";
    }

    gracz->wyleczDoPelna();
}

int main(){
    srand(time(0));

    string imie;
    int wybor = 0;

    cout << "Podaj imie bohatera (lub wcisnij Enter dla domyslnego): ";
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

    Sklep sklep;
    bool dziala = true;

    while (dziala){
        int akcja = 0;
        int poziom = gracz->getPoziom();
        int kosztAwansu = poziom * poziom * 100;

        cout << "\n=== MENU ===\n";
        cout << "1. Pokaz statystyki\n";
        cout << "2. Pokaz ekwipunek\n";
        cout << "3. Sklep (kup przedmiot)\n";
        cout << "4. Sprzedaj przedmiot\n";
        cout << "5. Awansuj poziom (koszt: " << kosztAwansu << " zlota)\n";
        cout << "6. Walcz z bossem\n";
        cout << "0. Wyjdz z gry\n";
        cout << "Wybor: ";
        cin >> akcja;

        cout << "\n";

        if (akcja == 1){
            gracz->pokazStatystyki();
        }
        else if (akcja == 2){
            gracz->pokazEkwipunek();
        }
        else if (akcja == 3){
            sklep.pokazOferte();
            cout << "Twoje zloto: " << gracz->getZloto() << "\n";
            cout << "Podaj numer przedmiotu do kupienia (0 aby wrocic): ";

            int numer = 0;
            cin >> numer;

            if (numer != 0){
                try{
                    sklep.kupPrzedmiot(gracz, numer);
                }
                catch (const exception& e){
                    cout << "Blad: " << e.what() << "\n";
                }
            }
        }
        else if (akcja == 4){
            gracz->pokazEkwipunek();
            cout << "Wpisz dokladna nazwe przedmiotu do sprzedazy: ";

            cin.ignore();
            string nazwaPrzedmiotu;
            getline(cin, nazwaPrzedmiotu);

            if (gracz->sprzedajPrzedmiot(nazwaPrzedmiotu) == false){
                cout << "Nie znaleziono takiego przedmiotu w ekwipunku!\n";
            }
        }
        else if (akcja == 5){
            if (gracz->wydajZloto(kosztAwansu)){
                gracz->awansuj();
                cout << "Awansowano na poziom " << gracz->getPoziom() << "!\n";
            }
            else{
                cout << "Za malo zlota!\n";
            }
        }
        else if (akcja == 6){
            cout << "Wybierz bossa:\n";
            cout << "1. Wynaturzony Leonidas\n";
            cout << "2. Edwardinio Gierek\n";
            cout << "0. Wroc\n";
            cout << "Wybor: ";

            int wyborBossa = 0;
            cin >> wyborBossa;

            Boss* boss = nullptr;

            if (wyborBossa == 1){
                boss = new WynaturzonyLeonidas();
            }
            else if (wyborBossa == 2){
                boss = new EdwardinioGierek();
            }
            else if (wyborBossa != 0){
                cout << "Nieznany boss!\n";
            }

            if (boss != nullptr){
                przeprowadzWalke(gracz, boss);
                delete boss;
            }
        }
        else if (akcja == 0){
            dziala = false;
        }
        else{
            cout << "Nieznana opcja!\n";
        }
    }

    delete gracz;

    return 0;
}