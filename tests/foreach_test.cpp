#include "../src/codegen.hpp"
#include "../src/optimizer.hpp"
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

bool contine(const std::string& cod, const std::string& fragment) {
    return cod.find(fragment) != std::string::npos;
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

std::string sursaValida() {
    return
        "incepe\n"
        "    intreg[] numere = [3, 5, 7];\n"
        "    intreg suma = 0;\n"
        "    pentru fiecare numar in numere {\n"
        "        daca (numar == 5) {\n"
        "            continua;\n"
        "        }\n"
        "        daca (numar > 6) {\n"
        "            opreste;\n"
        "        }\n"
        "        suma = suma + numar;\n"
        "    }\n"
        "    afiseaza(suma);\n"
        "    pentru fiecare cuvant in [\"unu\", \"doi\"] {\n"
        "        afiseaza(cuvant);\n"
        "    }\n"
        "    intreg[][] matrice = [[1, 2], [3, 4]];\n"
        "    pentru fiecare rand in matrice {\n"
        "        pentru fiecare valoare in rand {\n"
        "            afiseaza(valoare);\n"
        "        }\n"
        "    }\n"
        "    real[] reale = [1, 2.5];\n"
        "    pentru fiecare numarReal in reale {\n"
        "        afiseaza(numarReal);\n"
        "    }\n"
        "    pentru fiecare numarReal in [1, 2.5] {\n"
        "        afiseaza(numarReal);\n"
        "    }\n"
        "    clasa Persoana {\n"
        "        text nume;\n"
        "        intreg varsta;\n"
        "    }\n"
        "    Persoana prima = {\"Ana\", 20};\n"
        "    Persoana aDoua = {\"Bob\", 30};\n"
        "    Persoana[] lista = [prima, aDoua];\n"
        "    pentru fiecare persoana in lista {\n"
        "        afiseaza(persoana.nume);\n"
        "    }\n"
        "    sablon T\n"
        "    functie intreg sumaT(T[] v) {\n"
        "        intreg s = 0;\n"
        "        pentru fiecare element in v {\n"
        "            s = s + element;\n"
        "        }\n"
        "        returneaza s;\n"
        "    }\n"
        "    afiseaza(sumaT([10, 20]));\n"
        "    functie intreg primulMare(intreg[] v) {\n"
        "        pentru fiecare numar in v {\n"
        "            daca (numar > 4) {\n"
        "                returneaza numar;\n"
        "            }\n"
        "        }\n"
        "        returneaza 0;\n"
        "    }\n"
        "    afiseaza(primulMare([1, 6, 8]));\n"
        "sfarsit\n";
}

void verificaTokenuriNoi() {
    Lexer lexer("pentru fiecare numar in numere");
    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul pentru fiecare nu produce erori");
    verifica(tokenuri.size() == 6,
             "numarul de tokenuri pentru fiecare");
    verifica(tokenuri[0].tip == TipToken::Pentru,
             "cuvantul pentru este recunoscut");
    verifica(tokenuri[1].tip == TipToken::Fiecare,
             "cuvantul fiecare este recunoscut");
    verifica(tokenuri[2].tip == TipToken::Identificator &&
                 tokenuri[2].text == "numar",
             "numele variabilei este recunoscut");
    verifica(tokenuri[3].tip == TipToken::In,
             "cuvantul in este recunoscut");
    verifica(tokenuri[4].tip == TipToken::Identificator &&
                 tokenuri[4].text == "numere",
             "colectia este recunoscuta");
}

void verificaBuclaValida() {
    const std::string sursa = sursaValida();
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "programul cu pentru fiecare se parseaza");

    auto* buclaNumere = dynamic_cast<PentruFiecare*>(
        program.instructiuni[2].get());
    verifica(buclaNumere != nullptr &&
                 buclaNumere->nume == "numar" &&
                 buclaNumere->corp.size() == 3,
             "prima bucla pentru fiecare este parsata");
    if (buclaNumere != nullptr) {
        verifica(dynamic_cast<ExpresieVariabila*>(
                     buclaNumere->colectie.get()) != nullptr,
                 "colectia este pastrata ca expresie");
    }

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "programul cu pentru fiecare este valid semantic");
    if (buclaNumere != nullptr) {
        verifica(buclaNumere->tipElement.tip == TipData::Intreg &&
                     !buclaNumere->tipElement.esteTablou,
                 "elementul tabloului simplu este de tip intreg");
    }

    auto* buclaMatrice = dynamic_cast<PentruFiecare*>(
        program.instructiuni[6].get());
    verifica(buclaMatrice != nullptr &&
                 buclaMatrice->nume == "rand" &&
                 buclaMatrice->tipElement.tip == TipData::Intreg &&
                 buclaMatrice->tipElement.esteTablou &&
                 buclaMatrice->tipElement.dimensiuniTablou == 1,
             "elementul matricei este un rand de intregi");

    auto* buclaLiterala = dynamic_cast<PentruFiecare*>(
        program.instructiuni[4].get());
    verifica(buclaLiterala != nullptr &&
                 buclaLiterala->tipElement.tip == TipData::Text &&
                 !buclaLiterala->tipElement.esteTablou,
             "elementul tabloului literal este de tip text");

    bool gasitBuclaSablon = false;
    for (const auto& functie : program.functii) {
        if (functie->nume != "sumaT") {
            continue;
        }
        for (const auto& instructiune : functie->corp) {
            auto* bucla = dynamic_cast<PentruFiecare*>(
                instructiune.get());
            if (bucla != nullptr &&
                bucla->nume == "element" &&
                bucla->tipElement.tipStructura == "T") {
                gasitBuclaSablon = true;
            }
        }
    }
    verifica(gasitBuclaSablon,
             "elementul tabloului sablon pastreaza tipul T");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(contine(cod, "    for (auto numar : numere) {\n"),
             "bucla peste tablou este generata");
    verifica(contine(cod, "            continue;\n"),
             "instructiunea continua este generata in bucla");
    verifica(contine(cod, "            break;\n"),
             "instructiunea opreste este generata in bucla");
    verifica(contine(
                 cod,
                 "    for (auto cuvant : "
                 "std::vector<std::string>{\"unu\", \"doi\"}) {\n"),
             "bucla peste tablou literal de texte este generata");
    verifica(contine(cod, "    for (auto rand : matrice) {\n") &&
                 contine(cod, "        for (auto valoare : rand) {\n"),
             "buclele imbricate peste matrice sunt generate");
    verifica(contine(cod, "std::vector<double> reale = {1, 2.5};") &&
                 contine(cod, "    for (auto numarReal : reale) {\n") &&
                 contine(cod,
                         "    for (auto numarReal : "
                         "std::vector<double>{1, 2.5}) {\n"),
             "listele numerice mixte sunt promovate la real");
    verifica(contine(cod, "    for (auto persoana : lista) {\n") &&
                 contine(cod, "std::cout << persoana.nume << '\\n';"),
             "bucla peste tablou de structuri este generata");
    verifica(contine(cod, "    for (auto element : v) {\n"),
             "bucla peste tablou sablon este generata");
    verifica(contine(cod, "    for (auto numar : v) {\n") &&
                 contine(cod, "return numar;"),
             "returneaza este generat in bucla pentru fiecare");
}

