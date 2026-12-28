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

bool contineEroare(
    const std::vector<EroareSemantica>& erori,
    const std::string& fragment) {
    for (const auto& eroare : erori) {
        if (eroare.mesaj.find(fragment) != std::string::npos) {
            return true;
        }
    }
    return false;
}

void verificaTablouriValide() {
    Lexer lexer(
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "    functie nimic salut() {\n"
        "        afiseaza(nume);\n"
        "    }\n"
        "}\n"
        "functie intreg suma(intreg[] numere) {\n"
        "    intreg s = 0;\n"
        "    intreg i = 0;\n"
        "    cat timp (i < numere.lungime()) {\n"
        "        s = s + numere[i];\n"
        "        i = i + 1;\n"
        "    }\n"
        "    returneaza s;\n"
        "}\n"
        "functie intreg[] fa() {\n"
        "    returneaza [1, 2];\n"
        "}\n"
        "intreg[] valori = [];\n"
        "valori.adauga(3);\n"
        "valori.adauga(7);\n"
        "valori.insereaza(0, 1);\n"
        "afiseaza(valori.lungime());\n"
        "afiseaza(valori[0]);\n"
        "afiseaza(valori.ultimul());\n"
        "valori.sterge();\n"
        "afiseaza(valori.ultimul());\n"
        "valori.goleste();\n"
        "afiseaza(valori.lungime());\n"
        "valori.adauga(5);\n"
        "afiseaza(suma(valori));\n"
        "fa().insereaza(1, 9);\n"
        "Persoana p = {\"Ana\", 20};\n"
        "Persoana[] lista = [p];\n"
        "lista.adauga(p);\n"
        "lista.insereaza(0, p);\n"
        "afiseaza(lista.lungime());\n"
        "afiseaza(lista.ultimul().nume);\n"
        "lista.ultimul().salut();\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul tablourilor nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul tablourilor nu produce erori");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "operatiile valide pe tablouri nu produc erori");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("static_cast<int>(numere.size())") !=
                 std::string::npos,
             "lungimea tabloului este generata");
    verifica(cod.find("    valori.push_back(3);\n") !=
                 std::string::npos,
             "adaugarea in tablou este generata");
    verifica(cod.find("[&]() { auto&& t = valori; "
                      "t.insert(t.begin() + (0), 1); }();") !=
                 std::string::npos,
             "inserarea in tablou este generata");
    verifica(cod.find("[&]() { auto&& t = fa(); "
                      "t.insert(t.begin() + (1), 9); }();") !=
                 std::string::npos,
             "inserarea pe rezultatul unei functii este generata");
    verifica(cod.find("std::cout << valori.back()") !=
                 std::string::npos,
             "ultimul element este generat");
    verifica(cod.find("    valori.pop_back();\n") !=
                 std::string::npos,
             "stergerea ultimului element este generata");
    verifica(cod.find("    valori.clear();\n") !=
                 std::string::npos,
             "golirea tabloului este generata");
    verifica(cod.find("    lista.push_back(p);\n") !=
                 std::string::npos,
             "adaugarea unei structuri este generata");
    verifica(cod.find("lista.back().nume") != std::string::npos,
             "ultimul element structura este generat");
    verifica(cod.find("    lista.back().salut();\n") !=
                 std::string::npos,
             "metoda pe ultimul element este generata");
}

void verificaEroriTablouri() {
    Lexer lexer(
        "incepe\n"
        "intreg[] v = [];\n"
        "v.adauga();\n"
        "v.adauga(1, 2);\n"
        "v.adauga(\"x\");\n"
        "v.lungime(1);\n"
        "v.sterge(1);\n"
        "v.goleste(1);\n"
        "v.ultimul(1);\n"
        "v.insereaza(1);\n"
        "v.insereaza(\"x\", 1);\n"
        "v.insereaza(0, \"x\");\n"
        "v.lipsa();\n"
        "intreg x = v.adauga(1);\n"
        "afiseaza(v.sterge());\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de tablouri nu produce erori");
    verifica(contineEroare(erori,
                          "metoda 'adauga' a tabloului asteapta 1 argument"),
             "numarul de argumente pentru adauga este verificat");
    verifica(contineEroare(erori,
                          "argumentul 1 este de tip text, se astepta intreg"),
             "tipul valorii adaugate este verificat");
    verifica(contineEroare(erori,
                          "metoda 'lungime' a tabloului asteapta 0 argumente"),
             "lungime nu primeste argumente");
    verifica(contineEroare(erori,
                          "metoda 'sterge' a tabloului asteapta 0 argumente"),
             "sterge nu primeste argumente");
    verifica(contineEroare(erori,
                          "metoda 'goleste' a tabloului asteapta 0 argumente"),
             "goleste nu primeste argumente");
    verifica(contineEroare(erori,
                          "metoda 'ultimul' a tabloului asteapta 0 argumente"),
             "ultimul nu primeste argumente");
    verifica(contineEroare(erori,
                          "metoda 'insereaza' a tabloului asteapta 2 argumente"),
             "numarul de argumente pentru insereaza este verificat");
    verifica(contineEroare(erori,
                          "argumentul 1 este de tip text, se astepta intreg"),
             "indexul inserarii trebuie sa fie intreg");
    verifica(contineEroare(erori,
                          "argumentul 2 este de tip text, se astepta intreg"),
             "valoarea inserata este verificata");
    verifica(contineEroare(erori,
                          "tabloul nu are metoda 'lipsa'"),
             "metoda necunoscuta a tabloului este raportata");
    verifica(contineEroare(erori,
                          "variabila 'x' este de tip intreg, nu nimic"),
             "metoda nimic nu poate fi folosita ca valoare");
    verifica(contineEroare(erori,
                          "nu se poate afisa o functie nimic"),
             "metoda nimic nu poate fi afisata");
}

} // namespace

int main() {
    verificaTablouriValide();
    verificaEroriTablouri();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile tablourilor dinamice au trecut.\n";
    return 0;
}

