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

void verificaTokenuriNoi() {
    Lexer lexer("pentru opreste continua %");
    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul controlului de flux nu produce erori");
    verifica(tokenuri[0].tip == TipToken::Pentru,
             "cuvantul pentru este recunoscut");
    verifica(tokenuri[1].tip == TipToken::Opreste,
             "cuvantul opreste este recunoscut");
    verifica(tokenuri[2].tip == TipToken::Continua,
             "cuvantul continua este recunoscut");
    verifica(tokenuri[3].tip == TipToken::Modulo,
             "operatorul modulo este recunoscut");
}

void verificaBucleSiSalturi() {
    Lexer lexer(
        "incepe\n"
        "    intreg suma = 0;\n"
        "    pentru (intreg i = 1; i <= 10; i = i + 1) {\n"
        "        daca (i % 2 == 0) {\n"
        "            continua;\n"
        "        }\n"
        "        daca (i > 7) {\n"
        "            opreste;\n"
        "        }\n"
        "        suma = suma + i;\n"
        "    }\n"
        "    afiseaza(suma);\n"
        "    intreg j = 0;\n"
        "    pentru (j = 0; j < 3; j = j + 1) {\n"
        "        afiseaza(j);\n"
        "    }\n"
        "    intreg k = 0;\n"
        "    cat timp (k < 10) {\n"
        "        k = k + 1;\n"
        "        daca (k == 2) {\n"
        "            continua;\n"
        "        }\n"
        "        daca (k == 4) {\n"
        "            opreste;\n"
        "        }\n"
        "    }\n"
        "    pentru (intreg a = 0; a < 2; a = a + 1) {\n"
        "        pentru (intreg b = 0; b < 3; b = b + 1) {\n"
        "            daca (b == 1) {\n"
        "                opreste;\n"
        "            }\n"
        "        }\n"
        "    }\n"
        "    functie intreg gaseste(intreg limita) {\n"
        "        pentru (intreg i = 0; i < 10; i = i + 1) {\n"
        "            daca (i == limita) {\n"
        "                returneaza i;\n"
        "            }\n"
        "        }\n"
        "        returneaza 99;\n"
        "    }\n"
        "    afiseaza(7 % 3);\n"
        "    afiseaza(2 * 7 % 4);\n"
        "    afiseaza(gaseste(4));\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul buclelor nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul buclelor nu produce erori");
    verifica(program.instructiuni.size() == 11,
             "instructiunile programului sunt parsate");

    auto* pentru = dynamic_cast<Pentru*>(
        program.instructiuni[1].get());
    verifica(pentru != nullptr,
             "a doua instructiune este pentru");
    if (pentru != nullptr) {
        verifica(dynamic_cast<Declarare*>(
                     pentru->initializare.get()) != nullptr,
                 "initializarea poate fi declarare");
        verifica(dynamic_cast<Atribuire*>(pentru->pas.get()) != nullptr,
                 "pasul buclei este o atribuire");
        verifica(pentru->corp.size() == 3,
                 "corpul buclei are trei instructiuni");
    }

    auto* pentruAtribuire = dynamic_cast<Pentru*>(
        program.instructiuni[4].get());
    verifica(pentruAtribuire != nullptr &&
                 dynamic_cast<Atribuire*>(
                     pentruAtribuire->initializare.get()) != nullptr,
             "initializarea poate fi atribuire");

    auto* bucla = dynamic_cast<CatTimp*>(
        program.instructiuni[6].get());
    verifica(bucla != nullptr && bucla->corp.size() == 3,
             "bucla cat timp contine salturile");
    if (bucla != nullptr) {
        auto* dacaContinua = dynamic_cast<Daca*>(
            bucla->corp[1].get());
        verifica(dacaContinua != nullptr &&
                     dacaContinua->atunci.size() == 1 &&
                     dynamic_cast<Continua*>(
                         dacaContinua->atunci[0].get()) != nullptr,
                 "instructiunea continua este parsata");
        auto* dacaOpreste = dynamic_cast<Daca*>(
            bucla->corp[2].get());
        verifica(dacaOpreste != nullptr &&
                     dacaOpreste->atunci.size() == 1 &&
                     dynamic_cast<Opreste*>(
                         dacaOpreste->atunci[0].get()) != nullptr,
                 "instructiunea opreste este parsata");
    }

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "buclele valide nu produc erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find(
                 "    for (int i = 1; i <= 10; i = (i + 1)) {\n") !=
                 std::string::npos,
             "bucla pentru cu declarare este generata");
    verifica(cod.find("    for (j = 0; j < 3; j = (j + 1)) {\n") !=
                 std::string::npos,
             "bucla pentru cu atribuire este generata");
    verifica(cod.find("        if ((i % 2) == 0) {\n") !=
                 std::string::npos,
             "conditia cu modulo este generata");
    verifica(cod.find("            continue;\n") !=
                 std::string::npos,
             "instructiunea continua este generata");
    verifica(cod.find("            break;\n") !=
                 std::string::npos,
             "instructiunea opreste este generata");
    verifica(cod.find(
                 "        for (int b = 0; b < 3; b = (b + 1)) {\n") !=
                 std::string::npos,
             "bucla pentru imbricata este generata");
    verifica(cod.find("std::cout << (7 % 3)") != std::string::npos,
             "modulo este generat");
    verifica(cod.find("std::cout << ((2 * 7) % 4)") !=
                 std::string::npos,
             "precedenta modulo este generata");
}

