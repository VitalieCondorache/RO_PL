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

std::string sursaSabloaneValide() {
    return
        "incepe\n"
        "clasa Persoana {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "    functie text descriere() {\n"
        "        returneaza nume;\n"
        "    }\n"
        "}\n"
        "sablon T\n"
        "functie T identitate(T x) {\n"
        "    returneaza x;\n"
        "}\n"
        "sablon T\n"
        "functie T dubluIdent(T x) {\n"
        "    returneaza identitate(x);\n"
        "}\n"
        "sablon T\n"
        "functie T adunaUnu(T x) {\n"
        "    returneaza x + 1;\n"
        "}\n"
        "sablon T\n"
        "functie logic maiMare(T a, T b) {\n"
        "    returneaza a > b;\n"
        "}\n"
        "sablon T\n"
        "functie T[] pereche(T a, T b) {\n"
        "    returneaza [a, b];\n"
        "}\n"
        "sablon T\n"
        "functie T primul(T[] v) {\n"
        "    returneaza v[0];\n"
        "}\n"
        "sablon T\n"
        "functie T citestePtr(T* p) {\n"
        "    returneaza *p;\n"
        "}\n"
        "sablon T\n"
        "functie text arata(T x) {\n"
        "    returneaza x.nume;\n"
        "}\n"
        "sablon T\n"
        "functie text spune(T x) {\n"
        "    returneaza x.descriere();\n"
        "}\n"
        "sablon T\n"
        "functie text cuArgs(T x) {\n"
        "    returneaza x.prelucra(1);\n"
        "}\n"
        "sablon A, B\n"
        "functie A primulDintre(A a, B b) {\n"
        "    returneaza a;\n"
        "}\n"
        "sablon T\n"
        "functie T cuPersoana(Persoana p, T x) {\n"
        "    afiseaza(p.nume);\n"
        "    returneaza x;\n"
        "}\n"
        "sablon T\n"
        "clasa Cutie {\n"
        "    T valoare;\n"
        "    functie T obtine() {\n"
        "        returneaza valoare;\n"
        "    }\n"
        "    functie T dublu() {\n"
        "        returneaza obtine();\n"
        "    }\n"
        "    functie nimic pune(T v) {\n"
        "        valoare = v;\n"
        "    }\n"
        "    functie Cutie<T> copie() {\n"
        "        returneaza {valoare};\n"
        "    }\n"
        "}\n"
        "sablon T\n"
        "clasa Cutie2 {\n"
        "    Cutie<T> interior;\n"
        "}\n"
        "sablon T\n"
        "clasa CutiePtr {\n"
        "    T* ptr;\n"
        "}\n"
        "sablon T\n"
        "clasa Lista {\n"
        "    T[] elemente;\n"
        "    functie intreg numar() {\n"
        "        returneaza elemente.lungime();\n"
        "    }\n"
        "}\n"
        "sablon T, U\n"
        "clasa Pereche {\n"
        "    T primul;\n"
        "    U alDoilea;\n"
        "    functie T obtinePrimul() {\n"
        "        returneaza primul;\n"
        "    }\n"
        "}\n"
        "sablon T\n"
        "functie Cutie<T> faCutie(T x) {\n"
        "    returneaza {x};\n"
        "}\n"
        "sablon T\n"
        "functie T scoate(Cutie<T> c) {\n"
        "    returneaza c.valoare;\n"
        "}\n"
        "Persoana p = {\"Ana\", 20};\n"
        "intreg[] valori = [1, 2, 3];\n"
        "intreg numar = 5;\n"
        "intreg* ptr = &numar;\n"
        "afiseaza(identitate(42));\n"
        "afiseaza(identitate(\"Ana\"));\n"
        "afiseaza(\"Salut \" + identitate(\"Ana\"));\n"
        "intreg[] copie = identitate([1, 2]);\n"
        "afiseaza(copie.lungime());\n"
        "afiseaza(dubluIdent(5));\n"
        "afiseaza(adunaUnu(4));\n"
        "daca (maiMare(3, 2)) {\n"
        "    afiseaza(1);\n"
        "}\n"
        "intreg[] per = pereche(1, 2);\n"
        "afiseaza(per.lungime());\n"
        "afiseaza(primul(valori));\n"
        "afiseaza(citestePtr(ptr));\n"
        "afiseaza(arata(p));\n"
        "afiseaza(spune(p));\n"
        "afiseaza(primulDintre(7, \"x\"));\n"
        "Persoana po = {\"Ion\", 40};\n"
        "afiseaza(cuPersoana(po, 9));\n"
        "Cutie<intreg> c = {7};\n"
        "afiseaza(c.valoare);\n"
        "afiseaza(c.obtine());\n"
        "afiseaza(c.dublu());\n"
        "c.pune(9);\n"
        "afiseaza(c.obtine());\n"
        "Cutie<intreg> c3 = faCutie(11);\n"
        "afiseaza(c3.obtine());\n"
        "Cutie<intreg> c4 = c.copie();\n"
        "afiseaza(c4.valoare);\n"
        "afiseaza(scoate(c));\n"
        "Cutie2<intreg> c2 = {c};\n"
        "afiseaza(c2.interior.valoare);\n"
        "CutiePtr<intreg> cp = {&numar};\n"
        "afiseaza(*cp.ptr);\n"
        "Lista<intreg> l = {[1, 2]};\n"
        "afiseaza(l.numar());\n"
        "l.elemente.adauga(3);\n"
        "afiseaza(l.elemente.lungime());\n"
        "Pereche<intreg, text> pereche2 = {1, \"unu\"};\n"
        "afiseaza(pereche2.alDoilea);\n"
        "afiseaza(pereche2.obtinePrimul());\n"
        "Cutie<intreg> inner = {5};\n"
        "Cutie<Cutie<intreg>> outer = {inner};\n"
        "afiseaza(outer.valoare.valoare);\n"
        "sfarsit";
}

void verificaSabloaneValide() {
    const std::string sursa = sursaSabloaneValide();
    Lexer lexer(sursa);
    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul sabloanelor nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul sabloanelor nu produce erori");
    verifica(program.functii.size() == 14,
             "functiile sablon sunt parsate");
    verifica(program.functii[0]->sabloane.size() == 1 &&
                 program.functii[0]->sabloane[0] == "T",
             "parametrul sablon al functiei este pastrat");
    verifica(program.functii[10]->sabloane.size() == 2 &&
                 program.functii[10]->sabloane[1] == "B",
             "ambii parametri sablon sunt pastrati");
    verifica(program.structuri.size() == 6,
             "clasele sablon sunt parsate");
    verifica(program.structuri[1]->sabloane.size() == 1 &&
                 program.structuri[1]->sabloane[0] == "T",
             "parametrul sablon al clasei este pastrat");
    verifica(program.structuri[5]->sabloane.size() == 2,
             "clasa cu doi parametri sablon este parsata");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "sabloanele valide nu produc erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("template <typename T>\nT identitate(T x);") !=
                 std::string::npos,
             "prototipul functiei sablon este generat");
    verifica(cod.find("template <typename T>\nT identitate(T x) {") !=
                 std::string::npos,
             "definitia functiei sablon este generata");
    verifica(cod.find("template <typename A, typename B>\nA primulDintre(A a, B b);") !=
                 std::string::npos,
             "functia cu doi parametri sablon este generata");
    verifica(cod.find("template <typename T>\nstruct Cutie {") !=
                 std::string::npos,
             "clasa sablon este generata");
    verifica(cod.find("template <typename T, typename U>\nstruct Pereche {") !=
                 std::string::npos,
             "clasa cu doi parametri sablon este generata");
    verifica(cod.find("template <typename T>\nT Cutie<T>::obtine() {") !=
                 std::string::npos,
             "metoda clasei sablon este generata");
    verifica(cod.find("template <typename T>\nCutie<T> Cutie<T>::copie() {") !=
                 std::string::npos,
             "metoda care returneaza clasa sablon este generata");
    verifica(cod.find("Cutie<int> c = {7};") != std::string::npos,
             "instantierea clasei sablon este generata");
    verifica(cod.find("Pereche<int, std::string> pereche2 = {1, \"unu\"};") !=
                 std::string::npos,
             "instantierea cu doi parametri este generata");
    verifica(cod.find("Cutie<Cutie<int>> outer = {inner};") !=
                 std::string::npos,
             "instantierea imbricata este generata");
    verifica(cod.find("    c.pune(9);\n") != std::string::npos,
             "apelul metodei generice este generat");
    verifica(cod.find("std::vector<int> per = pereche<int>(1, 2);") !=
                 std::string::npos,
             "apelul functiei sablon cu tablou este generat");
    verifica(cod.find("return x.nume;") != std::string::npos,
             "accesul la membru pe un tip sablon este generat");
    verifica(cod.find("return identitate<T>(x);") != std::string::npos,
             "apelul unei functii sablon din alta functie sablon este generat");
    verifica(cod.find("Cutie<int> c3 = faCutie<int>(11);") !=
                 std::string::npos,
             "functia sablon care returneaza o clasa sablon este generata");
    verifica(cod.find("identitate<int>(42)") != std::string::npos,
             "argumentul sablon dedus este generat explicit");
    verifica(cod.find("identitate<std::string>(\"Ana\")") !=
                 std::string::npos,
             "argumentul sablon text este generat explicit");
    verifica(cod.find("(\"Salut \" + identitate<std::string>(\"Ana\"))") !=
                 std::string::npos,
             "textul sablon este generat pentru concatenare");
    verifica(cod.find("std::vector<int> copie = "
                      "identitate<std::vector<int>>({1, 2});") !=
                 std::string::npos,
             "argumentul sablon tablou este generat explicit");
    verifica(cod.find("primulDintre<int, std::string>(7, \"x\")") !=
                 std::string::npos,
             "ambii parametri sablon dedusi sunt generati");
}

