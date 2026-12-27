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

void verificaProgramValid() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "x = x + 2;\n"
        "afiseaza((x + 3) * 4);\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(), "lexerul nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(), "parserul nu produce erori");
    verifica(program.instructiuni.size() == 3,
             "numarul instructiunilor");
    verifica(dynamic_cast<Declarare*>(program.instructiuni[0].get()) !=
                 nullptr,
             "prima instructiune este declarare");
    verifica(dynamic_cast<Atribuire*>(program.instructiuni[1].get()) !=
                 nullptr,
             "a doua instructiune este atribuire");
    verifica(dynamic_cast<Afisare*>(program.instructiuni[2].get()) !=
                 nullptr,
             "a treia instructiune este afisare");
}

void verificaEroareSintaxa() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    parser.analizeaza();

    verifica(parser.erori().size() == 1,
             "parserul produce o eroare pentru ';' lipsa");
    verifica(parser.erori()[0].linie == 3,
             "eroarea indica linia corecta");
    verifica(parser.erori()[0].coloana == 1,
             "eroarea indica coloana corecta");
}

} // namespace

int main() {
    verificaProgramValid();
    verificaEroareSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile parserului au trecut.\n";
    return 0;
}
