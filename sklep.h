#ifndef SKLEP_H
#define SKLEP_H

#include "Przedmiot.h"
#include "Postac.h"

class Sklep{
private:
    Przedmiot oferta[8];
    int liczbaPrzedmiotow;

public:
    Sklep();

    void pokazOferte() const;
    void kupPrzedmiot(Postac* gracz, int numer);
};

#endif