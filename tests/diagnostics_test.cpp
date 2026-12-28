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

std::string mesajPentru(
    const std::vector<EroareSemantica>& erori,
    const std::string& fragment) {
    for (const auto& eroare : erori) {
        if (eroare.mesaj.find(fragment) != std::string::npos) {
            return eroare.mesaj;
        }
    }
    return "";
}

bool contineEroare(
    const std::vector<EroareSemantica>& erori,
    const std::string& fragment) {
    return !mesajPentru(erori, fragment).empty();
}

void verificaSugestii() {
    Lexer lexer(
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "    functie nimic salut() {}\n"
        "}\n"
        "clasa Student mosteneste Persoana {\n"
        "    text scoala;\n"
        "}\n"
        "clasa Copil mosteneste Persoanaa {\n"
        "    intreg x;\n"
        "}\n"
        "functie intreg aduna(intreg a, intreg b) {\n"
        "    returneaza a + b;\n"
        "}\n"
        "intreg total = 1;\n"
        "intreg y = 0;\n"
        "afiseaza(totl);\n"
        "afiseaza(z);\n"
        "afiseaza(necunoscutt);\n"
        "afiseaza(adun(1, 2));\n"
        "Persoanaa p = {\"Ana\", 20};\n"
        "Persoana pers = {\"Ana\", 20};\n"
        "afiseaza(pers.num);\n"
        "afiseaza(pers.numm);\n"
        "pers.salutt();\n"
        "Student s = {\"Ana\", 20, \"Liceu\"};\n"
        "afiseaza(s.numm);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul sugestiilor nu produce erori");
    verifica(mesajPentru(erori, "variabila 'totl'") ==
                 "variabila 'totl' nu este declarata; "
                 "poate ai vrut 'total'",
             "variabila apropiata primeste sugestie");
    verifica(mesajPentru(erori, "variabila 'z'") ==
                 "variabila 'z' nu este declarata; "
                 "poate ai vrut 'y'",
             "numele scurt foloseste pragul de un caracter");
    verifica(mesajPentru(erori, "variabila 'necunoscutt'") ==
                 "variabila 'necunoscutt' nu este declarata",
             "variabila fara candidat apropiat nu primeste sugestie");
    verifica(mesajPentru(erori, "functia 'adun'") ==
                 "functia 'adun' nu este declarata; "
                 "poate ai vrut 'aduna'",
             "functia apropiata primeste sugestie");
    verifica(mesajPentru(erori, "clasa de baza 'Persoanaa'") ==
                 "clasa de baza 'Persoanaa' nu este declarata; "
                 "poate ai vrut 'Persoana'",
             "clasa de baza apropiata primeste sugestie");
    verifica(contineEroare(
                 erori, "structura 'Persoanaa' nu este declarata; "
                        "poate ai vrut 'Persoana'"),
             "structura apropiata primeste sugestie");
    verifica(mesajPentru(erori, "membrul 'num'") ==
                 "structura 'Persoana' nu contine membrul 'num'; "
                 "poate ai vrut 'nume'",
             "membrul apropiat primeste sugestie");
    verifica(mesajPentru(erori, "Persoana' nu contine membrul 'numm'") ==
                 "structura 'Persoana' nu contine membrul 'numm'; "
                 "poate ai vrut 'nume'",
             "sugestia de membru respecta clasa");
    verifica(mesajPentru(erori, "Student' nu contine membrul 'numm'") ==
                 "structura 'Student' nu contine membrul 'numm'; "
                 "poate ai vrut 'nume'",
             "sugestia de membru cauta si in clasa de baza");
    verifica(mesajPentru(erori, "metoda 'salutt'") ==
                 "structura 'Persoana' nu are metoda 'salutt'; "
                 "poate ai vrut 'salut'",
             "metoda apropiata primeste sugestie");
}

void verificaSugestieMetodaProprie() {
    Lexer lexer(
        "incepe\n"
        "clasa P {\n"
        "    intreg x;\n"
        "    functie intreg calculeaza() {\n"
        "        returneaza x;\n"
        "    }\n"
        "    functie intreg gresit() {\n"
        "        returneaza calculeza(1);\n"
        "    }\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul metodei gresite nu produce erori");
    verifica(mesajPentru(erori, "functia 'calculeza'") ==
                 "functia 'calculeza' nu este declarata; "
                 "poate ai vrut 'calculeaza'",
             "metoda proprie apropiata primeste sugestie");
}

void verificaSugestieStructuraLipsa() {
    Lexer lexer(
        "incepe\n"
        "clasa Punct {\n"
        "    intreg x;\n"
        "}\n"
        "Punctt q = {};\n"
        "intreg v = q.x;\n"
        "q.y();\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul structurii lipsa nu produce erori");
    verifica(contineEroare(
                 erori, "structura 'Punctt' nu este declarata; "
                        "poate ai vrut 'Punct'"),
             "structura lipsa primeste sugestie");
}

} // namespace

int main() {
    verificaSugestii();
    verificaSugestieMetodaProprie();
    verificaSugestieStructuraLipsa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile diagnosticului au trecut.\n";
    return 0;
}

