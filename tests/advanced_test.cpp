#include "../src/codegen.hpp"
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

void verificaAvansat() {
    Lexer lexer(
        "# comentariu\n"
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "}\n"
        "intreg[] valori = [1, 2, 3];\n"
        "Persoana p = {\"Ana\", 20};\n"
        "intreg x = 3;\n"
        "intreg* ptr = &x;\n"
        "logic a = adevarat;\n"
        "logic b = fals;\n"
        "daca ((a si nu b) sau fals) {\n"
        "    afiseaza(valori[1]);\n"
        "}\n"
        "daca (nu b) {\n"
        "    afiseaza(9);\n"
        "}\n"
        "afiseaza(p.nume);\n"
        "afiseaza(*ptr);\n"
        "functie nimic salut() {\n"
        "    afiseaza(\"Buna\");\n"
        "}\n"
        "salut();\n"
        "functie intreg fact(intreg n) {\n"
        "    daca (n <= 1) {\n"
        "        returneaza 1;\n"
        "    }\n"
        "    returneaza n * fact(n - 1);\n"
        "}\n"
        "afiseaza(fact(5));\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul avansat nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul avansat nu produce erori");
    verifica(program.structuri.size() == 1,
             "structura este parsata");
    verifica(program.functii.size() == 2,
             "functiile sunt parsate");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "programul avansat nu produce erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("struct Persoana") != std::string::npos,
             "structura este generata");
    verifica(cod.find("std::vector<int> valori") != std::string::npos,
             "tabloul este generat");
    verifica(cod.find("int* ptr") != std::string::npos,
             "pointerul este generat");
    verifica(cod.find("((a && (!b)) || false)") !=
                 std::string::npos,
             "operatorii logici sunt generati");
    verifica(cod.find("if ((!b))") != std::string::npos,
             "negarea este generata");
    verifica(cod.find("void salut()") != std::string::npos,
             "functia nimic este generata");
    verifica(cod.find("fact((n - 1))") != std::string::npos,
             "recursivitatea este generata");
}

void verificaComentarii() {
    Lexer lexer(
        "# primul comentariu\n"
        "incepe // al doilea comentariu\n"
        "afiseaza(1); // ultimul comentariu\n"
        "sfarsit");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(lexer.erori().empty(),
             "comentariile nu produc erori");
    verifica(tokenuri.size() == 8,
             "comentariile sunt eliminate");
}

} // namespace

int main() {
    verificaAvansat();
    verificaComentarii();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile avansate au trecut.\n";
    return 0;
}
