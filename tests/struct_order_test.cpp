#include "../src/codegen.hpp"
#include "../src/parser.hpp"

#include <iostream>
#include <string>
#include <vector>

namespace {

int esecur = 0;

void verifica(bool conditie, const std::string& mesaj) {
    if (!conditie) {
        std::cerr << "ESEC: " << mesaj << '\n';
        ++esecur;
    }
}

std::string genereazaCod(const std::string& sursa) {
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    GeneratorCod generator;
    return generator.genereaza(program);
}

void verificaOrdineBaza() {
    const std::string cod = genereazaCod(
        "incepe\n"
        "clasa Copil mosteneste Parinte {\n"
        "    intreg y;\n"
        "    functie intreg total() {\n"
        "        returneaza x + y;\n"
        "    }\n"
        "}\n"
        "clasa Parinte {\n"
        "    intreg x;\n"
        "}\n"
        "Copil c = {1, 2};\n"
        "sfarsit");

    const std::size_t parinte = cod.find("struct Parinte {");
    const std::size_t copil = cod.find("struct Copil : public Parinte {");
    verifica(parinte != std::string::npos,
             "clasa de baza este generata");
    verifica(copil != std::string::npos,
             "clasa derivata este generata");
    verifica(parinte < copil,
             "clasa de baza este generata inaintea derivatei");
}

void verificaOrdineCampuri() {
    const std::string cod = genereazaCod(
        "incepe\n"
        "clasa CutieGazda {\n"
        "    Cutie<Interior> c;\n"
        "}\n"
        "clasa Gazda {\n"
        "    Interior i;\n"
        "}\n"
        "clasa Interior {\n"
        "    intreg v;\n"
        "}\n"
        "sablon T\n"
        "clasa Cutie {\n"
        "    T valoare;\n"
        "}\n"
        "sfarsit");

    const std::size_t interior = cod.find("struct Interior {");
    const std::size_t gazda = cod.find("struct Gazda {");
    const std::size_t cutie = cod.find("template <typename T>\nstruct Cutie {");
    const std::size_t cutieGazda = cod.find("struct CutieGazda {");
    verifica(interior != std::string::npos &&
                 gazda != std::string::npos &&
                 interior < gazda,
             "structura folosita ca tip de camp este generata inainte");
    verifica(cutie != std::string::npos &&
                 cutieGazda != std::string::npos &&
                 cutie < cutieGazda,
             "clasa sablon folosita ca tip de camp este generata inainte");
    verifica(interior < cutieGazda,
             "argumentul sablon este generat inaintea utilizatorului");
}

void verificaOrdineStabila() {
    const std::string cod = genereazaCod(
        "incepe\n"
        "clasa Zeta {\n"
        "    intreg z;\n"
        "}\n"
        "clasa Alfa {\n"
        "    intreg a;\n"
        "}\n"
        "sfarsit");

    verifica(cod.find("struct Zeta {") < cod.find("struct Alfa {"),
             "structurile independente isi pastreaza ordinea");
}

void verificaCicluDeCampuri() {
    const std::string cod = genereazaCod(
        "incepe\n"
        "clasa X {\n"
        "    Y y;\n"
        "}\n"
        "clasa Y {\n"
        "    X x;\n"
        "}\n"
        "sfarsit");

    verifica(cod.find("struct X {") != std::string::npos &&
                 cod.find("struct Y {") != std::string::npos,
             "generatorul se opreste pentru campuri circulare");
}

} // namespace

int main() {
    verificaOrdineBaza();
    verificaOrdineCampuri();
    verificaOrdineStabila();
    verificaCicluDeCampuri();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile ordinii structurilor au trecut.\n";
    return 0;
}
