#include "../src/parser.hpp"
#include "../src/semantic.hpp"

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

void verificaValid() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "x = x + 2;\n"
        "afiseaza(x);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(), "parserul nu produce erori");
    verifica(erori.empty(), "programul valid nu produce erori");
}

void verificaInvalide() {
    Lexer lexer(
        "incepe\n"
        "intreg x = y;\n"
        "intreg x = 2;\n"
        "z = 3;\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(erori.size() == 3,
             "se raporteaza toate erorile semantice");
    verifica(erori[0].linie == 2 && erori[0].coloana == 12,
             "variabila nedeclarata indica pozitia corecta");
    verifica(erori[1].linie == 3 && erori[1].coloana == 8,
             "redeclararea indica pozitia corecta");
    verifica(erori[2].linie == 4 && erori[2].coloana == 1,
             "atribuirea nedeclarata indica pozitia corecta");
}

void verificaDacaSiScopuri() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "daca (x > 0) {\n"
        "    intreg y = 1;\n"
        "} altfel {\n"
        "    afiseaza(y);\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(), "parserul daca nu produce erori");
    verifica(erori.size() == 1,
             "variabila din blocul local nu este vizibila in altfel");
    verifica(erori[0].linie == 6 && erori[0].coloana == 14,
             "eroarea de scop indica pozitia corecta");
}

void verificaCatTimpSiScopuri() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 0;\n"
        "cat timp (x < 3) {\n"
        "    intreg y = x;\n"
        "    x = x + 1;\n"
        "}\n"
        "afiseaza(y);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul cat timp nu produce erori");
    verifica(erori.size() == 1,
             "variabila din corp nu este vizibila dupa bucla");
    verifica(erori[0].linie == 7 && erori[0].coloana == 10,
             "eroarea de scop a buclei indica pozitia corecta");
}

void verificaFunctieSiApel() {
    Lexer lexer(
        "incepe\n"
        "functie aduna(intreg x, intreg y) {\n"
        "    returneaza x + y;\n"
        "}\n"
        "afiseaza(aduna(2, 3));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul functiei nu produce erori");
    verifica(erori.empty(), "functia valida nu produce erori");
}

void verificaEroriFunctie() {
    Lexer lexer(
        "incepe\n"
        "functie aduna(intreg x, intreg x) {\n"
        "    returneaza x;\n"
        "}\n"
        "functie aduna(intreg x) {\n"
        "    returneaza x;\n"
        "}\n"
        "afiseaza(aduna(1));\n"
        "afiseaza(lipsa(1));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(erori.size() == 4,
             "se raporteaza toate erorile functiei");
    verifica(erori[0].linie == 5 && erori[0].coloana == 1,
             "functia duplicata indica pozitia corecta");
    verifica(erori[1].linie == 2 && erori[1].coloana == 32,
             "parametrul duplicat indica pozitia corecta");
    verifica(erori[2].linie == 8 && erori[2].coloana == 10,
             "numarul argumentelor indica pozitia corecta");
    verifica(erori[3].linie == 9 && erori[3].coloana == 10,
             "functia nedeclarata indica pozitia corecta");
}

} // namespace

int main() {
    verificaValid();
    verificaInvalide();
    verificaDacaSiScopuri();
    verificaCatTimpSiScopuri();
    verificaFunctieSiApel();
    verificaEroriFunctie();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile semantice au trecut.\n";
    return 0;
}
