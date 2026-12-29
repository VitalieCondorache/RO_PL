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

bool esteCuvantCppRezervat(const std::string& text) {
    static const char* const cuvinte[] = {
        "alignas", "alignof", "and", "and_eq", "asm", "auto",
        "bitand", "bitor", "bool", "break", "case", "catch", "char",
        "char8_t", "char16_t", "char32_t", "class", "compl", "concept",
        "const", "consteval", "constexpr", "constinit", "const_cast",
        "continue", "co_await", "co_return", "co_yield", "decltype",
        "default", "delete", "do", "double", "dynamic_cast", "else",
        "enum", "explicit", "export", "extern", "false", "float", "for",
        "friend", "goto", "if", "inline", "int", "long", "mutable",
        "namespace", "new", "noexcept", "not", "not_eq", "nullptr",
        "operator", "or", "or_eq", "private", "protected", "public",
        "register", "reinterpret_cast", "requires", "return", "short",
        "signed", "sizeof", "static", "static_assert", "static_cast",
        "struct", "switch", "template", "this", "thread_local", "throw",
        "true", "try", "typedef", "typeid", "typename", "union",
        "unsigned", "using", "virtual", "void", "volatile", "wchar_t",
        "while", "xor", "xor_eq", "main", "std", "NULL"
    };
    for (const char* cuvant : cuvinte) {
        if (text == cuvant) {
            return true;
        }
    }
    return false;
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
    if (text == "text") {
        return TipToken::Text;
    }
    if (text == "logic") {
        return TipToken::Logic;
    }
    if (text == "real") {
        return TipToken::Real;
    }
    if (text == "afiseaza") {
        return TipToken::Afiseaza;
    }
    if (text == "citeste") {
        return TipToken::Citeste;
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
    if (text == "pentru") {
        return TipToken::Pentru;
    }
    if (text == "fiecare") {
        return TipToken::Fiecare;
    }
    if (text == "in") {
        return TipToken::In;
    }
    if (text == "functie") {
        return TipToken::Functie;
    }
    if (text == "returneaza") {
        return TipToken::Returneaza;
    }
    if (text == "opreste") {
        return TipToken::Opreste;
    }
    if (text == "continua") {
        return TipToken::Continua;
    }
    if (text == "nimic") {
        return TipToken::Nimic;
    }
    if (text == "adevarat") {
        return TipToken::Adevarat;
    }
    if (text == "fals") {
        return TipToken::Fals;
    }
    if (text == "si") {
        return TipToken::Si;
    }
    if (text == "sau") {
        return TipToken::Sau;
    }
    if (text == "nu") {
        return TipToken::Nu;
    }
    if (text == "structura") {
        return TipToken::Structura;
    }
    if (text == "clasa") {
        return TipToken::Clasa;
    }
    if (text == "mosteneste") {
        return TipToken::Mosteneste;
    }
    if (text == "sablon") {
        return TipToken::Sablon;
    }
    if (text == "importa") {
        return TipToken::Importa;
    }
    return TipToken::Identificator;
}

} // namespace

Lexer::Lexer(std::string_view sursa) : sursa_(sursa) {}

