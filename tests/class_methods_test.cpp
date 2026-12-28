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

void verificaMetodeValide() {
    Lexer lexer(
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "    functie nimic salut() {\n"
        "        afiseaza(\"Salut \" + nume);\n"
        "    }\n"
        "    functie intreg aniPanaLa(intreg an) {\n"
        "        returneaza an - varsta;\n"
        "    }\n"
        "    functie intreg aduna2(intreg a, intreg b) {\n"
        "        returneaza a + b;\n"
        "    }\n"
        "    functie intreg fact(intreg n) {\n"
        "        daca (n <= 1) {\n"
        "            returneaza 1;\n"
        "        }\n"
        "        returneaza n * fact(n - 1);\n"
        "    }\n"
        "    functie intreg dubluFact(intreg n) {\n"
        "        returneaza fact(n) * 2;\n"
        "    }\n"
        "    functie nimic schimba(text numeNou) {\n"
        "        nume = numeNou;\n"
        "    }\n"
        "    functie Persoana copie() {\n"
        "        returneaza {nume, varsta};\n"
        "    }\n"
        "    functie intreg compara(Persoana alt) {\n"
        "        returneaza varsta - alt.varsta;\n"
        "    }\n"
        "    functie intreg cuAjutor(intreg x) {\n"
        "        returneaza ajutor(x);\n"
        "    }\n"
        "}\n"
        "functie intreg ajutor(intreg x) {\n"
        "    returneaza x + 1;\n"
        "}\n"
        "functie Persoana crea() {\n"
        "    returneaza {\"Eva\", 30};\n"
        "}\n"
        "functie intreg foloseste(Persoana q) {\n"
        "    returneaza q.aniPanaLa(2026);\n"
        "}\n"
        "Persoana p = {\"Ana\", 20};\n"
        "p.salut();\n"
        "afiseaza(p.aniPanaLa(2026));\n"
        "afiseaza(p.aduna2(1, 2));\n"
        "afiseaza(p.fact(5));\n"
        "afiseaza(p.dubluFact(3));\n"
        "p.schimba(\"Bob\");\n"
        "afiseaza(p.nume);\n"
        "Persoana p2 = p.copie();\n"
        "afiseaza(p2.nume);\n"
        "afiseaza(p.compara(p2));\n"
        "afiseaza((p).aniPanaLa(2027));\n"
        "afiseaza(crea().aniPanaLa(2027));\n"
        "intreg ani = p.aniPanaLa(2030);\n"
        "afiseaza(ani);\n"
        "afiseaza(p.cuAjutor(4));\n"
        "afiseaza(foloseste(p));\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul metodelor nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul metodelor nu produce erori");
    verifica(program.structuri.size() == 1,
             "clasa cu metode este parsata");
    verifica(program.structuri[0]->metode.size() == 9,
             "toate metodele sunt parsate");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "metodele valide nu produc erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("struct Persoana {") != std::string::npos,
             "clasa este generata");
    verifica(cod.find("    void salut();\n") != std::string::npos,
             "metoda este declarata in structura");
    verifica(cod.find("    int aniPanaLa(int an);\n") !=
                 std::string::npos,
             "metoda cu parametru este declarata");
    verifica(cod.find("void Persoana::salut() {") !=
                 std::string::npos,
             "metoda este definita in afara structurii");
    verifica(cod.find("int Persoana::aniPanaLa(int an) {") !=
                 std::string::npos,
             "semnatura metodei este generata");
    verifica(cod.find("int Persoana::aduna2(int a, int b) {") !=
                 std::string::npos,
             "metoda cu doi parametri este generata");
    verifica(cod.find("    p.salut();\n") != std::string::npos,
             "apelul metodei ca instructiune este generat");
    verifica(cod.find("std::cout << p.aniPanaLa(2026)") !=
                 std::string::npos,
             "apelul metodei din expresie este generat");
    verifica(cod.find("p.aduna2(1, 2)") != std::string::npos,
             "argumentele metodei sunt generate");
    verifica(cod.find("fact((n - 1))") != std::string::npos,
             "recursivitatea metodei este generata");
    verifica(cod.find("return ajutor(x);") != std::string::npos,
             "metoda poate apela o functie globala");
    verifica(cod.find("crea().aniPanaLa(2027)") !=
                 std::string::npos,
             "metoda poate fi apelata pe rezultatul unei functii");
    verifica(cod.find("std::cout << p.aniPanaLa(2027)") !=
                 std::string::npos,
             "metoda poate fi apelata pe o expresie intre paranteze");
    verifica(cod.find("Persoana p2 = p.copie();") !=
                 std::string::npos,
             "metoda poate returna o structura");
}

