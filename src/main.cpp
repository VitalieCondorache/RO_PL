#include "codegen.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"

#include <cctype>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <optional>
#include <string>
#include <vector>

namespace {

std::optional<std::string> citesteFisier(const std::string& cale) {
    std::ifstream fisier(cale);
    if (!fisier) {
        return std::nullopt;
    }

    return std::string(
        std::istreambuf_iterator<char>(fisier),
        std::istreambuf_iterator<char>());
}

std::optional<std::string> expandeazaImporturi(
    const std::string& sursa,
    const std::filesystem::path& director,
    int nivel = 0) {
    if (nivel > 20) {
        return std::nullopt;
    }

    std::string rezultat;
    std::size_t pozitie = 0;

    while (pozitie < sursa.size()) {
        const char caracter = sursa[pozitie];

        if (caracter == '#') {
            while (pozitie < sursa.size() &&
                   sursa[pozitie] != '\n') {
                rezultat += sursa[pozitie++];
            }
            continue;
        }

        if (caracter == '/' &&
            pozitie + 1 < sursa.size() &&
            sursa[pozitie + 1] == '/') {
            while (pozitie < sursa.size() &&
                   sursa[pozitie] != '\n') {
                rezultat += sursa[pozitie++];
            }
            continue;
        }

        if (caracter == '"') {
            rezultat += sursa[pozitie++];
            while (pozitie < sursa.size()) {
                const char text = sursa[pozitie++];
                rezultat += text;
                if (text == '\\' && pozitie < sursa.size()) {
                    rezultat += sursa[pozitie++];
                } else if (text == '"') {
                    break;
                }
            }
            continue;
        }

        const unsigned char c =
            static_cast<unsigned char>(caracter);
        if (std::isalpha(c) != 0 || caracter == '_') {
            const std::size_t inceput = pozitie;
            ++pozitie;
            while (pozitie < sursa.size()) {
                const unsigned char urmator =
                    static_cast<unsigned char>(sursa[pozitie]);
                if (std::isalnum(urmator) == 0 &&
                    sursa[pozitie] != '_') {
                    break;
                }
                ++pozitie;
            }

            const std::string cuvant =
                sursa.substr(inceput, pozitie - inceput);
            if (cuvant != "importa") {
                rezultat += cuvant;
                continue;
            }

            while (pozitie < sursa.size() &&
                   std::isspace(
                       static_cast<unsigned char>(sursa[pozitie])) != 0) {
                ++pozitie;
            }
            if (pozitie >= sursa.size() ||
                sursa[pozitie] != '"') {
                return std::nullopt;
            }

            ++pozitie;
            const std::size_t inceputCale = pozitie;
            while (pozitie < sursa.size() &&
                   sursa[pozitie] != '"') {
                ++pozitie;
            }
            if (pozitie >= sursa.size()) {
                return std::nullopt;
            }
            const std::string caleImport =
                sursa.substr(inceputCale, pozitie - inceputCale);
            ++pozitie;

            while (pozitie < sursa.size() &&
                   std::isspace(
                       static_cast<unsigned char>(sursa[pozitie])) != 0) {
                ++pozitie;
            }
            if (pozitie >= sursa.size() ||
                sursa[pozitie] != ';') {
                return std::nullopt;
            }
            ++pozitie;

            const std::filesystem::path fisierImport =
                director / caleImport;
            const auto continutImport =
                citesteFisier(fisierImport.string());
            if (!continutImport.has_value()) {
                return std::nullopt;
            }
            const auto continutExpandat = expandeazaImporturi(
                *continutImport,
                fisierImport.parent_path(),
                nivel + 1);
            if (!continutExpandat.has_value()) {
                return std::nullopt;
            }
            rezultat += *continutExpandat;
            continue;
        }

        rezultat += caracter;
        ++pozitie;
    }

    return rezultat;
}

void afiseazaEroriLexicale(
    const std::string& fisier,
    const std::vector<EroareLexical>& erori) {
    for (const auto& eroare : erori) {
        std::cerr << fisier << ':' << eroare.linie << ':'
                  << eroare.coloana << ": eroare: "
                  << eroare.mesaj << '\n';
    }
}

void afiseazaEroriSintaxa(
    const std::string& fisier,
    const std::vector<EroareSintaxa>& erori) {
    for (const auto& eroare : erori) {
        std::cerr << fisier << ':' << eroare.linie << ':'
                  << eroare.coloana << ": eroare: "
                  << eroare.mesaj << '\n';
    }
}

void afiseazaEroriSemantice(
    const std::string& fisier,
    const std::vector<EroareSemantica>& erori) {
    for (const auto& eroare : erori) {
        std::cerr << fisier << ':' << eroare.linie << ':'
                  << eroare.coloana << ": eroare: "
                  << eroare.mesaj << '\n';
    }
}

std::string citez(const std::string& text) {
    std::string rezultat = "'";
    for (const char caracter : text) {
        if (caracter == '\'') {
            rezultat += "'\\''";
        } else {
            rezultat += caracter;
        }
    }
    rezultat += '\'';
    return rezultat;
}

bool scrieFisier(
    const std::filesystem::path& cale,
    const std::string& continut) {
    std::ofstream fisier(cale);
    if (!fisier) {
        return false;
    }
    fisier << continut;
    return fisier.good();
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc != 4 || std::string(argv[2]) != "-o") {
        std::cerr << "Utilizare: rompp fisier.ro -o executabil\n";
        return 1;
    }

    const std::string fisierSursa = argv[1];
    const std::string fisierExecutabil = argv[3];
    const auto continut = citesteFisier(fisierSursa);
    if (!continut.has_value()) {
        std::cerr << fisierSursa
                  << ": eroare: nu pot citi fisierul\n";
        return 1;
    }

    const auto continutExpandat = expandeazaImporturi(
        *continut,
        std::filesystem::path(fisierSursa).parent_path());
    if (!continutExpandat.has_value()) {
        std::cerr << fisierSursa
                  << ": eroare: nu pot procesa un import\n";
        return 1;
    }

    Lexer lexer(*continutExpandat);
    const std::vector<Token> tokenuri = lexer.analizeaza();
    if (!lexer.erori().empty()) {
        afiseazaEroriLexicale(fisierSursa, lexer.erori());
        return 1;
    }

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    if (!parser.erori().empty()) {
        afiseazaEroriSintaxa(fisierSursa, parser.erori());
        return 1;
    }

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> eroriSemantice =
        verificator.verifica(program);
    if (!eroriSemantice.empty()) {
        afiseazaEroriSemantice(fisierSursa, eroriSemantice);
        return 1;
    }

    GeneratorCod generator;
    const std::string codCpp = generator.genereaza(program);
    const std::filesystem::path fisierTemporar =
        std::filesystem::path(fisierExecutabil).string() +
        ".rompp.cpp";

    if (!scrieFisier(fisierTemporar, codCpp)) {
        std::cerr << fisierSursa
                  << ": eroare: nu pot crea fisierul temporar\n";
        return 1;
    }

    const std::string comanda =
        "g++ -std=c++17 " + citez(fisierTemporar.string()) +
        " -o " + citez(fisierExecutabil);
    const int rezultat = std::system(comanda.c_str());
    std::filesystem::remove(fisierTemporar);

    if (rezultat != 0) {
        std::cerr << fisierSursa
                  << ": eroare: compilarea C++ a esuat\n";
        return 1;
    }

    return 0;
}
