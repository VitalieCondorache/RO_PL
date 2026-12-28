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
        "#include <iostream>\n"
        "#include <sstream>\n"
        "#include <string>\n"
        "#include <vector>\n\n"
        "int main() {\n"
        "    int x = 5;\n"
        "    x = (x + 2);\n"
        "    std::cout << ((x + 3) * 4) << '\\n';\n"
        "    return 0;\n}\n";

    verifica(parser.erori().empty(), "parserul nu produce erori");
    verifica(cod == asteptat, "codul C++ este exact");
}

void verificaCodDaca() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "daca (x > 0) {\n"
        "    afiseaza(x);\n"
        "} altfel {\n"
        "    afiseaza(0);\n"
        "}\n"
        "daca (x) {\n"
        "    afiseaza(1);\n"
        "}\n"
        "afiseaza(x > 0);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);

    const std::string asteptat =
        "#include <iostream>\n"
        "#include <sstream>\n"
        "#include <string>\n"
        "#include <vector>\n\n"
        "int main() {\n"
        "    int x = 5;\n"
        "    if (x > 0) {\n"
        "        std::cout << x << '\\n';\n"
        "    } else {\n"
        "        std::cout << 0 << '\\n';\n"
        "    }\n"
        "    if (x) {\n"
        "        std::cout << 1 << '\\n';\n"
        "    }\n"
        "    std::cout << (x > 0) << '\\n';\n"
        "    return 0;\n}\n";

    verifica(parser.erori().empty(), "parserul daca nu produce erori");
    verifica(cod == asteptat, "codul daca este exact");
}

void verificaCodCatTimp() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 0;\n"
        "cat timp (x < 3) {\n"
        "    afiseaza(x);\n"
        "    x = x + 1;\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);

    const std::string asteptat =
        "#include <iostream>\n"
        "#include <sstream>\n"
        "#include <string>\n"
        "#include <vector>\n\n"
        "int main() {\n"
        "    int x = 0;\n"
        "    while (x < 3) {\n"
        "        std::cout << x << '\\n';\n"
        "        x = (x + 1);\n"
        "    }\n"
        "    return 0;\n}\n";

    verifica(parser.erori().empty(),
             "parserul cat timp nu produce erori");
    verifica(cod == asteptat, "codul cat timp este exact");
}

void verificaCodFunctie() {
    Lexer lexer(
        "incepe\n"
        "functie aduna(intreg x, intreg y) {\n"
        "    returneaza x + y;\n"
        "}\n"
        "afiseaza(aduna(2, 3));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);

    const std::string asteptat =
        "#include <iostream>\n"
        "#include <sstream>\n"
        "#include <string>\n"
        "#include <vector>\n\n"
        "int aduna(int x, int y);\n\n"
        "int aduna(int x, int y) {\n"
        "    return (x + y);\n"
        "}\n\n"
        "int main() {\n"
        "    std::cout << aduna(2, 3) << '\\n';\n"
        "    return 0;\n}\n";

    verifica(parser.erori().empty(),
             "parserul functiei nu produce erori");
    verifica(cod == asteptat, "codul functiei este exact");
}

} // namespace

int main() {
    verificaCodGenerat();
    verificaCodDaca();
    verificaCodCatTimp();
    verificaCodFunctie();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile generatorului au trecut.\n";
    return 0;
}
