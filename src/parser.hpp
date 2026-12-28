#pragma once

#include "ast.hpp"
#include "lexer.hpp"

#include <cstddef>
#include <optional>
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
    std::unique_ptr<Instructiune> parseazaFinalApel(
        std::unique_ptr<Expresie> expresie,
        Pozitie pozitie);
    std::optional<std::vector<TipValoare>> incearcaArgumenteSablon();
    std::unique_ptr<Instructiune> parseazaDeclarare();
    std::unique_ptr<Structura> parseazaStructura();
    void parseazaDeclaratieSablon(Program& program);
    std::unique_ptr<Instructiune> parseazaAtribuire();
    std::unique_ptr<Instructiune> parseazaAfisare();
    std::unique_ptr<Instructiune> parseazaCiteste();
    std::unique_ptr<Instructiune> parseazaDaca(
        bool permiteReturneaza = false);
    std::unique_ptr<Instructiune> parseazaCatTimp(
        bool permiteReturneaza = false);
    std::unique_ptr<Instructiune> parseazaPentru(
        bool permiteReturneaza = false);
    std::unique_ptr<Functie> parseazaFunctie();
    std::unique_ptr<Instructiune> parseazaReturneaza();
    std::vector<std::unique_ptr<Instructiune>> parseazaBloc(
        bool permiteReturneaza = false);
    std::unique_ptr<Expresie> parseazaExpresie();
    std::unique_ptr<Expresie> parseazaLogica();
    std::unique_ptr<Expresie> parseazaNegare();
    std::unique_ptr<Expresie> parseazaComparatie();
    std::unique_ptr<Expresie> parseazaAritmetica();
    std::unique_ptr<Expresie> parseazaTermen();
    std::unique_ptr<Expresie> parseazaFactor();
    std::unique_ptr<ExpresieApelFunctie> parseazaApelFunctie(
        std::string nume,
        Pozitie pozitie);
    std::vector<std::unique_ptr<Expresie>> parseazaArgumente();
    TipData parseazaTip();
    bool parseazaTipDeclarare(TipValoare& tip);
    std::unique_ptr<Expresie> parseazaLista(
        TipToken sfarsit);
    std::unique_ptr<Expresie> parseazaPostfix(
        std::unique_ptr<Expresie> expresie);
    std::unique_ptr<Expresie> parseazaConversie();
    bool esteTip() const;
    bool arataCaDeclarare() const;

    bool asteapta(TipToken tip, const std::string& mesaj);
    bool este(TipToken tip) const;
    bool esteSfarsit() const;
    const Token& curent() const;
    const Token& avanseaza();
    void adaugaEroare(const std::string& mesaj);
    void sincronizeaza();

    std::vector<Token> tokenuri_;
    std::size_t pozitie_ = 0;
    std::size_t adancimeBucla_ = 0;
    std::size_t adancimeExpresie_ = 0;
    std::size_t adancimeBloc_ = 0;
    std::vector<EroareSintaxa> erori_;
};