void verificaOptimizatorBucla() {
    Lexer lexer(
        "incepe\n"
        "    intreg a = 2;\n"
        "    intreg[] v = [1, 2];\n"
        "    pentru fiecare n in v {\n"
        "        intreg local = 3;\n"
        "        afiseaza(local + n);\n"
        "        afiseaza(a + n);\n"
        "    }\n"
        "    afiseaza(a);\n"
        "sfarsit\n");
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "programul optimizat cu pentru fiecare se parseaza");
    VerificatorSemantic verificator;
    verifica(verificator.verifica(program).empty(),
             "programul optimizat cu pentru fiecare este valid");
    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(contine(cod, "    for (auto n : v) {\n"),
             "optimizatorul pastreaza bucla pentru fiecare");
    verifica(contine(cod, "std::cout << (3 + n) << '\\n';"),
             "optimizatorul pliaza constantele locale din bucla");
    verifica(contine(cod, "std::cout << (a + n) << '\\n';"),
             "optimizatorul nu propaga constantele externe in bucla");
    verifica(contine(cod, "std::cout << a << '\\n';"),
             "optimizatorul invalideaza constantele dupa bucla");
}

void verificaEroriSemantice() {
    Lexer lexer(
        "incepe\n"
        "    intreg numar = 5;\n"
        "    pentru fiecare x in numar {\n"
        "        afiseaza(x);\n"
        "    }\n"
        "    pentru fiecare y in [] {\n"
        "        afiseaza(y);\n"
        "    }\n"
        "    intreg[] v = [1, 2];\n"
        "    pentru fiecare z in v {\n"
        "        afiseaza(z + \"a\");\n"
        "    }\n"
        "    afiseaza(z);\n"
        "    intreg[] gresit = [1, 2.5];\n"
        "    sablon T\n"
        "    functie intreg sumaT(T[] valori) {\n"
        "        intreg s = 0;\n"
        "        pentru fiecare element in valori {\n"
        "            s = s + element;\n"
        "        }\n"
        "        returneaza s;\n"
        "    }\n"
        "    afiseaza(sumaT([\"a\", \"b\"]));\n"
        "sfarsit\n");
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "programul cu erori pentru fiecare se parseaza");
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(contineEroare(
                 erori,
                 "bucla pentru fiecare necesita un tablou"),
             "colectia care nu este tablou este respinsa");
    verifica(contineEroare(
                 erori,
                 "nu se poate determina tipul elementelor tabloului"),
             "tabloul vid fara tip este respins");
    verifica(contineEroare(
                 erori,
                 "operatorul '+' nu este valid pentru tipurile "
                 "intreg si text"),
             "elementul are tipul corect in corpul buclei");
    verifica(contineEroare(
                 erori,
                 "variabila 'z' nu este declarata"),
             "variabila buclei nu este vizibila in afara ei");
    verifica(contineEroare(
                 erori,
                 "variabila 'gresit' este de tip intreg[], nu real[]"),
             "un tablou intreg nu accepta elemente reale");
    verifica(contineEroare(erori, "necesita numere"),
             "cerinta sablon se propaga prin bucla pentru fiecare");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe pentru fiecare sfarsit",
        "incepe pentru fiecare 1 in v {} sfarsit",
        "incepe pentru fiecare x v {} sfarsit",
        "incepe pentru fiecare x in sfarsit",
        "incepe pentru fiecare x in v sfarsit",
        "incepe pentru fiecare x in v { afiseaza(x) } sfarsit"
    };
    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida pentru fiecare produce eroare");
    }
}

} // namespace

int main() {
    verificaTokenuriNoi();
    verificaBuclaValida();
    verificaOptimizatorBucla();
    verificaEroriSemantice();
    verificaEroriSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile pentru fiecare au trecut.\n";
    return 0;
}


