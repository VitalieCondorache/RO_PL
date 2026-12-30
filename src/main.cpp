#include "codegen.hpp"
#include "lexer.hpp"
#include "llvm_codegen.hpp"
#include "optimizer.hpp"
#include "parser.hpp"
#include "semantic.hpp"

#include <algorithm>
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

struct LinieOrigine {
    std::string fisier;
    std::size_t linie;
};

struct SursaExtinsa {
    std::string text;
    std::vector<LinieOrigine> origini;
    std::size_t numarLinii = 1;
};

struct EroareImport {
    std::string fisier;
    std::size_t linie;
    std::size_t coloana;
    std::string mesaj;
};

void adaugaCaracter(
    SursaExtinsa& iesire,
    const char caracter,
    const std::string& fisier,
    const std::size_t linie) {
    if (iesire.origini.size() < iesire.numarLinii) {
        iesire.origini.push_back(LinieOrigine{fisier, linie});
    }
    iesire.text += caracter;
    if (caracter == '\n') {
        ++iesire.numarLinii;
    }
}

bool expandeazaImporturi(
    const std::string& sursa,
    const std::string& numeFisier,
    const std::filesystem::path& director,
    SursaExtinsa& iesire,
    EroareImport& eroare,
    int nivel = 0) {
    if (nivel > 20) {
        eroare = EroareImport{
            numeFisier, 1, 1, "limita de importuri recursive depasita"};
        return false;
    }

    std::size_t pozitie = 0;
    std::size_t linie = 1;
    std::size_t coloana = 1;
    const auto avanseaza = [&]() {
        if (sursa[pozitie] == '\n') {
            ++linie;
            coloana = 1;
        } else {
            ++coloana;
        }
        ++pozitie;
    };
    const auto copiazaCaracter = [&]() {
        adaugaCaracter(iesire, sursa[pozitie], numeFisier, linie);
        avanseaza();
    };

    while (pozitie < sursa.size()) {
        const char caracter = sursa[pozitie];
        if (caracter == '#' ||
            (caracter == '/' && pozitie + 1 < sursa.size() &&
             sursa[pozitie + 1] == '/')) {
            while (pozitie < sursa.size() && sursa[pozitie] != '\n') {
                copiazaCaracter();
            }
            continue;
        }

        if (caracter == '"') {
            copiazaCaracter();
            while (pozitie < sursa.size()) {
                const char text = sursa[pozitie];
                copiazaCaracter();
                if (text == '\\' && pozitie < sursa.size()) {
                    copiazaCaracter();
                } else if (text == '"') {
                    break;
                }
            }
            continue;
        }

        const unsigned char c = static_cast<unsigned char>(caracter);
        if (std::isalpha(c) == 0 && caracter != '_') {
            copiazaCaracter();
            continue;
        }

        const std::size_t inceput = pozitie;
        const std::size_t linieCuvant = linie;
        const std::size_t coloanaCuvant = coloana;
        while (pozitie < sursa.size()) {
            const unsigned char urmator =
                static_cast<unsigned char>(sursa[pozitie]);
            if (std::isalnum(urmator) == 0 && sursa[pozitie] != '_') {
                break;
            }
            avanseaza();
        }
        const std::string cuvant =
            sursa.substr(inceput, pozitie - inceput);
        if (cuvant != "importa") {
            for (std::size_t index = inceput; index < pozitie; ++index) {
                adaugaCaracter(iesire, sursa[index], numeFisier, linieCuvant);
            }
            continue;
        }

        while (pozitie < sursa.size() &&
               std::isspace(static_cast<unsigned char>(sursa[pozitie])) != 0) {
            avanseaza();
        }
        if (pozitie >= sursa.size() || sursa[pozitie] != '"') {
            eroare = EroareImport{
                numeFisier, linieCuvant, coloanaCuvant,
                "se astepta o cale intre ghilimele dupa 'importa'"};
            return false;
        }
        avanseaza();
        const std::size_t inceputCale = pozitie;
        while (pozitie < sursa.size() && sursa[pozitie] != '"') {
            avanseaza();
        }
        if (pozitie >= sursa.size()) {
            eroare = EroareImport{
                numeFisier, linieCuvant, coloanaCuvant,
                "lipseste ghilimeaua de inchidere a caii importate"};
            return false;
        }
        const std::string caleImport =
            sursa.substr(inceputCale, pozitie - inceputCale);
        avanseaza();
        while (pozitie < sursa.size() && sursa[pozitie] != '\n' &&
               std::isspace(static_cast<unsigned char>(sursa[pozitie])) != 0) {
            avanseaza();
        }
        if (pozitie >= sursa.size() || sursa[pozitie] != ';') {
            eroare = EroareImport{
                numeFisier, linieCuvant, coloanaCuvant,
                "lipseste ';' dupa import"};
            return false;
        }
        avanseaza();

        const std::filesystem::path fisierImport = director / caleImport;
        const auto continutImport = citesteFisier(fisierImport.string());
        if (!continutImport.has_value()) {
            eroare = EroareImport{
                numeFisier, linieCuvant, coloanaCuvant,
                "nu pot citi fisierul importat '" + caleImport + "'"};
            return false;
        }
        if (!iesire.text.empty() && iesire.text.back() != '\n') {
            adaugaCaracter(iesire, '\n', numeFisier, linieCuvant);
        }
        if (!expandeazaImporturi(
                *continutImport,
                fisierImport.string(),
                fisierImport.parent_path(),
                iesire,
                eroare,
                nivel + 1)) {
            return false;
        }
        if (!iesire.text.empty() && iesire.text.back() != '\n') {
            const LinieOrigine origine = iesire.origini.back();
            adaugaCaracter(iesire, '\n', origine.fisier, origine.linie);
        }
    }

    if (iesire.origini.size() < iesire.numarLinii) {
        iesire.origini.push_back(LinieOrigine{numeFisier, linie});
    }
    return true;
}

