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

std::vector<OrigineLinie> originiPentru(const std::size_t numar) {
    std::vector<OrigineLinie> origini;
    for (std::size_t index = 0; index < numar; ++index) {
        origini.push_back(
            OrigineLinie{"cale.ro", 100 + index + 1});
    }
    return origini;
}

std::size_t numaraAparitii(
    const std::string& text,
    const std::string& fragment) {
    std::size_t numar = 0;
    std::size_t pozitie = text.find(fragment);
    while (pozitie != std::string::npos) {
        ++numar;
        pozitie = text.find(fragment, pozitie + fragment.size());
    }
    return numar;
}

void verificaDirectiveLinie() {
    Lexer lexer(
        "incepe\n"
        "clasa P {\n"
        "    intreg x;\n"
        "    functie intreg dublu() {\n"
        "        returneaza x * 2;\n"
        "    }\n"
        "}\n"
        "functie intreg f() {\n"
        "    daca (1 > 0) {\n"
        "        returneaza 1;\n"
        "    }\n"
        "    returneaza 2;\n"
        "}\n"
        "P p = {1};\n"
        "afiseaza(p.dublu());\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    GeneratorCod generator;
    const std::string cod =
        generator.genereaza(program, originiPentru(16));

    verifica(parser.erori().empty(),
             "parserul programului cu origini nu produce erori");
    verifica(cod.find("#line 102 \"cale.ro\"\nstruct P {") !=
                 std::string::npos,
             "structura are directiva de linie");
    verifica(cod.find("#line 103 \"cale.ro\"\n    int x;\n") !=
                 std::string::npos,
             "campul are directiva de linie");
    verifica(cod.find("#line 104 \"cale.ro\"\n    int dublu();\n") !=
                 std::string::npos,
             "declaratia metodei are directiva de linie");
    verifica(cod.find("#line 104 \"cale.ro\"\nint P::dublu() {") !=
                 std::string::npos,
             "definitia metodei are directiva de linie");
    verifica(cod.find("#line 105 \"cale.ro\"\n    return (x * 2);\n") !=
                 std::string::npos,
             "instructiunea din metoda are directiva de linie");
    verifica(cod.find("#line 108 \"cale.ro\"\nint f();\n") !=
                 std::string::npos,
             "prototipul functiei are directiva de linie");
    verifica(cod.find("#line 108 \"cale.ro\"\nint f() {") !=
                 std::string::npos,
             "definitia functiei are directiva de linie");
    verifica(cod.find("#line 109 \"cale.ro\"\n    if (1 > 0) {\n") !=
                 std::string::npos,
             "instructiunea daca are directiva de linie");
    verifica(cod.find("#line 110 \"cale.ro\"\n        return 1;\n") !=
                 std::string::npos,
             "instructiunea din ramura are directiva de linie");
    verifica(cod.find("#line 112 \"cale.ro\"\n    return 2;\n") !=
                 std::string::npos,
             "instructiunea de dupa daca are directiva de linie");
    verifica(cod.find("#line 114 \"cale.ro\"\n    P p = {1};\n") !=
                 std::string::npos,
             "declaratia din main are directiva de linie");
    verifica(cod.find(
                 "#line 115 \"cale.ro\"\n    std::cout << p.dublu()") !=
                 std::string::npos,
             "afisarea din main are directiva de linie");
}

void verificaEscapeFisier() {
    Lexer lexer(
        "incepe\n"
        "clasa P {\n"
        "    intreg x;\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    std::vector<OrigineLinie> origini;
    for (std::size_t index = 0; index < 5; ++index) {
        origini.push_back(
            OrigineLinie{"a\"b\\c.ro", 7 + index});
    }

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program, origini);
    verifica(cod.find("#line 8 \"a\\\"b\\\\c.ro\"\nstruct P {") !=
                 std::string::npos,
             "numele fisierului este escapat in directiva");
}

void verificaOriginiLimitate() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 1;\n"
        "afiseaza(x);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    std::vector<OrigineLinie> origini;
    origini.push_back(OrigineLinie{"f.ro", 50});
    origini.push_back(OrigineLinie{"f.ro", 60});

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program, origini);
    verifica(numaraAparitii(cod, "#line 60 \"f.ro\"\n") == 2,
             "liniile fara origine folosesc ultima origine");

    const std::string faraOrigini = generator.genereaza(program);
    verifica(faraOrigini.find("#line") == std::string::npos,
             "generarea fara origini nu emite directive");
}

} // namespace

int main() {
    verificaDirectiveLinie();
    verificaEscapeFisier();
    verificaOriginiLimitate();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile simbolurilor de depanare au trecut.\n";
    return 0;
}
