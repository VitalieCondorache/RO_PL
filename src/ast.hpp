#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <vector>

struct Pozitie {
    std::size_t linie;
    std::size_t coloana;
};

struct Expresie {
    virtual ~Expresie() = default;
};

struct ExpresieNumar : Expresie {
    explicit ExpresieNumar(int valoare) : valoare(valoare) {}

    int valoare;
};

struct ExpresieVariabila : Expresie {
    ExpresieVariabila(std::string nume, Pozitie pozitie)
        : nume(std::move(nume)), pozitie(pozitie) {}

    std::string nume;
    Pozitie pozitie;
};

struct ExpresieBinara : Expresie {
    ExpresieBinara(
        char operatie,
        std::unique_ptr<Expresie> stanga,
        std::unique_ptr<Expresie> dreapta)
        : operatie(operatie),
          stanga(std::move(stanga)),
          dreapta(std::move(dreapta)) {}

    char operatie;
    std::unique_ptr<Expresie> stanga;
    std::unique_ptr<Expresie> dreapta;
};

struct ExpresieNecunoscuta : Expresie {};

struct Instructiune {
    virtual ~Instructiune() = default;
};

struct Declarare : Instructiune {
    Declarare(
        std::string nume,
        std::unique_ptr<Expresie> valoare,
        Pozitie pozitie)
        : nume(std::move(nume)),
          valoare(std::move(valoare)),
          pozitie(pozitie) {}

    std::string nume;
    std::unique_ptr<Expresie> valoare;
    Pozitie pozitie;
};

struct Atribuire : Instructiune {
    Atribuire(
        std::string nume,
        std::unique_ptr<Expresie> valoare,
        Pozitie pozitie)
        : nume(std::move(nume)),
          valoare(std::move(valoare)),
          pozitie(pozitie) {}

    std::string nume;
    std::unique_ptr<Expresie> valoare;
    Pozitie pozitie;
};

struct Afisare : Instructiune {
    Afisare(std::unique_ptr<Expresie> expresie, Pozitie pozitie)
        : expresie(std::move(expresie)), pozitie(pozitie) {}

    std::unique_ptr<Expresie> expresie;
    Pozitie pozitie;
};

struct Program {
    std::vector<std::unique_ptr<Instructiune>> instructiuni;
};