LinieOrigine origineaza(
    const SursaExtinsa& sursa,
    const std::size_t linie) {
    const std::size_t index =
        std::min(linie - 1, sursa.origini.size() - 1);
    return sursa.origini[index];
}

std::vector<std::string> imparteLinii(const std::string& text) {
    std::vector<std::string> linii;
    std::string curenta;
    for (const char caracter : text) {
        if (caracter == '\n') {
            linii.push_back(curenta);
            curenta.clear();
        } else {
            curenta += caracter;
        }
    }
    linii.push_back(curenta);
    return linii;
}

void afiseazaEroare(
    const SursaExtinsa& sursa,
    const std::vector<std::string>& linii,
    const std::string& mesaj,
    const std::size_t linie,
    const std::size_t coloana) {
    const LinieOrigine origine = origineaza(sursa, linie);
    std::cerr << origine.fisier << ':' << origine.linie << ':'
              << coloana << ": eroare: " << mesaj << '\n';
    const std::string& continut =
        linii[std::min(linie, linii.size()) - 1];
    std::cerr << "    " << continut << '\n';
    const std::size_t spatii = coloana - 1;
    std::cerr << "    " << std::string(spatii, ' ') << "^\n";
}

void afiseazaEroriLexicale(
    const SursaExtinsa& sursa,
    const std::vector<EroareLexical>& erori) {
    const std::vector<std::string> linii =
        imparteLinii(sursa.text);
    for (const auto& eroare : erori) {
        afiseazaEroare(
            sursa, linii, eroare.mesaj,
            eroare.linie, eroare.coloana);
    }
}

void afiseazaEroriSintaxa(
    const SursaExtinsa& sursa,
    const std::vector<EroareSintaxa>& erori) {
    const std::vector<std::string> linii =
        imparteLinii(sursa.text);
    for (const auto& eroare : erori) {
        afiseazaEroare(
            sursa, linii, eroare.mesaj,
            eroare.linie, eroare.coloana);
    }
}

