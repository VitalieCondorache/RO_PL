#include "lexer.hpp"

#include <cctype>
#include <utility>

namespace {

bool esteInceputIdentificator(char caracter) {
    const unsigned char c = static_cast<unsigned char>(caracter);
    return std::isalpha(c) != 0 || caracter == '_';
}

bool esteContinutIdentificator(char caracter) {
    const unsigned char c = static_cast<unsigned char>(caracter);
    return std::isalnum(c) != 0 || caracter == '_';
}

TipToken tipCuvantCheie(const std::string& text) {
    if (text == "incepe") {
        return TipToken::Incepe;
    }
    if (text == "sfarsit") {
        return TipToken::Sfarsit;
    }
    if (text == "intreg") {
        return TipToken::Intreg;
    }
    if (text == "afiseaza") {
        return TipToken::Afiseaza;
    }
    if (text == "daca") {
        return TipToken::Daca;
    }
    if (text == "altfel") {
        return TipToken::AltFel;
    }
    if (text == "cat") {
        return TipToken::Cat;
    }
    if (text == "timp") {
        return TipToken::Timp;
    }
    if (text == "functie") {
        return TipToken::Functie;
    }
    if (text == "returneaza") {
        return TipToken::Returneaza;
    }
    return TipToken::Identificator;
}

} // namespace

Lexer::Lexer(std::string_view sursa) : sursa_(sursa) {}

std::vector<Token> Lexer::analizeaza() {
    while (!esteSfarsit()) {
        const char caracter = caracterCurent();

        if (std::isspace(static_cast<unsigned char>(caracter)) != 0) {
            avanseaza();
            continue;
        }

        if (esteInceputIdentificator(caracter)) {
            const std::size_t inceput = pozitie_;
            while (!esteSfarsit() &&
                   esteContinutIdentificator(caracterCurent())) {
                avanseaza();
            }
            const std::string text(
                sursa_.substr(inceput, pozitie_ - inceput));
            adaugaToken(tipCuvantCheie(text), std::move(text));
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(caracter)) != 0) {
            const std::size_t inceput = pozitie_;
            while (!esteSfarsit() &&
                   std::isdigit(static_cast<unsigned char>(
                       caracterCurent())) != 0) {
                avanseaza();
            }
            adaugaToken(
                TipToken::Numar,
                std::string(sursa_.substr(inceput, pozitie_ - inceput)));
            continue;
        }

        switch (caracter) {
            case '+':
                avanseaza();
                adaugaToken(TipToken::Plus, "+");
                break;
            case '-':
                avanseaza();
                adaugaToken(TipToken::Minus, "-");
                break;
            case '*':
                avanseaza();
                adaugaToken(TipToken::Inmultire, "*");
                break;
            case '/':
                avanseaza();
                adaugaToken(TipToken::Impartire, "/");
                break;
            case '=':
                if (caracterUrmat() == '=') {
                    avanseaza();
                    avanseaza();
                    adaugaToken(TipToken::EgalEgal, "==");
                } else {
                    avanseaza();
                    adaugaToken(TipToken::Egal, "=");
                }
                break;
            case '!':
                if (caracterUrmat() == '=') {
                    avanseaza();
                    avanseaza();
                    adaugaToken(TipToken::Diferit, "!=");
                } else {
                    adaugaEroare("se astepta '=' dupa '!'");
                    avanseaza();
                }
                break;
            case '<':
                if (caracterUrmat() == '=') {
                    avanseaza();
                    avanseaza();
                    adaugaToken(TipToken::MaiMicSauEgal, "<=");
                } else {
                    avanseaza();
                    adaugaToken(TipToken::MaiMic, "<");
                }
                break;
            case '>':
                if (caracterUrmat() == '=') {
                    avanseaza();
                    avanseaza();
                    adaugaToken(TipToken::MaiMareSauEgal, ">=");
                } else {
                    avanseaza();
                    adaugaToken(TipToken::MaiMare, ">");
                }
                break;
            case '(':
                avanseaza();
                adaugaToken(TipToken::ParantezaStanga, "(");
                break;
            case ')':
                avanseaza();
                adaugaToken(TipToken::ParantezaDreapta, ")");
                break;
            case '{':
                avanseaza();
                adaugaToken(TipToken::AccoladaStanga, "{");
                break;
            case '}':
                avanseaza();
                adaugaToken(TipToken::AccoladaDreapta, "}");
                break;
            case ';':
                avanseaza();
                adaugaToken(TipToken::PunctSiVirgula, ";");
                break;
            case ',':
                avanseaza();
                adaugaToken(TipToken::Virgula, ",");
                break;
            default:
                adaugaEroare("caracter necunoscut");
                avanseaza();
                break;
        }
    }

    adaugaToken(TipToken::SfarsitFisier, "");
    return tokenuri_; }

const std::vector<EroareLexical>& Lexer::erori() const {
    return erori_;
}

void Lexer::adaugaToken(TipToken tip, std::string text) {
    const std::size_t coloanaInceput = coloana_ - text.size();
    tokenuri_.push_back(
        Token{tip, std::move(text), linie_, coloanaInceput});
}

void Lexer::adaugaEroare(std::string mesaj) {
    erori_.push_back(EroareLexical{std::move(mesaj), linie_, coloana_});
}

bool Lexer::esteSfarsit() const {
    return pozitie_ >= sursa_.size();
}

char Lexer::caracterCurent() const {
    return sursa_[pozitie_];
}

char Lexer::caracterUrmat() const {
    if (pozitie_ + 1 >= sursa_.size()) {
        return '\0';
    }
    return sursa_[pozitie_ + 1];
}

void Lexer::avanseaza() {
    if (esteSfarsit()) {
        return;
    }

    const char caracter = caracterCurent();
    ++pozitie_;

    if (caracter == '\n') {
        ++linie_;
        coloana_ = 1;
    } else {
        ++coloana_;
    }
}
