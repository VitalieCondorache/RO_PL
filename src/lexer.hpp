#pragma once

#include <cstddef>
#include <string>
#include <string_view>
#include <vector>

enum class TipToken {
    Incepe,
    Sfarsit,
    Intreg,
    Text,
    Logic,
    Real,
    Afiseaza,
    Citeste,
    Daca,
    AltFel,
    Cat,
    Timp,
    Pentru,
    Fiecare,
    In,
    Functie,
    Returneaza,
    Opreste,
    Continua,
    Nimic,
    Identificator,
    Numar,
    NumarReal,
    TextLiteral,
    Adevarat,
    Fals,
    Si,
    Sau,
    Nu,
    Plus,
    Minus,
    Inmultire,
    Impartire,
    Modulo,
    Egal,
    EgalEgal,
    Diferit,
    MaiMic,
    MaiMicSauEgal,
    MaiMare,
    MaiMareSauEgal,
    ParantezaStanga,
    ParantezaDreapta,
    ParantezaPatrataStanga,
    ParantezaPatrataDreapta,
    AccoladaStanga,
    AccoladaDreapta,
    PunctSiVirgula,
    Virgula,
    Punct,
    Ampersand,
    Structura,
    Clasa,
    Mosteneste,
    Sablon,
    Importa,
    SfarsitFisier,
    Necunoscut
};

struct Token {
    TipToken tip;
    std::string text;
    std::size_t linie;
    std::size_t coloana;
};

struct EroareLexical {
    std::string mesaj;
    std::size_t linie;
    std::size_t coloana;
};

class Lexer {
    friend struct LexerTestAccess;

public:
    explicit Lexer(std::string_view sursa);

    std::vector<Token> analizeaza();
    const std::vector<EroareLexical>& erori() const;

private:
    void adaugaToken(TipToken tip, std::string text);
    void adaugaEroare(std::string mesaj);
    bool analizeazaText();
    bool analizeazaComentariu();
    bool esteSfarsit() const;
    char caracterCurent() const;
    char caracterUrmat() const;
    void avanseaza();

    std::string_view sursa_;
    std::size_t pozitie_ = 0;
    std::size_t linie_ = 1;
    std::size_t coloana_ = 1;
    std::vector<Token> tokenuri_;
    std::vector<EroareLexical> erori_;
};
