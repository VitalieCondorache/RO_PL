#include "../src/codegen.hpp"
#include "../src/parser.hpp"

#include <iostream>
#include <string>

namespace {

int esecur = 0;

void verifica(bool conditie, const std::string& mesaj) {
    if (!conditie) {
        std::cerr << "ESEC: " << mesaj << '\n';
        ++esecur;
    }
}

void verificaCodGenerat() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "x = x + 2;\n"
        "afiseaza((x + 3) * 4);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);

    const std::string asteptat =
        "#include <iostream>\n\n"
        "int main() {\n"
        "    int x = 5;\n"
        "    x = (x + 2);\n"
        "    std::cout << ((x + 3) * 4) << '\\n';\n"
        "    return 0;\n}\n";

    verifica(parser.erori().empty(), "parserul nu produce erori");
    verifica(cod == asteptat, "codul C++ este exact");
}

} // namespace

int main() {
    verificaCodGenerat();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile generatorului au trecut.\n";
    return 0;
}
