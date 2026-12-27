#include "parser.hpp"

#include <utility>

Parser::Parser(std::vector<Token> tokenuri)
    : tokenuri_(std::move(tokenuri)) {}

Program Parser::analizeaza() {
    Program program;

    if (!asteapta(TipToken::Incepe,
                  "se astepta cuvantul 'incepe' la inceputul programului")) {
        sincronizeaza();
    }

    while (!este(TipToken::Sfarsit) && !esteSfarsit()) {
        auto instructiune = parseazaInstructiune();
        if (instructiune != nullptr) {
            program.instructiuni.push_back(std::move(instructiune));
        }
    }

    if (!asteapta(TipToken::Sfarsit,
                  "se astepta cuvantul 'sfarsit' la sfarsitul programului")) {
        sincronizeaza();
    }

    return program;
}

const std::vector<EroareSintaxa>& Parser::erori() const {
    return erori_;
}

std::unique_ptr<Instructiune> Parser::parseazaInstructiune() {
    if (este(TipToken::Intreg)) {
        return parseazaDeclarare();
    }
    if (este(TipToken::Identificator)) {
        return parseazaAtribuire();
    }
    if (este(TipToken::Afiseaza)) {
        return parseazaAfisare();
    }
    if (este(TipToken::Daca)) {
        return parseazaDaca();
    }
    if (este(TipToken::Cat)) {
        return parseazaCatTimp();
    }

    adaugaEroare("se astepta o instructiune");
    avanseaza();
    sincronizeaza();
    return nullptr;
}

std::unique_ptr<Instructiune> Parser::parseazaDeclarare() {
    avanseaza();

    if (!este(TipToken::Identificator)) {
        adaugaEroare("se astepta un nume de variabila");
        sincronizeaza();
        return nullptr;
    }
    const Token& tokenNume = curent();
    const std::string nume = avanseaza().text;
    const Pozitie pozitieNume{
        tokenNume.linie, tokenNume.coloana};

    if (!asteapta(TipToken::Egal,
                  "se astepta '=' dupa numele variabilei")) {
        sincronizeaza();
        return nullptr;
    }

    auto valoare = parseazaExpresie();
    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Declarare>(
        nume, std::move(valoare), pozitieNume);
}

std::unique_ptr<Instructiune> Parser::parseazaAtribuire() {
    const Token& tokenNume = curent();
    const std::string nume = avanseaza().text;
    const Pozitie pozitieNume{
        tokenNume.linie, tokenNume.coloana};

    if (!asteapta(TipToken::Egal,
                  "se astepta '=' dupa numele variabilei")) {
        sincronizeaza();
        return nullptr;
    }

    auto valoare = parseazaExpresie();
    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Atribuire>(
        nume, std::move(valoare), pozitieNume);
}

std::unique_ptr<Instructiune> Parser::parseazaAfisare() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'afiseaza'")) {
        sincronizeaza();
        return nullptr;
    }

    auto expresie = parseazaExpresie();

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa expresie")) {
        sincronizeaza();
        return nullptr;
    }

    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Afisare>(std::move(expresie), pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaDaca() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'daca'")) {
        sincronizeaza();
        return nullptr;
    }

    auto conditie = parseazaExpresie();

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa conditie")) {
        sincronizeaza();
        return nullptr;
    }

    auto atunci = parseazaBloc();
    bool areAltFel = false;
    std::vector<std::unique_ptr<Instructiune>> altfel;

    if (este(TipToken::AltFel)) {
        areAltFel = true;
        avanseaza();
        altfel = parseazaBloc();
    }

    return std::make_unique<Daca>(
        std::move(conditie),
        std::move(atunci),
        std::move(altfel),
        areAltFel,
        pozitie);
}

std::vector<std::unique_ptr<Instructiune>> Parser::parseazaBloc() {
    std::vector<std::unique_ptr<Instructiune>> instructiuni;

    if (!asteapta(TipToken::AccoladaStanga,
                  "se astepta '{' pentru inceputul blocului")) {
        sincronizeaza();
        return instructiuni;
    }

    while (!este(TipToken::AccoladaDreapta) && !esteSfarsit()) {
        auto instructiune = parseazaInstructiune();
        if (instructiune != nullptr) {
            instructiuni.push_back(std::move(instructiune));
        }
    }

    if (!asteapta(TipToken::AccoladaDreapta,
                  "se astepta '}' pentru sfarsitul blocului")) {
        sincronizeaza();
    }

    return instructiuni;
}