void verificaCodExact() {
    Lexer lexer(
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    functie nimic salut() {\n"
        "        afiseaza(nume);\n"
        "    }\n"
        "}\n"
        "Persoana p = {\"Ana\"};\n"
        "p.salut();\n"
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
        "struct Persoana {\n"
        "    std::string nume;\n"
        "    void salut();\n"
        "};\n\n"
        "void Persoana::salut() {\n"
        "    std::cout << nume << '\\n';\n"
        "}\n\n"
        "int main() {\n"
        "    Persoana p = {\"Ana\"};\n"
        "    p.salut();\n"
        "    return 0;\n"
        "}\n";

    verifica(parser.erori().empty(),
             "parserul clasei simple nu produce erori");
    verifica(cod == asteptat, "codul metodei este exact");
}

void verificaApelMetodaCaInstructiune() {
    Lexer lexer(
        "incepe\n"
        "clasa P {\n"
        "    intreg x;\n"
        "    functie nimic f() {}\n"
        "}\n"
        "P p = {1};\n"
        "p.f();\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(),
             "apelul metodei ca instructiune este parsat");
    verifica(program.instructiuni.size() == 2,
             "programul contine declararea si apelul");
    auto* apel =
        dynamic_cast<ApelFunctieInstr*>(program.instructiuni[1].get());
    verifica(apel != nullptr,
             "a doua instructiune este apel de functie");
    if (apel != nullptr) {
        auto* metoda =
            dynamic_cast<ExpresieApelMetoda*>(apel->expresie.get());
        verifica(metoda != nullptr,
                 "apelul contine o metoda");
        if (metoda != nullptr) {
            verifica(metoda->nume == "f",
                     "numele metodei este corect");
        }
    }
}

void verificaEroriSemantice() {
    Lexer lexer(
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "    functie nimic salut() {}\n"
        "    functie nimic nume() {}\n"
        "    functie nimic Persoana() {}\n"
        "    functie intreg g(intreg a, intreg a) {\n"
        "        returneaza a;\n"
        "    }\n"
        "    functie intreg unu(intreg x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    functie nimic dubla() {}\n"
        "    functie nimic dubla() {}\n"
        "    functie intreg fara() {\n"
        "        intreg x = 1;\n"
        "    }\n"
        "    functie intreg pLipsa(Lipsa p) {\n"
        "        returneaza 1;\n"
        "    }\n"
        "    functie Lipsa rLipsa() {\n"
        "        returneaza {};\n"
        "    }\n"
        "    functie nimic apelLipsa() {\n"
        "        lipsa();\n"
        "    }\n"
        "    functie intreg apelMulte() {\n"
        "        returneaza g(1, 2, 3);\n"
        "    }\n"
        "    functie intreg apelZero() {\n"
        "        returneaza unu();\n"
        "    }\n"
        "    functie intreg apelTip() {\n"
        "        returneaza g(\"x\", 2);\n"
        "    }\n"
        "}\n"
        "Persoana p = {\"Ana\", 20};\n"
        "intreg x = 5;\n"
        "x.salut(1);\n"
        "Lipsa nec = {};\n"
        "nec.metoda(2);\n"
        "p.varsta();\n"
        "p.lipsa(4);\n"
        "text t = p.salut;\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de metode nu produce erori");
    verifica(contineEroare(erori,
                          "membrul 'nume' este declarat de doua ori"),
             "campul si metoda cu acelasi nume sunt respinse");
    verifica(contineEroare(erori,
                          "metoda 'Persoana' are acelasi nume ca structura"),
             "metoda cu numele structurii este respinsa");
    verifica(contineEroare(erori,
                          "parametrul 'a' este declarat de doua ori"),
             "parametrul duplicat al metodei este respins");
    verifica(contineEroare(erori,
                          "metoda 'dubla' este declarata de doua ori"),
             "metoda duplicata este respinsa");
    verifica(contineEroare(erori,
                          "metoda 'fara' nu returneaza o valoare"),
             "metoda fara returnare este respinsa");
    verifica(contineEroare(erori,
                          "structura 'Lipsa' nu este declarata"),
             "structura lipsa din semnaturi este raportata");
    verifica(contineEroare(erori,
                          "functia 'lipsa' nu este declarata"),
             "functia lipsa apelata din metoda este raportata");
    verifica(contineEroare(erori,
                          "metoda 'g' asteapta 2 argumente"),
             "numarul prea mare de argumente este raportat");
    verifica(contineEroare(erori,
                          "metoda 'unu' asteapta 1 argument"),
             "numarul prea mic de argumente este raportat");
    verifica(contineEroare(erori,
                          "argumentul 1 este de tip text, se astepta intreg"),
             "tipul argumentului metodei este verificat");
    verifica(contineEroare(erori,
                          "metoda poate fi apelata numai pe o structura"),
             "apelul pe un intreg este respins");
    verifica(contineEroare(erori,
                          "structura 'Lipsa' nu este declarata"),
             "apelul pe o structura lipsa este raportat");
    verifica(contineEroare(erori,
                          "membrul 'varsta' este un camp, nu o metoda"),
             "apelul unui camp ca metoda este respins");
    verifica(contineEroare(erori,
                          "structura 'Persoana' nu are metoda 'lipsa'"),
             "metoda inexistenta este raportata");
    verifica(contineEroare(erori,
                          "membrul 'salut' este o metoda si trebuie apelata"),
             "metoda folosita ca valoare este respinsa");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe f().nume; sfarsit",
        "incepe clasa P { functie } sfarsit",
        "incepe clasa P { intreg x; functie nimic f() { afiseaza(1); } sfarsit",
        "incepe clasa P { intreg x functie } sfarsit",
        "incepe p.salut sfarsit",
        "incepe p.salut(1 sfarsit",
        "incepe p.(1); sfarsit",
        "incepe x; sfarsit",
        "incepe p.nume = 1 sfarsit",
        "incepe clasa P { functie intreg f(intreg) {} } sfarsit",
        "incepe clasa P { functie nimic f() { returneaza } sfarsit",
        "incepe clasa P { functie nimic f() } sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida a metodelor produce eroare");
    }
}

