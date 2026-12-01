# Gra RPG (C++ / OOP)

Konsolowa, turowa gra RPG napisana w języku C++ z wykorzystaniem programowania obiektowego. Gracz wybiera bohatera jednej z trzech unikalnych klas, rozwija jego statystyki poprzez awanse i zakupy w sklepie, a następnie mierzy się w walce turowej z bossami.

## Główne funkcjonalności
* **System klas postaci:**
  * **Wojownik** – wysoka wytrzymałość i obrona, ataki skalujące się z siłą (*Pchnięcie mieczem*, *Spartańska Technika* z 25% szansą na ogłuszenie, *Okrzyk Bitewny* leczący 15% max HP).
  * **Mag** – duży zasób many i unikalna statystyka inteligencji (*Kula ognia*, *Boskie błogosławieństwo* odnawiające manę i HP, *Soniczna błyskawica* z 25% szansą na ogłuszenie).
  * **Łucznik** – wysoka zręczność (uniki) i bazowa szansa na trafienie krytyczne z mnożnikiem 2.5x (*Strzał z bełtu*, *Strzał w dziesiątkę*, *Skupienie Łowcy* nakładające kumulujący się bonus zręczności do końca walki).
* **Ekwipunek i Sklep:**
  * Sklep oferujący 8 unikalnych przedmiotów wpływających na statystyki postaci (HP, mana, siła, obrona, zręczność, inteligencja, szansa na trafienie krytyczne).
  * Ekwipunek o pojemności 5 slotów (stała tablica obiektów), automatyczne naliczanie i zdejmowanie bonusów przy zakupie oraz sprzedaży (zwrot 30% wartości przedmiotu).
* **System walki turowej i Bossowie:**
  * Nieliniowa redukcja obrażeń zależna od obrony, system uników, trafień krytycznych, ogłuszeń (utrata tury przeciwnika) oraz tymczasowego obniżania pancerza.
  * **Wynaturzony Leonidas** – potrafi wykonać 3-ciosowe *Wirujące ostrze* oraz uleczyć się *Spartańską furią*.
  * **Edwardinio Gierek** – obniża pancerz gracza do końca walki (*Wielkie zadłużenie*), atakuje serią 5 ciosów (*ZOMO*) oraz leczy się (*POMOŻECIE?*).
  * Automatyczna regeneracja HP, many i reset tymczasowych modyfikatorów po zakończeniu walki.

## Zastosowane mechanizmy programowania obiektowego
* **Enkapsulacja:** pola klas ukryte w sekcjach `private` i `protected`, bezpieczna modyfikacja przez gettery, settery (z walidacją zakresów HP/many) oraz metody domenowe.
* **Dziedziczenie wielopoziomowe:** `Postac` → `Wojownik` / `Mag` / `Lucznik` oraz `Postac` → `Boss` → `WynaturzonyLeonidas` / `EdwardinioGierek`.
* **Polimorfizm:** obsługa gracza i bossów przez wskaźniki na klasę bazową (`Postac*`, `Boss*`), metody wirtualne (`wykonajAtak()`, `awansuj()`, `pokazStatystyki()`, `wyleczDoPelna()`, `dodajBonusy()`, `odejmijBonusy()`) oraz wirtualny destruktor `~Postac()`.
* **Przeciążanie operatorów:** `operator==` (wyszukiwanie przedmiotu w ekwipunku przy sprzedaży) oraz `operator<<` (formatowanie i wyświetlanie opisów przedmiotów w sklepie i ekwipunku).
* **Obsługa wyjątków:** mechanizm `try / catch / throw` (`std::runtime_error`) w klasie `Sklep` do obsługi błędnego numeru przedmiotu, braku złota lub pełnego ekwipunku.

