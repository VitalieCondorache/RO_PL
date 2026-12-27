#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

struct Pozitie {
    std::size_t linie;
    std::size_t coloana;
};

enum class TipData {
    Intreg,
    Text,
    Logic,
    Real
};

struct Expresie {
    virtual ~Expresie() = default;
};

struct ExpresieNumar : Expresie {
    explicit ExpresieNumar(int valoare) : valoare(valoare) {}

    int valoare;
};

struct ExpresieNumarReal : Expresie {
    ExpresieNumarReal(double valoare, std::string text)
        : valoare(valoare), text(std::move(text)) {}

    double valoare;
    std::string text;
};

struct ExpresieText : Expresie {
    explicit ExpresieText(std::string valoare)
        : valoare(std::move(valoare)) {}

    std::string valoare;
};

struct ExpresieLogic : Expresie {
    explicit ExpresieLogic(bool valoare) : valoare(valoare) {}

    bool valoare;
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

struct ExpresieComparatie : Expresie {
    ExpresieComparatie(
        std::string operatie,
        std::unique_ptr<Expresie> stanga,
        std::unique_ptr<Expresie> dreapta)
        : operatie(std::move(operatie)),
          stanga(std::move(stanga)),
          dreapta(std::move(dreapta)) {}

    std::string operatie;
    std::unique_ptr<Expresie> stanga;
    std::unique_ptr<Expresie> dreapta;
};

struct ExpresieApelFunctie : Expresie {
    ExpresieApelFunctie(
        std::string nume,
        std::vector<std::unique_ptr<Expresie>> argumente,
        Pozitie pozitie)
        : nume(std::move(nume)),
          argumente(std::move(argumente)),
          pozitie(pozitie) {}

    std::string nume;
    std::vector<std::unique_ptr<Expresie>> argumente;
    Pozitie pozitie;
};

struct ExpresieNecunoscuta : Expresie {};

struct Instructiune {
    virtual ~Instructiune() = default;
};

struct Declarare : Instructiune {
    Declarare(
        TipData tip,
        std::string nume,
        std::unique_ptr<Expresie> valoare,
        Pozitie pozitie)
        : tip(tip),
          nume(std::move(nume)),
          valoare(std::move(valoare)),
          pozitie(pozitie) {}

    TipData tip;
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

struct Daca : Instructiune {
    Daca(
        std::unique_ptr<Expresie> conditie,
        std::vector<std::unique_ptr<Instructiune>> atunci,
        std::vector<std::unique_ptr<Instructiune>> altfel,
        bool areAltFel,
        Pozitie pozitie)
        : conditie(std::move(conditie)),
          atunci(std::move(atunci)),
          altfel(std::move(altfel)),
          areAltFel(areAltFel),
          pozitie(pozitie) {}

    std::unique_ptr<Expresie> conditie;
    std::vector<std::unique_ptr<Instructiune>> atunci;
    std::vector<std::unique_ptr<Instructiune>> altfel;
    bool areAltFel;
    Pozitie pozitie;
};

struct CatTimp : Instructiune {
    CatTimp(
        std::unique_ptr<Expresie> conditie,
        std::vector<std::unique_ptr<Instructiune>> corp,
        Pozitie pozitie)
        : conditie(std::move(conditie)),
          corp(std::move(corp)),
          pozitie(pozitie) {}

    std::unique_ptr<Expresie> conditie;
    std::vector<std::unique_ptr<Instructiune>> corp;
    Pozitie pozitie;
};

struct Returneaza : Instructiune {
    Returneaza(std::unique_ptr<Expresie> expresie, Pozitie pozitie)
        : expresie(std::move(expresie)), pozitie(pozitie) {}

    std::unique_ptr<Expresie> expresie;
    Pozitie pozitie;
};

struct Parametru {
    Parametru(
        TipData tip,
        std::string nume,
        Pozitie pozitie)
        : tip(tip),
          nume(std::move(nume)),
          pozitie(pozitie) {}

    TipData tip;
    std::string nume;
    Pozitie pozitie;
};

struct Functie : Instructiune {
    Functie(
        std::string nume,
        TipData tipReturn,
        std::vector<Parametru> parametri,
        std::vector<std::unique_ptr<Instructiune>> corp,
        Pozitie pozitie)
        : nume(std::move(nume)),
          tipReturn(tipReturn),
          parametri(std::move(parametri)),
          corp(std::move(corp)),
          pozitie(pozitie) {}

    std::string nume;
    TipData tipReturn;
    std::vector<Parametru> parametri;
    std::vector<std::unique_ptr<Instructiune>> corp;
    Pozitie pozitie;
};

struct Program {
    std::vector<std::unique_ptr<Functie>> functii;
    std::vector<std::unique_ptr<Instructiune>> instructiuni;
};