std::vector<Token> Lexer::analizeaza() {
    if (sursa_.size() >= 3 &&
        static_cast<unsigned char>(sursa_[0]) == 0xEF &&
        static_cast<unsigned char>(sursa_[1]) == 0xBB &&
        static_cast<unsigned char>(sursa_[2]) == 0xBF) {
        pozitie_ = 3;
    }

    while (!esteSfarsit()) {
        const char caracter = caracterCurent();

        if (std::isspace(static_cast<unsigned char>(caracter)) != 0) {
            avanseaza();
            continue;
        }

        if (analizeazaComentariu()) {
            continue;
        }

        if (esteInceputIdentificator(caracter)) {
            const std::size_t inceput = pozitie_;
            const std::size_t linieInceput = linie_;
            const std::size_t coloanaInceput = coloana_;
            while (!esteSfarsit() &&
                   esteContinutIdentificator(caracterCurent())) {
                avanseaza();
            }
            const std::string text(
                sursa_.substr(inceput, pozitie_ - inceput));
            if (esteCuvantCppRezervat(text)) {
                erori_.push_back(EroareLexical{
                    "numele '" + text +
                        "' este rezervat si nu poate fi folosit",
                    linieInceput, coloanaInceput});
            }
            adaugaToken(tipCuvantCheie(text), std::move(text));
            continue;
        }

        if (std::isdigit(static_cast<unsigned char>(caracter)) != 0) {
            const std::size_t inceput = pozitie_;
            bool esteReal = false;
            while (!esteSfarsit() &&
                   std::isdigit(static_cast<unsigned char>(
                       caracterCurent())) != 0) {
                avanseaza();
            }

            if (!esteSfarsit() && caracterCurent() == '.' &&
                pozitie_ + 1 < sursa_.size() &&
                std::isdigit(static_cast<unsigned char>(
                    sursa_[pozitie_ + 1])) != 0) {
                esteReal = true;
                avanseaza();
                while (!esteSfarsit() &&
                       std::isdigit(static_cast<unsigned char>(
                           caracterCurent())) != 0) {
                    avanseaza();
                }
            }

            adaugaToken(
                esteReal ? TipToken::NumarReal : TipToken::Numar,
                std::string(sursa_.substr(inceput, pozitie_ - inceput)));
            continue;
        }

        if (caracter == '"') {
            if (!analizeazaText()) {
                continue;
            }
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
            case '%':
                avanseaza();
                adaugaToken(TipToken::Modulo, "%");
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
                    avanseaza();
                    adaugaToken(TipToken::Nu, "!");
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
            case '[':
                avanseaza();
                adaugaToken(TipToken::ParantezaPatrataStanga, "[");
                break;
            case ']':
                avanseaza();
                adaugaToken(TipToken::ParantezaPatrataDreapta, "]");
                break;
            case '.':
                avanseaza();
                adaugaToken(TipToken::Punct, ".");
                break;
            case '&':
                avanseaza();
                adaugaToken(TipToken::Ampersand, "&");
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

bool Lexer::analizeazaText() {
    const std::size_t coloanaInceput = coloana_;
    avanseaza();
    std::string text;

    while (!esteSfarsit() && caracterCurent() != '"') {
        if (caracterCurent() == '\n') {
            adaugaEroare("textul nu poate sa continue pe linia urmatoare");
            return false;
        }

        if (caracterCurent() == '\\') {
            avanseaza();
            if (esteSfarsit()) {
                adaugaEroare("textul se termina dupa '\\'");
                return false;
            }
            const char escape = caracterCurent();
            if (escape != '"' && escape != '\\' &&
                escape != 'n' && escape != 't') {
                adaugaEroare("secventa de escape necunoscuta");
                avanseaza();
                return false;
            }
            text += '\\';
            text += escape;
            avanseaza();
            continue;
        }

        text += caracterCurent();
        avanseaza();
    }

    if (esteSfarsit()) {
        adaugaEroare("lipseste '\"' la sfarsitul textului");
        return false;
    }

    avanseaza();
    tokenuri_.push_back(
        Token{TipToken::TextLiteral,
               std::move(text),
               linie_,
               coloanaInceput});
    return true;
}

bool Lexer::analizeazaComentariu() {
    if (caracterCurent() == '#') {
        while (!esteSfarsit() && caracterCurent() != '\n') {
            avanseaza();
        }
        return true;
    }

    if (caracterCurent() == '/' && caracterUrmat() == '/') {
        avanseaza();
        avanseaza();
        while (!esteSfarsit() && caracterCurent() != '\n') {
            avanseaza();
        }
        return true;
    }

    return false;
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