## Struktura projektu
* `postac.h`, `postac.cpp` – klasa bazowa `Postac` (statystyki, ekwipunek, redukcja obrażeń, stany walki).
* `bohaterowie.h`, `bohaterowie.cpp` – klasy `Wojownik`, `Mag`, `Lucznik`.
* `boss.h`, `boss.cpp` – klasa bazowa `Boss` oraz konkretni bossowie (`WynaturzonyLeonidas`, `EdwardinioGierek`).
* `przedmiot.h`, `przedmiot.cpp` – klasa `Przedmiot` oraz przeciążone operatory `==` i `<<`.
* `sklep.h`, `sklep.cpp` – klasa `Sklep` z ofertą i obsługą zakupów z wyjątkami.
* `main.cpp` – menu główne, pętla gry i uniwersalna funkcja `przeprowadzWalke()`.

## Instrukcja kompilacji i uruchomienia

Wymagany kompilator C++ obsługujący standard C++11 lub nowszy (np. `g++` / MinGW).

1. Sklonuj repozytorium i wejdź do folderu projektu:
   ```bash
   git clone <https://github.com/Jasonlujj/projekt-rpg.git>
   cd Gra_RPG
   ```
2. Skompiluj wszystkie pliki źródłowe:
   ```bash
   g++ *.cpp -o gra
   ```
3. Uruchom grę:
   * Windows (PowerShell / CMD):
     ```bash
     .\gra.exe
     ```

## Schemat klas UML

```mermaid
classDiagram
    class Postac {
        -string nazwa
        -int poziom
        -int zloto
        -Przedmiot ekwipunek[5]
        -int liczbaPrzedmiotow
        #int hp
        #int maxHp
        #int mana
        #int maxMana
        #int sila
        #int obrona
        #int zrecznosc
        #int kryt
        #bool nalozylOgluszenie
        #int obnizonaObrona
        #dodajBonusy(Przedmiot) void
        #odejmijBonusy(Przedmiot) void
        +~Postac()*
        +wykonajAtak()* int
        +otrzymajObrazenia(int) void
        +awansuj() void
        +wyleczDoPelna() void
        +pokazStatystyki() void
        +dodajPrzedmiot(Przedmiot) bool
        +sprzedajPrzedmiot(string) bool
        +obnizObroneTymczasowo(int) void
    }

    class Wojownik {
        +Wojownik()
        +Wojownik(string)
        +awansuj() void
        +wykonajAtak() int
    }

    class Mag {
        -int inteligencja
        #dodajBonusy(Przedmiot) void
        #odejmijBonusy(Przedmiot) void
        +Mag()
        +Mag(string)
        +getInteligencja() int
        +awansuj() void
        +pokazStatystyki() void
        +wykonajAtak() int
    }

    class Lucznik {
        -int tymczasowaZrecznosc
        +Lucznik()
        +Lucznik(string)
        +wyleczDoPelna() void
        +awansuj() void
        +wykonajAtak() int
    }

    class Boss {
        -int nagrodaZloto
        #int obnizenieObronyCelu
        +Boss(string, int, int, int, int, int)
        +getNagrodaZloto() int
        +getObnizenieObronyCelu() int
        +resetujObnizenieObronyCelu() void
        +pokazStatystyki() void
    }

    class WynaturzonyLeonidas {
        +WynaturzonyLeonidas()
        +wykonajAtak() int
    }

    class EdwardinioGierek {
        +EdwardinioGierek()
        +wykonajAtak() int
    }

    class Przedmiot {
        -string nazwa
        -int cena
        -int bonusHp
        -int bonusMana
        -int bonusSila
        -int bonusObrona
        -int bonusZrecznosc
        -int bonusInteligencja
        -int bonusKryt
        +Przedmiot()
        +Przedmiot(string, int, int, int, int, int, int, int, int)
        +operator==(Przedmiot) bool
        +operator_strumienia(ostream, Przedmiot) ostream
    }

    class Sklep {
        -Przedmiot oferta[8]
        +Sklep()
        +pokazOferte() void
        +kupPrzedmiot(Postac, int) void
    }

    Postac <|-- Wojownik
    Postac <|-- Mag
    Postac <|-- Lucznik
    Postac <|-- Boss
    Boss <|-- WynaturzonyLeonidas
    Boss <|-- EdwardinioGierek
    Postac *-- Przedmiot : ekwipunek 0..5
    Sklep *-- Przedmiot : oferta 8
    Sklep ..> Postac : sprzedaje
```