void verificaTokenSablon() {
    Lexer lexer("sablon");
    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul cuvantului sablon nu produce erori");
    verifica(tokenuri[0].tip == TipToken::Sablon,
             "cuvantul sablon este recunoscut");
}

void verificaEroriSabloane() {
    Lexer lexer(
        "incepe\n"
        "sablon T, T\n"
        "functie T dubluSablon(T x) {\n"
        "    returneaza x;\n"
        "}\n"
        "sablon Cutie\n"
        "clasa Cutie {\n"
        "    intreg x;\n"
        "}\n"
        "sablon T\n"
        "clasa Generica {\n"
        "    T valoare;\n"
        "    T<intreg> gresit;\n"
        "    functie T obtine() {\n"
        "        returneaza valoare;\n"
        "    }\n"
        "}\n"
        "clasa MostenitorGeneric mosteneste Generica {\n"
        "    intreg a;\n"
        "}\n"
        "sablon T\n"
        "clasa SablonCuBaza mosteneste Cutie {\n"
        "    intreg b;\n"
        "}\n"
        "sablon T\n"
        "clasa Greseala {\n"
        "    Lipsa camp;\n"
        "}\n"
        "sablon T\n"
        "functie T lipsaParam(Lipsa p) {\n"
        "    returneaza p;\n"
        "}\n"
        "sablon T\n"
        "functie Lipsa returLipsa(T x) {\n"
        "    returneaza x;\n"
        "}\n"
        "sablon T\n"
        "clasa Cutie2 {\n"
        "    T valoare;\n"
        "    functie T obtine() {\n"
        "        returneaza valoare;\n"
        "    }\n"
        "    functie nimic pune(T v) {\n"
        "        valoare = v;\n"
        "    }\n"
        "}\n"
        "clasa NeGenerica {\n"
        "    intreg x;\n"
        "}\n"
        "sablon T\n"
        "functie T zero() {\n"
        "    returneaza 0;\n"
        "}\n"
        "sablon T\n"
        "functie T[] doua(T[] v) {\n"
        "    returneaza v;\n"
        "}\n"
        "sablon T\n"
        "functie Cutie2<T> faGoala() {\n"
        "    returneaza {0};\n"
        "}\n"
        "sablon T\n"
        "functie T identitate(T x) {\n"
        "    returneaza x;\n"
        "}\n"
        "Cutie faraArgs = {1};\n"
        "Cutie2<intreg, text> preaMulte = {1};\n"
        "NeGenerica<intreg> cuArg = {1};\n"
        "Cutie2<Lipsa> argLipsa = {1};\n"
        "afiseaza(zero());\n"
        "afiseaza(faGoala());\n"
        "afiseaza(doua(5));\n"
        "afiseaza(identitate(1, 2));\n"
        "Cutie2<intreg> g1 = {\"x\"};\n"
        "Cutie2<intreg> g2 = {1, 2};\n"
        "Cutie2<intreg> c = {1};\n"
        "c.pune(\"x\");\n"
        "c.obtine(1);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de sabloane nu produce erori");
    verifica(contineEroare(erori,
                          "parametrul sablon 'T' este declarat de doua ori"),
             "parametrul sablon duplicat este raportat");
    verifica(contineEroare(erori,
                          "sablonul 'Cutie' are acelasi nume ca structura"),
             "sablonul cu numele structurii este raportat");
    verifica(contineEroare(erori,
                          "sablonul 'T' nu poate avea argumente sablon"),
             "argumentele pe un tip sablon sunt respinse");
    verifica(contineEroare(erori,
                          "mostenirea de la clasa sablon 'Generica' nu este suportata"),
             "mostenirea de la clasa sablon este respinsa");
    verifica(contineEroare(erori,
                          "clasa sablon 'SablonCuBaza' nu poate mosteni"),
             "clasa sablon nu poate mosteni");
    verifica(contineEroare(erori,
                          "structura 'Lipsa' nu este declarata"),
             "structura lipsa din sabloane este raportata");
    verifica(contineEroare(erori,
                          "structura 'Cutie' asteapta 1 argument sablon"),
             "clasa sablon folosita fara argumente este raportata");
    verifica(contineEroare(erori,
                          "structura 'NeGenerica' asteapta 0 argumente sablon"),
             "clasa negenerica folosita cu argumente este raportata");
    verifica(contineEroare(erori,
                          "nu se pot deduce argumentele sablon pentru functia 'zero'"),
             "deducerea imposibila este raportata");
    verifica(contineEroare(erori,
                          "nu se pot deduce argumentele sablon pentru functia 'faGoala'"),
             "deducerea imbricata imposibila este raportata");
    verifica(contineEroare(erori,
                          "argumentul 1 este de tip intreg, se astepta intreg[]"),
             "tipul argumentului sablon este verificat");
    verifica(contineEroare(erori,
                          "functia 'identitate' asteapta 1 argument"),
             "numarul de argumente sablon este verificat");
    verifica(contineEroare(erori,
                          "campul 'valoare' este de tip intreg, nu text"),
             "tipul campului instantiat este verificat");
    verifica(contineEroare(erori,
                          "initializarea structurii 'Cutie2' necesita 1 valori"),
             "numarul de valori pentru clasa sablon este verificat");
    verifica(contineEroare(erori,
                          "argumentul 1 este de tip text, se astepta intreg"),
             "tipul argumentului metodei generice este verificat");
    verifica(contineEroare(erori,
                          "metoda 'obtine' asteapta 0 argumente"),
             "numarul de argumente ale metodei generice este verificat");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe sablon {} sfarsit",
        "incepe sablon T, {} sfarsit",
        "incepe sablon T intreg x = 1; sfarsit",
        "incepe sablon T functie } sfarsit",
        "incepe sablon T clasa {} sfarsit",
        "incepe Cutie<> c = {1}; sfarsit",
        "incepe Cutie<intreg c = {1}; sfarsit",
        "incepe Cutie<intreg,> c = {1}; sfarsit",
        "incepe sablon T clasa C { T } sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida a sabloanelor produce eroare");
    }
}

} // namespace

int main() {
    verificaSabloaneValide();
    verificaTokenSablon();
    verificaEroriSabloane();
    verificaEroriSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile sabloanelor au trecut.\n";
    return 0;
}



