#include "codegen.hpp"
#include "lexer.hpp"
#include "parser.hpp"
#include "semantic.hpp"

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

    Lexer lexer(*continut);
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
