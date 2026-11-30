#ifndef BOHATEROWIE_H
#define BOHATEROWIE_H

#include "Postac.h"
#include <string>

class Wojownik : public Postac{
public:
    Wojownik();
    Wojownik(std::string nazwa);

    void awansuj() override;
    int wykonajAtak() override;
};

class Mag : public Postac{
private:
    int inteligencja;

protected:
    void dodajBonusy(const Przedmiot& p) override;
    void odejmijBonusy(const Przedmiot& p) override;

public:
    Mag();
    Mag(std::string nazwa);

    int getInteligencja() const;

    void awansuj() override;
    void pokazStatystyki() const override;
    int wykonajAtak() override;
};

class Lucznik : public Postac{
private:
    int kryt;

protected:
    void dodajBonusy(const Przedmiot& p) override;
    void odejmijBonusy(const Przedmiot& p) override;

public:
    Lucznik();
    Lucznik(std::string nazwa);

    int getKryt() const;

    void awansuj() override;
    void pokazStatystyki() const override;
    int wykonajAtak() override;
};

#endif