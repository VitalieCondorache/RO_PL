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
    Real,
    Nimic,
    Necunoscut
};

struct TipValoare {
    TipData tip = TipData::Intreg;
    bool esteTablou = false;
    bool estePointer = false;
    std::string tipStructura;
    std::vector<TipValoare> argumenteSablon;
    std::size_t dimensiuniTablou = 1;

    bool operator==(const TipValoare& altul) const {
        return tip == altul.tip &&
               esteTablou == altul.esteTablou &&
               estePointer == altul.estePointer &&
               tipStructura == altul.tipStructura &&
               argumenteSablon == altul.argumenteSablon &&
               dimensiuniTablou == altul.dimensiuniTablou;
    }

    bool operator!=(const TipValoare& altul) const {
        return !(*this == altul);
    }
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

struct ExpresieLogica : Expresie {
    ExpresieLogica(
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

struct ExpresieNegare : Expresie {
    explicit ExpresieNegare(std::unique_ptr<Expresie> expresie)
        : expresie(std::move(expresie)) {}

    std::unique_ptr<Expresie> expresie;
};

struct ExpresieMinus : Expresie {
    explicit ExpresieMinus(std::unique_ptr<Expresie> expresie)
        : expresie(std::move(expresie)) {}

    std::unique_ptr<Expresie> expresie;
};

struct ExpresieConversie : Expresie {
    ExpresieConversie(
        TipData tinta,
        std::unique_ptr<Expresie> valoare,
        Pozitie pozitie)
        : tinta(tinta),
          valoare(std::move(valoare)),
          pozitie(pozitie) {}

    TipData tinta;
    std::unique_ptr<Expresie> valoare;
    Pozitie pozitie;
    mutable TipData sursaTip = TipData::Intreg;
};

struct ExpresieLista : Expresie {
    explicit ExpresieLista(
        std::vector<std::unique_ptr<Expresie>> elemente)
        : elemente(std::move(elemente)) {}

    std::vector<std::unique_ptr<Expresie>> elemente;
};

struct ExpresieIndexare : Expresie {
    ExpresieIndexare(
        std::unique_ptr<Expresie> baza,
        std::unique_ptr<Expresie> index)
        : baza(std::move(baza)), index(std::move(index)) {}

    std::unique_ptr<Expresie> baza;
    std::unique_ptr<Expresie> index;
};

struct ExpresieMembru : Expresie {
    ExpresieMembru(
        std::unique_ptr<Expresie> baza,
        std::string membru)
        : baza(std::move(baza)), membru(std::move(membru)) {}

    std::unique_ptr<Expresie> baza;
    std::string membru;
};

struct ExpresieAdresa : Expresie {
    explicit ExpresieAdresa(std::unique_ptr<Expresie> expresie)
        : expresie(std::move(expresie)) {}

    std::unique_ptr<Expresie> expresie;
};

struct ExpresieDereferentiere : Expresie {
    explicit ExpresieDereferentiere(
        std::unique_ptr<Expresie> expresie)
        : expresie(std::move(expresie)) {}

    std::unique_ptr<Expresie> expresie;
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
    std::vector<TipValoare> argumenteSablonExplicite;
    mutable std::vector<TipValoare> argumenteSablon;
};

struct ExpresieApelMetoda : Expresie {
    ExpresieApelMetoda(
        std::unique_ptr<Expresie> baza,
        std::string nume,
        std::vector<std::unique_ptr<Expresie>> argumente,
        Pozitie pozitie)
        : baza(std::move(baza)),
          nume(std::move(nume)),
          argumente(std::move(argumente)),
          pozitie(pozitie) {}

    std::unique_ptr<Expresie> baza;
    std::string nume;
    std::vector<std::unique_ptr<Expresie>> argumente;
    Pozitie pozitie;
    mutable bool tablou = false;
};

struct ExpresieNecunoscuta : Expresie {};

struct Instructiune {
    virtual ~Instructiune() = default;
};

struct Declarare : Instructiune {
    Declarare(
        TipValoare tip,
        std::string nume,
        std::unique_ptr<Expresie> valoare,
        Pozitie pozitie)
        : tip(tip),
          nume(std::move(nume)),
          valoare(std::move(valoare)),
          pozitie(pozitie) {}

    TipValoare tip;
    std::string nume;
    std::unique_ptr<Expresie> valoare;
    Pozitie pozitie;
};

struct Atribuire : Instructiune {
    Atribuire(
        std::unique_ptr<Expresie> destinatie,
        std::unique_ptr<Expresie> valoare,
        Pozitie pozitie)
        : destinatie(std::move(destinatie)),
          valoare(std::move(valoare)),
          pozitie(pozitie) {}

    std::unique_ptr<Expresie> destinatie;
    std::unique_ptr<Expresie> valoare;
    Pozitie pozitie;
};

struct Afisare : Instructiune {
    Afisare(std::unique_ptr<Expresie> expresie, Pozitie pozitie)
        : expresie(std::move(expresie)), pozitie(pozitie) {}

    std::unique_ptr<Expresie> expresie;
    Pozitie pozitie;
};

struct Citeste : Instructiune {
    Citeste(std::string nume, Pozitie pozitie)
        : nume(std::move(nume)),
          pozitie(pozitie) {}

    std::string nume;
    Pozitie pozitie;
    mutable bool esteText = false;
};

struct ApelFunctieInstr : Instructiune {
    ApelFunctieInstr(
        std::unique_ptr<Expresie> expresie,
        Pozitie pozitie)
        : expresie(std::move(expresie)),
          pozitie(pozitie) {}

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

struct Pentru : Instructiune {
    Pentru(
        std::unique_ptr<Instructiune> initializare,
        std::unique_ptr<Expresie> conditie,
        std::unique_ptr<Instructiune> pas,
        std::vector<std::unique_ptr<Instructiune>> corp,
        Pozitie pozitie)
        : initializare(std::move(initializare)),
          conditie(std::move(conditie)),
          pas(std::move(pas)),
          corp(std::move(corp)),
          pozitie(pozitie) {}

    std::unique_ptr<Instructiune> initializare;
    std::unique_ptr<Expresie> conditie;
    std::unique_ptr<Instructiune> pas;
    std::vector<std::unique_ptr<Instructiune>> corp;
    Pozitie pozitie;
};

struct PentruFiecare : Instructiune {
    PentruFiecare(
        std::string nume,
        std::unique_ptr<Expresie> colectie,
        std::vector<std::unique_ptr<Instructiune>> corp,
        Pozitie pozitie)
        : nume(std::move(nume)),
          colectie(std::move(colectie)),
          corp(std::move(corp)),
          pozitie(pozitie) {}

    std::string nume;
    std::unique_ptr<Expresie> colectie;
    std::vector<std::unique_ptr<Instructiune>> corp;
    Pozitie pozitie;
    mutable TipValoare tipElement;
};

struct Opreste : Instructiune {
    explicit Opreste(Pozitie pozitie) : pozitie(pozitie) {}

    Pozitie pozitie;
};

struct Continua : Instructiune {
    explicit Continua(Pozitie pozitie) : pozitie(pozitie) {}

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
        TipValoare tip,
        std::string nume,
        Pozitie pozitie)
        : tip(tip),
          nume(std::move(nume)),
          pozitie(pozitie) {}

    TipValoare tip;
    std::string nume;
    Pozitie pozitie;
};

struct Functie : Instructiune {
    Functie(
        std::string nume,
        TipValoare tipReturn,
        std::vector<Parametru> parametri,
        std::vector<std::unique_ptr<Instructiune>> corp,
        Pozitie pozitie)
        : nume(std::move(nume)),
          tipReturn(tipReturn),
          parametri(std::move(parametri)),
          corp(std::move(corp)),
          pozitie(pozitie) {}

    std::string nume;
    TipValoare tipReturn;
    std::vector<Parametru> parametri;
    std::vector<std::unique_ptr<Instructiune>> corp;
    Pozitie pozitie;
    std::vector<std::string> sabloane;
};

struct CampStructura {
    TipValoare tip;
    std::string nume;
    Pozitie pozitie;
};

struct Structura : Instructiune {
    Structura(
        std::string nume,
        std::string baza,
        Pozitie pozitieBaza,
        std::vector<CampStructura> campuri,
        std::vector<std::unique_ptr<Functie>> metode,
        Pozitie pozitie)
        : nume(std::move(nume)),
          baza(std::move(baza)),
          pozitieBaza(pozitieBaza),
          campuri(std::move(campuri)),
          metode(std::move(metode)),
          pozitie(pozitie) {}

    std::string nume;
    std::string baza;
    Pozitie pozitieBaza;
    std::vector<CampStructura> campuri;
    std::vector<std::unique_ptr<Functie>> metode;
    Pozitie pozitie;
    std::vector<std::string> sabloane;
};

struct Program {
    std::vector<std::unique_ptr<Structura>> structuri;
    std::vector<std::unique_ptr<Functie>> functii;
    std::vector<std::unique_ptr<Instructiune>> instructiuni;
};