void verificaAltFelDaca() {
    Lexer lexer(
        "incepe\n"
        "    functie text nota(intreg n) {\n"
        "        daca (n >= 5) {\n"
        "            returneaza \"bine\";\n"
        "        } altfel daca (n >= 3) {\n"
        "            returneaza \"ok\";\n"
        "        } altfel {\n"
        "            returneaza \"slab\";\n"
        "        }\n"
        "    }\n"
        "    afiseaza(nota(4));\n"
        "    afiseaza(nota(2));\n"
        "    afiseaza(nota(9));\n"
        "    intreg x = 1;\n"
        "    daca (x == 1) {\n"
        "        afiseaza(\"unu\");\n"
        "    } altfel daca (x == 2) {\n"
        "        afiseaza(\"doi\");\n"
        "    }\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul altfel daca nu produce erori");

    auto* daca = dynamic_cast<Daca*>(
        program.instructiuni[4].get());
    verifica(daca != nullptr && daca->areAltFel &&
                 daca->altfel.size() == 1,
             "altfel daca este imbricat in ramura altfel");
    if (daca != nullptr && !daca->altfel.empty()) {
        auto* imbricat =
            dynamic_cast<Daca*>(daca->altfel[0].get());
        verifica(imbricat != nullptr,
                 "ramura imbricata este tot un daca");
    }

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "altfel daca valid nu produce erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("    } else {\n        if (n >= 3) {") !=
                 std::string::npos,
             "lantul altfel daca este generat");
    verifica(cod.find("    } else {\n        if (x == 2) {") !=
                 std::string::npos,
             "lantul altfel daca fara ramura finala este generat");
}

void verificaEroriSemantice() {
    Lexer lexer(
        "incepe\n"
        "    pentru (intreg i = 0; i; i = i + 1) {\n"
        "        afiseaza(i);\n"
        "    }\n"
        "    pentru (intreg i = 0; i < 3; i = \"x\") {\n"
        "        afiseaza(i);\n"
        "    }\n"
        "    pentru (intreg i = \"x\"; i < 3; i = i + 1) {\n"
        "        afiseaza(i);\n"
        "    }\n"
        "    real r = 5.5;\n"
        "    afiseaza(r % 2);\n"
        "    afiseaza(2 % r);\n"
        "    afiseaza(5.5 % 2.5);\n"
        "    afiseaza(\"a\" % 2);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de control nu produce erori");
    verifica(contineEroare(
                 erori, "conditia pentru trebuie sa fie de tip logic"),
             "conditia pentru este verificata");
    verifica(contineEroare(
                 erori, "destinatia atribuirii este de tip intreg, nu text"),
             "pasul buclei este verificat");
    verifica(contineEroare(
                 erori, "variabila 'i' este de tip intreg, nu text"),
             "initializarea buclei este verificata");
    verifica(contineEroare(
                 erori, "operatorul '%' necesita numere intregi"),
             "modulo cu numere reale este respins");
    verifica(contineEroare(
                 erori, "operatorul '%' nu este valid pentru tipurile text si intreg"),
             "modulo cu text este respins");
}

void verificaScopuri() {
    Lexer lexer(
        "incepe\n"
        "    pentru (intreg i = 0; i < 3; i = i + 1) {\n"
        "        intreg interior = 1;\n"
        "    }\n"
        "    afiseaza(i);\n"
        "    afiseaza(interior);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(erori.size() == 2,
             "variabilele buclei nu sunt vizibile in afara ei");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe opreste; sfarsit",
        "incepe continua; sfarsit",
        "incepe daca (1) { opreste; } sfarsit",
        "incepe pentru sfarsit",
        "incepe pentru ( sfarsit",
        "incepe pentru (intreg i = 0; i < 3; i = i + 1) sfarsit",
        "incepe pentru (intreg i = 0 i < 3; i = i + 1) {} sfarsit",
        "incepe pentru (intreg i = 0; i < 3 i = i + 1) {} sfarsit",
        "incepe pentru (intreg i = 0; i < 3; i + 1) {} sfarsit",
        "incepe pentru (intreg i = 0; i < 3; i = i + 1 {} sfarsit",
        "incepe pentru (intreg i = 0; i < 3; ) {} sfarsit",
        "incepe pentru ( + ; 1; i = 1) {} sfarsit",
        "incepe cat timp (1) { opreste } sfarsit",
        "incepe daca (1) {} altfel daca sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida de control produce eroare");
    }
}

} // namespace

int main() {
    verificaTokenuriNoi();
    verificaBucleSiSalturi();
    verificaAltFelDaca();
    verificaEroriSemantice();
    verificaScopuri();
    verificaEroriSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile controlului de flux au trecut.\n";
    return 0;
}



