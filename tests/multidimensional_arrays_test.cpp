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

void verificaMatriceValida() {
    Lexer lexer(
        "incepe\n"
        "    intreg[][] matrice = [[1, 2], [3, 4]];\n"
        "    afiseaza(matrice.lungime());\n"
        "    afiseaza(matrice[0].lungime());\n"
        "    afiseaza(matrice[1][0]);\n"
        "    matrice[0][1] = 9;\n"
        "    afiseaza(matrice[0][1]);\n"
        "    intreg[][] goala = [];\n"
        "    afiseaza(goala.lungime());\n"
        "    intreg[] rand = [5, 6];\n"
        "    goala.adauga(rand);\n"
        "    goala.adauga([7, 8]);\n"
        "    goala.insereaza(0, rand);\n"
        "    afiseaza(goala.lungime());\n"
        "    afiseaza(goala.ultimul()[1]);\n"
        "    afiseaza(goala[0][0]);\n"
        "    goala.sterge();\n"
        "    afiseaza(goala.lungime());\n"
        "    functie intreg suma2(intreg[][] m) {\n"
        "        intreg s = 0;\n"
        "        intreg i = 0;\n"
        "        cat timp (i < m.lungime()) {\n"
        "            intreg j = 0;\n"
        "            cat timp (j < m[i].lungime()) {\n"
        "                s = s + m[i][j];\n"
        "                j = j + 1;\n"
        "            }\n"
        "            i = i + 1;\n"
        "        }\n"
        "        returneaza s;\n"
        "    }\n"
        "    afiseaza(suma2(matrice));\n"
        "    functie intreg[][] copie(intreg[][] m) {\n"
        "        returneaza m;\n"
        "    }\n"
        "    intreg[][] m2 = copie(matrice);\n"
        "    afiseaza(m2[0][0]);\n"
        "    clasa Tabel {\n"
        "        intreg[][] date;\n"
        "    }\n"
        "    Tabel t = {matrice};\n"
        "    afiseaza(t.date[1][1]);\n"
        "    text[] cuvinte = [];\n"
        "    afiseaza(cuvinte.lungime());\n"
        "    afiseaza(suma2([]));\n"
        "    sablon T\n"
        "    functie intreg numara(T[] v) {\n"
        "        returneaza v.lungime();\n"
        "    }\n"
        "    afiseaza(numara(matrice));\n"
        "    sablon T\n"
        "    functie intreg numara2(T[][] m) {\n"
        "        returneaza m.lungime();\n"
        "    }\n"
        "    afiseaza(numara2(matrice));\n"
        "    sablon T\n"
        "    functie T[] pereche(T a, T b) {\n"
        "        returneaza [a, b];\n"
        "    }\n"
        "    intreg[][] per = pereche([1, 2], [3, 4]);\n"
        "    afiseaza(per[1][0]);\n"
        "    intreg[][][] cub = [];\n"
        "    afiseaza(cub.lungime());\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul matricelor nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul matricelor nu produce erori");
    verifica(program.functii.size() == 5,
             "functiile programului sunt parsate");
    verifica(program.structuri.size() == 1,
             "clasa Tabel este parsata");

    auto* declarare = dynamic_cast<Declarare*>(
        program.instructiuni[0].get());
    verifica(declarare != nullptr &&
                 declarare->tip.esteTablou &&
                 declarare->tip.dimensiuniTablou == 2,
             "declaratia pastreaza doua dimensiuni");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "matricea valida nu produce erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find(
                 "std::vector<std::vector<int>> matrice = "
                 "{{1, 2}, {3, 4}};") != std::string::npos,
             "matricea este generata");
    verifica(cod.find("std::cout << static_cast<int>(matrice[0].size())") !=
                 std::string::npos,
             "lungimea randului este generata");
    verifica(cod.find("std::cout << matrice[1][0]") !=
                 std::string::npos,
             "indexarea dubla este generata");
    verifica(cod.find("std::vector<std::vector<int>> goala = {};") !=
                 std::string::npos,
             "matricea vida este generata");
    verifica(cod.find("goala.push_back(rand);") != std::string::npos,
             "adaugarea unui rand este generata");
    verifica(cod.find("goala.push_back({7, 8});") !=
                 std::string::npos,
             "adaugarea unui rand literal este generata");
    verifica(cod.find("[&]() { auto&& t = goala; "
                      "t.insert(t.begin() + (0), rand); }();") !=
                 std::string::npos,
             "inserarea unui rand este generata");
    verifica(cod.find("goala.back()[1]") != std::string::npos,
             "ultimul rand indexat este generat");
    verifica(cod.find("int suma2(std::vector<std::vector<int>> m)") !=
                 std::string::npos,
             "parametrul matrice este generat");
    verifica(cod.find(
                 "std::vector<std::vector<int>> copie("
                 "std::vector<std::vector<int>> m)") !=
                 std::string::npos,
             "returul matrice este generat");
    verifica(cod.find("std::vector<std::vector<int>> date;") !=
                 std::string::npos,
             "campul matrice este generat");
    verifica(cod.find("std::vector<std::string> cuvinte = {};") !=
                 std::string::npos,
             "tabloul vid cu alt tip este generat");
    verifica(cod.find("suma2({})") != std::string::npos,
             "apelul cu tablou vid este generat");
    verifica(cod.find("numara<std::vector<int>>(matrice)") !=
                 std::string::npos,
             "functia sablon primeste matricea");
    verifica(cod.find("numara2<int>(matrice)") != std::string::npos,
             "functia sablon cu doua dimensiuni primeste matricea");
    verifica(cod.find(
                 "std::vector<std::vector<int>> per = "
                 "pereche<std::vector<int>>({1, 2}, {3, 4});") !=
                 std::string::npos,
             "sablonul cu tablouri imbricate este generat");
    verifica(cod.find(
                 "std::vector<std::vector<std::vector<int>>> cub = {};") !=
                 std::string::npos,
             "matricea cu trei dimensiuni este generata");
}