std::unique_ptr<Instructiune> Parser::parseazaCatTimp() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!asteapta(TipToken::Timp,
                  "se astepta cuvantul 'timp' dupa 'cat'")) {
        sincronizeaza();
        return nullptr;
    }

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'cat timp'")) {
        sincronizeaza();
        return nullptr;
    }

    auto conditie = parseazaExpresie();

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa conditie")) {
        sincronizeaza();
        return nullptr;
    }

    auto corp = parseazaBloc();
    return std::make_unique<CatTimp>(
        std::move(conditie), std::move(corp), pozitie);
}

std::unique_ptr<Expresie> Parser::parseazaExpresie() {
    auto stanga = parseazaAritmetica();

    if (este(TipToken::EgalEgal) ||
        este(TipToken::Diferit) ||
        este(TipToken::MaiMic) ||
        este(TipToken::MaiMicSauEgal) ||
        este(TipToken::MaiMare) ||
        este(TipToken::MaiMareSauEgal)) {
        const std::string operatie = avanseaza().text;
        auto dreapta = parseazaAritmetica();
        return std::make_unique<ExpresieComparatie>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaAritmetica() {
    auto stanga = parseazaTermen();

    while (este(TipToken::Plus) || este(TipToken::Minus)) {
        const char operatie = avanseaza().text[0];
        auto dreapta = parseazaTermen();
        stanga = std::make_unique<ExpresieBinara>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaTermen() {
    auto stanga = parseazaFactor();

    while (este(TipToken::Inmultire) || este(TipToken::Impartire)) {
        const char operatie = avanseaza().text[0];
        auto dreapta = parseazaFactor();
        stanga = std::make_unique<ExpresieBinara>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaFactor() {
    if (este(TipToken::Numar)) {
        const int valoare = std::stoi(avanseaza().text);
        return std::make_unique<ExpresieNumar>(valoare);
    }

    if (este(TipToken::Identificator)) {
        const Token& token = curent();
        const Pozitie pozitie{token.linie, token.coloana};
        return std::make_unique<ExpresieVariabila>(
            avanseaza().text, pozitie);
    }

    if (este(TipToken::ParantezaStanga)) {
        avanseaza();
        auto expresie = parseazaExpresie();
        if (!asteapta(TipToken::ParantezaDreapta,
                      "se astepta ')' dupa expresie")) {
            sincronizeaza();
        }
        return expresie;
    }

    adaugaEroare("se astepta un numar, o variabila sau '('");
    sincronizeaza();
    return std::make_unique<ExpresieNecunoscuta>();
}

bool Parser::asteapta(TipToken tip, const std::string& mesaj) {
    if (este(tip)) {
        avanseaza();
        return true;
    }

    adaugaEroare(mesaj);
    return false;
}

bool Parser::este(TipToken tip) const {
    return curent().tip == tip;
}

bool Parser::esteSfarsit() const {
    return este(TipToken::SfarsitFisier);
}

const Token& Parser::curent() const {
    return tokenuri_[pozitie_];
}

const Token& Parser::avanseaza() {
    if (esteSfarsit()) {
        return curent();
    }

    ++pozitie_;
    return tokenuri_[pozitie_ - 1];
}

void Parser::adaugaEroare(const std::string& mesaj) {
    erori_.push_back(
        EroareSintaxa{mesaj, curent().linie, curent().coloana});
}

void Parser::sincronizeaza() {
    while (!esteSfarsit()) {
        if (curent().tip == TipToken::PunctSiVirgula) {
            avanseaza();
            return;
        }
        if (curent().tip == TipToken::Intreg ||
            curent().tip == TipToken::Identificator ||
            curent().tip == TipToken::Afiseaza ||
            curent().tip == TipToken::Daca ||
            curent().tip == TipToken::Cat ||
            curent().tip == TipToken::AltFel ||
            curent().tip == TipToken::AccoladaDreapta ||
            curent().tip == TipToken::Sfarsit) {
            return;
        }
        avanseaza();
    }
}
