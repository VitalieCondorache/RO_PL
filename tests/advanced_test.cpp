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
        "clasa Colectionar {\n"
        "    intreg[] valori;\n"
        "    intreg* ptr;\n"
        "}\n"
        "intreg[] valori = [1, 2, 3];\n"
        "intreg[] gol = [];\n"
        "Persoana p = {\"Ana\", 20};\n"
        "p = {\"Ana\", 20};\n"
        "valori[0] = 9;\n"
        "p.nume = \"Bob\";\n"
        "intreg x = 3;\n"
        "Colectionar c = {[1, 2], &x};\n"
        "*c.ptr = 4;\n"
        "intreg val = c.ptr[0];\n"
        "intreg* ptr = &x;\n"
        "logic a = adevarat;\n"
        "logic b = fals;\n"
        "daca ((a si nu b) sau fals) {\n"
        "    afiseaza(valori[1]);\n"
        "}\n"
        "daca (nu b) {\n"
        "    afiseaza(9);\n"
        "}\n"
        "daca (\"a\" < \"b\") {}\n"
        "afiseaza(p.nume);\n"
        "afiseaza(*ptr);\n"
        "afiseaza(c.valori[1]);\n"
        "afiseaza(*c.ptr);\n"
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
        "functie intreg suma(intreg[] valori) {\n"
        "    returneaza valori[0] + valori[1];\n"
        "}\n"
        "functie intreg citestePtr(intreg* ptr) {\n"
        "    returneaza *ptr;\n"
        "}\n"
        "functie text descrie(Persoana p) {\n"
        "    returneaza p.nume;\n"
        "}\n"
        "functie Persoana crea() {\n"
        "    returneaza {\"Ana\", 20};\n"
        "}\n"
        "afiseaza(suma(valori));\n"
        "afiseaza(citestePtr(ptr));\n"
        "afiseaza(descrie(p));\n"
        "Persoana p2 = crea();\n"
        "afiseaza(p2.nume);\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul avansat nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul avansat nu produce erori");
    verifica(program.structuri.size() == 2,
             "structura este parsata");
    verifica(program.functii.size() == 6,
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
    verifica(cod.find("std::vector<int> valori") != std::string::npos,
             "tabloul din structura este generat");
    verifica(cod.find("int* ptr") != std::string::npos,
             "pointerul din structura este generat");
    verifica(cod.find("((a && (!b)) || false)") !=
                 std::string::npos,
             "operatorii logici sunt generati");
    verifica(cod.find("if ((!b))") != std::string::npos,
             "negarea este generata");
    verifica(cod.find("void salut()") != std::string::npos,
             "functia nimic este generata");
    verifica(cod.find("fact((n - 1))") != std::string::npos,
             "recursivitatea este generata");
    verifica(cod.find("valori[0] = 9") != std::string::npos,
             "atribuirile tabloului sunt generate");
    verifica(cod.find("p.nume = \"Bob\"") != std::string::npos,
             "atribuirile membrului sunt generate");
    verifica(cod.find("*c.ptr = 4") != std::string::npos,
             "atribuirile pointerului sunt generate");
    verifica(cod.find("int suma(std::vector<int> valori)") !=
                 std::string::npos,
             "parametrul tablou este generat");
    verifica(cod.find("int citestePtr(int* ptr)") != std::string::npos,
             "parametrul pointer este generat");
    verifica(cod.find("std::string descrie(Persoana p)") !=
                 std::string::npos,
             "parametrul structura este generat");
    verifica(cod.find("Persoana crea()") != std::string::npos,
             "tipul structura returnat este generat");
}

void verificaEroriAvansate() {
    Lexer lexer(
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "}\n"
        "clasa Persoana {\n"
        "    intreg alt;\n"
        "}\n"
        "clasa D {\n"
        "    Lipsa x;\n"
        "    intreg x;\n"
        "}\n"
        "intreg[] valori = [1, \"x\"];\n"
        "valori[0] = \"x\";\n"
        "Persoana p = {\"Ana\"};\n"
        "Persoana p2 = {\"Ana\", \"x\"};\n"
        "p.varsta = \"x\";\n"
        "intreg x = 1;\n"
        "intreg* ptr = &x;\n"
        "*ptr = \"x\";\n"
        "intreg z = *x;\n"
        "intreg q = valori[adevarat];\n"
        "intreg r = valori[0].x;\n"
        "text m = p.lipsa;\n"
        "Persoana alt = 1;\n"
        "intreg[] q2 = 1;\n"
        "intreg* ptr = 1;\n"
        "intreg x = 1;\n"
        "intreg x = 2;\n"
        "intreg bad = 1[0] + 1;\n"
        "Lipsa nec = {};\n"
        "text badmember = nec.x;\n"
        "functie nimic gresit() {\n"
        "    returneaza 1;\n"
        "}\n"
        "afiseaza(gresit());\n"
        "intreg[] badnimiclist = [gresit()];\n"
        "intreg* badadresa = &gresit();\n"
        "intreg badnimic = gresit();\n"
        "daca (p == p) {}\n"
        "daca (p != p) {}\n"
        "functie intreg f(Lipsa p) {\n"
        "    returneaza 1;\n"
        "}\n"
        "functie intreg fara() {\n"
        "    intreg a = 1;\n"
        "}\n"
        "functie Lipsa lipsa() {\n"
        "    returneaza {};\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor avansate nu produce erori");
    verifica(erori.size() >= 15,
             "se raporteaza toate erorile avansate");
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

void verificaDestinatieInvalida() {
    Program program;
    program.instructiuni.push_back(
        std::make_unique<Atribuire>(
            std::make_unique<ExpresieAdresa>(
                std::make_unique<ExpresieNumar>(1)),
            std::make_unique<ExpresieNumar>(2),
            Pozitie{1, 1}));

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(!erori.empty(),
             "adresa nu poate fi destinatia unei atribuirii");
}

} // namespace

int main() {
    verificaAvansat();
    verificaEroriAvansate();
    verificaComentarii();
    verificaDestinatieInvalida();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile avansate au trecut.\n";
    return 0;
}