void verificaEroriSemantice() {
    Lexer lexer(
        "incepe\n"
        "    intreg[][] gresit = [[1, 2], 3];\n"
        "    intreg[] adanc = [[1, 2]];\n"
        "    intreg[][] mic = [1, 2];\n"
        "    intreg[][] m = [[1, 2]];\n"
        "    m.adauga(5);\n"
        "    m.insereaza(0, 5);\n"
        "    m[0] = 5;\n"
        "    intreg bad = m.ultimul();\n"
        "    intreg x = 5;\n"
        "    afiseaza(x[0][0]);\n"
        "    text t = text(m);\n"
        "    afiseaza(m[0][1]);\n"
        "    sablon T\n"
        "    functie intreg numara2(T[][] v) {\n"
        "        returneaza v.lungime();\n"
        "    }\n"
        "    afiseaza(numara2(5));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de matrice nu produce erori");
    verifica(contineEroare(
                 erori, "elementele tabloului au tipuri diferite"),
             "randurile cu tipuri diferite sunt respinse");
    verifica(contineEroare(
                 erori, "variabila 'adanc' este de tip intreg[], nu intreg[][]"),
             "adancimea prea mare este respinsa");
    verifica(contineEroare(
                 erori, "variabila 'mic' este de tip intreg[][], nu intreg[]"),
             "adancimea prea mica este respinsa");
    verifica(contineEroare(
                 erori,
                 "argumentul 1 este de tip intreg, se astepta intreg[]"),
             "adaugarea unei valori simple in matrice este respinsa");
    verifica(contineEroare(
                 erori,
                 "argumentul 2 este de tip intreg, se astepta intreg[]"),
             "inserarea unei valori simple in matrice este respinsa");
    verifica(contineEroare(
                 erori,
                 "destinatia atribuirii este de tip intreg[], nu intreg"),
             "atribuirea unui rand gresit este respinsa");
    verifica(contineEroare(
                 erori,
                 "variabila 'bad' este de tip intreg, nu intreg[]"),
             "ultimul rand nu poate fi pus intr-un intreg");
    verifica(contineEroare(
                 erori, "indexarea necesita un tablou sau pointer"),
             "indexarea unui intreg este respinsa");
    verifica(contineEroare(
                 erori, "conversia nu se poate aplica tipului intreg[][]"),
             "conversia unei matrice este respinsa");
    verifica(contineEroare(
                 erori,
                 "argumentul 1 este de tip intreg, se astepta intreg[][]"),
             "functia sablon cu doua dimensiuni verifica argumentul");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe intreg[][ x = []; sfarsit",
        "incepe intreg[]] x = []; sfarsit",
        "incepe intreg[][][ x = []; sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida de matrice produce eroare");
    }
}

} // namespace

int main() {
    verificaMatriceValida();
    verificaEroriSemantice();
    verificaEroriSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile tablourilor multidimensionale au trecut.\n";
    return 0;
}

