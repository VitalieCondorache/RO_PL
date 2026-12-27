#pragma once

#include "ast.hpp"
#include "lexer.hpp"

#include <cstddef>
#include <string>
#include <vector>

struct EroareSintaxa {
    std::string mesaj;
    std::size_t linie;
    std::size_t coloana;
};

class Parser {
    friend struct ParserTestAccess;

public:
    explicit Parser(std::vector<Token> tokenuri);

    Program analizeaza();
    const std::vector<EroareSintaxa>& erori() const;

private:
    std::unique_ptr<Instructiune> parseazaInstructiune(
        bool permiteReturneaza = false);
    std::unique_ptr<Instructiune> parseazaDeclarare();
    std::unique_ptr<Instructiune> parseazaAtribuire();
    std::unique_ptr<Instructiune> parseazaAfisare();
    std::unique_ptr<Instructiune> parseazaDaca(
        bool permiteReturneaza = false);
    std::unique_ptr<Instructiune> parseazaCatTimp(
        bool permiteReturneaza = false);
    std::unique_ptr<Functie> parseazaFunctie();
    std::unique_ptr<Instructiune> parseazaReturneaza();
    std::vector<std::unique_ptr<Instructiune>> parseazaBloc(
        bool permiteReturneaza = false);
    std::unique_ptr<Expresie> parseazaExpresie();
    std::unique_ptr<Expresie> parseazaAritmetica();
    std::unique_ptr<Expresie> parseazaTermen();
    std::unique_ptr<Expresie> parseazaFactor();
    std::unique_ptr<Expresie> parseazaApelFunctie(
        std::string nume,
        Pozitie pozitie);
    TipData parseazaTip();
    bool esteTip() const;

    bool asteapta(TipToken tip, const std::string& mesaj);
    bool este(TipToken tip) const;
    bool esteSfarsit() const;
    const Token& curent() const;
    const Token& avanseaza();
    void adaugaEroare(const std::string& mesaj);
    void sincronizeaza();

    std::vector<Token> tokenuri_;
    std::size_t pozitie_ = 0;
    std::vector<EroareSintaxa> erori_;
};