void afiseazaEroriSemantice(
    const SursaExtinsa& sursa,
    const std::vector<EroareSemantica>& erori) {
    const std::vector<std::string> linii =
        imparteLinii(sursa.text);
    for (const auto& eroare : erori) {
        afiseazaEroare(
            sursa, linii, eroare.mesaj,
            eroare.linie, eroare.coloana);
    }
}

void afiseazaEroriLLVM(
    const SursaExtinsa& sursa,
    const std::vector<EroareLLVM>& erori) {
    const std::vector<std::string> linii =
        imparteLinii(sursa.text);
    for (const auto& eroare : erori) {
        afiseazaEroare(
            sursa, linii, eroare.mesaj,
            eroare.linie, eroare.coloana);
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

void afiseazaUtilizare() {
    std::cerr << "Utilizare: rompp fisier.ro\n"
              << "           rompp fisier.ro --windows\n"
              << "           rompp fisier.ro -o executabil\n"
              << "           rompp fisier.ro --windows -o executabil.exe\n"
              << "           rompp fisier.ro --backend=llvm\n";
}

std::optional<std::string> cautaInPath(const std::string& nume) {
    const char* valoarePath = std::getenv("PATH");
    const std::string path = valoarePath != nullptr ? valoarePath : "";
    std::size_t inceput = 0;
    while (inceput <= path.size()) {
        const std::size_t sfarsit = path.find(':', inceput);
        const std::string director = path.substr(
            inceput,
            sfarsit == std::string::npos ? std::string::npos
                                         : sfarsit - inceput);
        if (!director.empty()) {
            const auto cale =
                std::filesystem::path(director) / nume;
            if (std::filesystem::exists(cale)) {
                return cale.string();
            }
        }
        if (sfarsit == std::string::npos) {
            break;
        }
        inceput = sfarsit + 1;
    }
    return std::nullopt;
}

} // namespace

int main(int argc, char* argv[]) {
    if (argc < 2) {
        afiseazaUtilizare();
        return 1;
    }

    const std::string fisierSursa = argv[1];
    bool optiuneWindows = false;
    bool optiuneLLVM = false;
    std::optional<std::string> iesireExplicita;
    for (int index = 2; index < argc; ++index) {
        const std::string argument = argv[index];
        if (argument == "--windows") {
            optiuneWindows = true;
        } else if (argument == "--backend=llvm") {
            optiuneLLVM = true;
        } else if (argument == "--backend=cpp") {
            optiuneLLVM = false;
        } else if (argument == "-o") {
            if (index + 1 >= argc || iesireExplicita.has_value()) {
                afiseazaUtilizare();
                return 1;
            }
            iesireExplicita = argv[++index];
        } else {
            afiseazaUtilizare();
            return 1;
        }
    }
    if (optiuneLLVM && optiuneWindows) {
        std::cerr << fisierSursa
                  << ": eroare: backendul LLVM nu suporta optiunea "
                     "--windows\n";
        return 1;
    }

    std::string fisierExecutabil;
    if (iesireExplicita.has_value()) {
        fisierExecutabil = *iesireExplicita;
    } else {
        std::filesystem::path caleExecutabil(fisierSursa);
        caleExecutabil.replace_extension(".exe");
        fisierExecutabil = caleExecutabil.string();
    }
    const auto continut = citesteFisier(fisierSursa);
    if (!continut.has_value()) {
        std::cerr << fisierSursa
                  << ": eroare: nu pot citi fisierul\n";
        return 1;
    }

    SursaExtinsa sursaExpandata;
    EroareImport eroareImport{};
    if (!expandeazaImporturi(
            *continut,
            fisierSursa,
            std::filesystem::path(fisierSursa).parent_path(),
            sursaExpandata,
            eroareImport)) {
        std::cerr << eroareImport.fisier << ':' << eroareImport.linie
                  << ':' << eroareImport.coloana << ": eroare: "
                  << eroareImport.mesaj << '\n';
        return 1;
    }

    Lexer lexer(sursaExpandata.text);
    const std::vector<Token> tokenuri = lexer.analizeaza();
    if (!lexer.erori().empty()) {
        afiseazaEroriLexicale(
            sursaExpandata, lexer.erori());
        return 1;
    }

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    if (!parser.erori().empty()) {
        afiseazaEroriSintaxa(
            sursaExpandata, parser.erori());
        return 1;
    }

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> eroriSemantice =
        verificator.verifica(program);
    if (!eroriSemantice.empty()) {
        afiseazaEroriSemantice(
            sursaExpandata, eroriSemantice);
        return 1;
    }

    std::string compilatorWindows;
    if (optiuneWindows) {
        const auto compilator =
            cautaInPath("x86_64-w64-mingw32-g++");
        if (!compilator.has_value()) {
            std::cerr << fisierSursa
                      << ": eroare: nu gasesc compilatorul pentru "
                         "Windows (x86_64-w64-mingw32-g++); "
                         "instaleaza mingw-w64\n";
            return 1;
        }
        compilatorWindows = *compilator;
    }

    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);

    std::vector<OrigineLinie> originiCod;
    originiCod.reserve(sursaExpandata.origini.size());
    for (const auto& origine : sursaExpandata.origini) {
        originiCod.push_back(
            OrigineLinie{origine.fisier, origine.linie});
    }

    std::string codGenerat;
    std::string extensieTemporar;
    std::string comanda;
    std::filesystem::path fisierTemporarRuntime;
    if (optiuneLLVM) {
        GeneratorCodLLVM generatorLLVM;
        const RezultatLLVM rezultatLLVM =
            generatorLLVM.genereaza(program);
        if (!rezultatLLVM.erori.empty()) {
            afiseazaEroriLLVM(sursaExpandata, rezultatLLVM.erori);
            return 1;
        }
        const auto clang = cautaInPath("clang++");
        if (!clang.has_value()) {
            std::cerr << fisierSursa
                      << ": eroare: nu gasesc compilatorul clang++ "
                         "pentru backendul LLVM\n";
            return 1;
        }
        codGenerat = rezultatLLVM.cod;
        extensieTemporar = ".rompp.ll";
        comanda = citez(*clang) + " -Wno-override-module ";
    } else {
        GeneratorCod generator;
        codGenerat = generator.genereaza(program, originiCod);
        extensieTemporar = ".rompp.cpp";
        if (optiuneWindows) {
            comanda = citez(compilatorWindows) +
                      " -std=c++17 -g -static ";
        } else {
            comanda = "g++ -std=c++17 -g ";
        }
    }
    const std::filesystem::path fisierTemporar =
        std::filesystem::path(fisierExecutabil).string() +
        extensieTemporar;

    if (!scrieFisier(fisierTemporar, codGenerat)) {
        std::cerr << fisierSursa
                  << ": eroare: nu pot crea fisierul temporar\n";
        return 1;
    }
    if (optiuneLLVM) {
        fisierTemporarRuntime =
            std::filesystem::path(fisierExecutabil).string() +
            ".rompp_runtime.cpp";
        if (!scrieFisier(fisierTemporarRuntime, sursaRuntimeLLVM())) {
            std::filesystem::remove(fisierTemporar);
            std::cerr << fisierSursa
                      << ": eroare: nu pot crea fisierul temporar\n";
            return 1;
        }
    }

    comanda += citez(fisierTemporar.string()) + " ";
    if (optiuneLLVM) {
        comanda += citez(fisierTemporarRuntime.string()) + " ";
    }
    comanda += "-o " + citez(fisierExecutabil);
    const int rezultat = std::system(comanda.c_str());
    std::filesystem::remove(fisierTemporar);
    if (optiuneLLVM) {
        std::filesystem::remove(fisierTemporarRuntime);
    }

    if (rezultat != 0) {
        if (optiuneLLVM) {
            std::cerr << fisierSursa
                      << ": eroare: compilarea LLVM a esuat\n";
        } else {
            std::cerr << fisierSursa
                      << ": eroare: compilarea C++ a esuat\n";
        }
        return 1;
    }

    return 0;
}