void verificaApelInLant() {
    Lexer lexer(
        "incepe\n"
        "clasa P {\n"
        "    intreg x;\n"
        "    functie nimic arata() {\n"
        "        afiseaza(x);\n"
        "    }\n"
        "    functie P copie() {\n"
        "        returneaza {x};\n"
        "    }\n"
        "}\n"
        "functie P crea() {\n"
        "    returneaza {1};\n"
        "}\n"
        "crea().arata();\n"
        "P p = {2};\n"
        "p.copie().arata();\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "apelurile in lant ca instructiuni sunt parsate");
    verifica(program.instructiuni.size() == 3,
             "programul contine declaratia si apelurile in lant");
    auto* apel =
        dynamic_cast<ApelFunctieInstr*>(program.instructiuni[0].get());
    verifica(apel != nullptr,
             "primul apel in lant este instructiune");
    if (apel != nullptr) {
        auto* metoda =
            dynamic_cast<ExpresieApelMetoda*>(apel->expresie.get());
        verifica(metoda != nullptr, "primul apel este metoda");
        if (metoda != nullptr) {
            verifica(dynamic_cast<ExpresieApelFunctie*>(
                         metoda->baza.get()) != nullptr,
                     "metoda este apelata pe rezultatul unei functii");
        }
    }
    verifica(dynamic_cast<ApelFunctieInstr*>(
                 program.instructiuni[2].get()) != nullptr,
             "lantul de metode pe variabila este instructiune");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "apelurile in lant valide nu produc erori semantice");
}

void verificaMetodaInStructura() {
    Lexer lexer(
        "incepe\n"
        "structura Punct {\n"
        "    intreg x;\n"
        "    functie intreg dublu() {\n"
        "        returneaza x * 2;\n"
        "    }\n"
        "}\n"
        "Punct p = {4};\n"
        "afiseaza(p.dublu());\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "structura cu metoda este parsata");
    verifica(erori.empty(),
             "structura cu metoda este valida");
}

} // namespace

int main() {
    verificaMetodeValide();
    verificaCodExact();
    verificaApelMetodaCaInstructiune();
    verificaEroriSemantice();
    verificaEroriSintaxa();
    verificaApelInLant();
    verificaMetodaInStructura();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile metodelor de clasa au trecut.\n";
    return 0;
}



