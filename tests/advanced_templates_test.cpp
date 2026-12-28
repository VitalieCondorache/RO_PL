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

bool parserAccepta(const std::string& sursa) {
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    parser.analizeaza();
    return parser.erori().empty();
}

std::vector<EroareSemantica> verificaSursaSemantica(
    const std::string& sursa) {
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "sursa de test se parseaza fara erori");
    VerificatorSemantic verificator;
    return verificator.verifica(program);
}

std::string sursaExpliciteValide() {
    return
        "incepe\n"
        "    sablon T\n"
        "    functie T identitate(T x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    sablon T, U\n"
        "    functie T primulDintre(T a, U b) {\n"
        "        returneaza a;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T primul(T[] v) {\n"
        "        returneaza v[0];\n"
        "    }\n"
        "    sablon T\n"
        "    clasa Cutie {\n"
        "        T valoare;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T scoate(Cutie<T> c) {\n"
        "        returneaza c.valoare;\n"
        "    }\n"
        "    identitate<intreg>(5);\n"
        "    afiseaza(identitate<intreg>(42));\n"
        "    afiseaza(identitate<text>(\"Ana\"));\n"
        "    afiseaza(primulDintre<text, intreg>(\"unu\", 1));\n"
        "    intreg[] valori = [3, 4];\n"
        "    afiseaza(primul<intreg>(valori));\n"
        "    Cutie<intreg> c = {7};\n"
        "    afiseaza(scoate<intreg>(c));\n"
        "    intreg a = 1;\n"
        "    intreg b = 2;\n"
        "    daca (a < b) {\n"
        "        afiseaza(\"mic\");\n"
        "    }\n"
        "    daca (a < 2 si b > a) {\n"
        "        afiseaza(a < b);\n"
        "    }\n"
        "    afiseaza(identitate<real>(1.5));\n"
        "sfarsit\n";
}

void verificaParsareApeluriExplicite() {
    verifica(parserAccepta(sursaExpliciteValide()),
             "apelurile sablon explicite se parseaza");
    verifica(parserAccepta(
                 "incepe\n"
                 "    sablon T\n"
                 "    clasa Cutie {\n"
                 "        T valoare;\n"
                 "    }\n"
                 "    sablon T\n"
                 "    functie T identitate(T x) {\n"
                 "        returneaza x;\n"
                 "    }\n"
                 "    Cutie<intreg> c = {5};\n"
                 "    afiseaza(identitate<Cutie<intreg>>(c).valoare);\n"
                 "sfarsit\n"),
             "tipurile sablon imbricate se parseaza in apeluri explicite");
    verifica(parserAccepta(
                 "incepe\n"
                 "    intreg a = 1;\n"
                 "    intreg b = 2;\n"
                 "    daca (a < b) {\n"
                 "        afiseaza(\"mic\");\n"
                 "    }\n"
                 "sfarsit\n"),
             "comparatia simpla nu este confundata cu un apel sablon");
    verifica(!parserAccepta(
                 "incepe\n"
                 "    intreg a = 1;\n"
                 "    intreg b = 2;\n"
                 "    intreg c = a < b > a;\n"
                 "sfarsit\n"),
             "un '>' fara paranteza nu este tratat ca apel sablon");
    verifica(!parserAccepta(
                 "incepe\n"
                 "    intreg a = 1;\n"
                 "    intreg b = 2;\n"
                 "    a < b;\n"
                 "sfarsit\n"),
             "o comparatie ca instructiune produce eroare de sintaxa");
}

void verificaApeluriExpliciteValide() {
    const std::string sursa = sursaExpliciteValide();
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "apelurile sablon explicite valide se parseaza");
    VerificatorSemantic verificator;
    const auto erori = verificator.verifica(program);
    verifica(erori.empty(),
             "apelurile sablon explicite valide nu au erori semantice");
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("identitate<int>(42)") != std::string::npos,
             "argumentul sablon explicit ajunge in codul generat");
    verifica(cod.find("primulDintre<std::string, int>(\"unu\", 1)") !=
                 std::string::npos,
             "argumentele sablon explicite multiple ajung in cod");
    verifica(cod.find("primul<int>(valori)") != std::string::npos,
             "argumentul sablon explicit pentru tablou ajunge in cod");
    verifica(cod.find("scoate<int>(c)") != std::string::npos,
             "argumentul sablon explicit pentru clasa ajunge in cod");
}

void verificaEroriApeluriExplicite() {
    const std::string sursa =
        "incepe\n"
        "    functie intreg f(intreg x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    clasa Simpla {\n"
        "        functie intreg alt() {\n"
        "            returneaza 1;\n"
        "        }\n"
        "        functie intreg m() {\n"
        "            returneaza alt<intreg>();\n"
        "        }\n"
        "    }\n"
        "    sablon T\n"
        "    functie T identitate(T x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    Simpla s = {};\n"
        "    afiseaza(f<intreg>(1));\n"
        "    afiseaza(identitate<intreg, text>(1));\n"
        "    afiseaza(identitate<intreg>(\"Ana\"));\n"
        "    afiseaza(identitate<Lipsa>(1));\n"
        "sfarsit\n";
    const auto erori = verificaSursaSemantica(sursa);
    verifica(contineEroare(erori,
                           "functia 'f' nu are parametri sablon"),
             "functia fara sabloane respinge argumentele explicite");
    verifica(contineEroare(erori,
                           "metoda 'alt' nu are parametri sablon"),
             "metoda fara sabloane respinge argumentele explicite");
    verifica(contineEroare(
                 erori,
                 "functia 'identitate' asteapta 1 argument sablon"),
             "numarul argumentelor sablon explicite este verificat");
    verifica(contineEroare(
                 erori,
                 "argumentul 1 este de tip text, se astepta intreg"),
             "argumentele functiei sunt verificate cu tipul explicit");
    verifica(contineEroare(erori,
                           "structura 'Lipsa' nu este declarata"),
             "tipul sablon explicit este verificat");
}


std::string sursaCapacitatiValide() {
    return
        "incepe\n"
        "    sablon T\n"
        "    functie T dubluT(T x) {\n"
        "        returneaza x * 2;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T dubluWrapper(T x) {\n"
        "        returneaza dubluT(x);\n"
        "    }\n"
        "    sablon T\n"
        "    functie T modT(T x) {\n"
        "        returneaza x % 2;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T adunaT(T a, T b) {\n"
        "        returneaza a + b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T plusCinci(T x) {\n"
        "        returneaza x + 5;\n"
        "    }\n"
        "    sablon T\n"
        "    functie text exclamareT(T x) {\n"
        "        returneaza x + \"!\";\n"
        "    }\n"
        "    sablon T\n"
        "    functie T plusLogicT(T x) {\n"
        "        returneaza x + adevarat;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic mareT(T a, T b) {\n"
        "        returneaza a > b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic pozitivT(T x) {\n"
        "        returneaza x > 0;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic egalT(T a, T b) {\n"
        "        returneaza a == b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic egalCuText(T x) {\n"
        "        returneaza x == \"da\";\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic egalCuLogic(T x) {\n"
        "        returneaza x == adevarat;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic siT(T a, T b) {\n"
        "        returneaza a si b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic nuT(T a) {\n"
        "        returneaza nu a;\n"
        "    }\n"
        "    sablon T\n"
        "    functie intreg primulT(T x) {\n"
        "        returneaza x[0];\n"
        "    }\n"
        "    clasa Persoana {\n"
        "        text nume;\n"
        "        functie text descriere() {\n"
        "            returneaza nume;\n"
        "        }\n"
        "    }\n"
        "    clasa Student mosteneste Persoana {\n"
        "        text scoala;\n"
        "    }\n"
        "    structura Punct {\n"
        "        intreg x;\n"
        "    }\n"
        "    sablon T\n"
        "    functie text arataT(T x) {\n"
        "        returneaza x.nume;\n"
        "    }\n"
        "    sablon T\n"
        "    functie text spuneT(T x) {\n"
        "        returneaza x.descriere();\n"
        "    }\n"
        "    sablon T\n"
        "    clasa Numaratoare {\n"
        "        T val;\n"
        "        functie T dublu() {\n"
        "            returneaza val * 2;\n"
        "        }\n"
        "    }\n"
        "    sablon T\n"
        "    clasa CutieNume {\n"
        "        T val;\n"
        "        functie text arata() {\n"
        "            returneaza val.nume;\n"
        "        }\n"
        "    }\n"
        "    Persoana p = {\"Ana\"};\n"
        "    Student s = {\"Ion\", \"Liceu\"};\n"
        "    afiseaza(dubluWrapper(5));\n"
        "    afiseaza(dubluT<real>(1.5) > 2.5);\n"
        "    afiseaza(modT(5));\n"
        "    afiseaza(adunaT(2, 3));\n"
        "    afiseaza(adunaT(\"a\", \"b\"));\n"
        "    afiseaza(plusCinci(4));\n"
        "    afiseaza(plusLogicT(4));\n"
        "    afiseaza(exclamareT(\"Ana\"));\n"
        "    afiseaza(mareT(3, 2));\n"
        "    afiseaza(mareT(\"a\", \"b\"));\n"
        "    afiseaza(pozitivT(3));\n"
        "    afiseaza(egalT(1, 1));\n"
        "    afiseaza(egalT(\"a\", \"a\"));\n"
        "    afiseaza(egalCuText(\"da\"));\n"
        "    afiseaza(egalCuLogic(adevarat));\n"
        "    afiseaza(siT(adevarat, fals));\n"
        "    afiseaza(nuT(adevarat));\n"
        "    intreg[] valori = [7, 8];\n"
        "    afiseaza(primulT(valori));\n"
        "    intreg numar = 9;\n"
        "    intreg* ptr = &numar;\n"
        "    afiseaza(primulT(ptr));\n"
        "    afiseaza(arataT(p));\n"
        "    afiseaza(spuneT(p));\n"
        "    afiseaza(spuneT(s));\n"
        "    Numaratoare<intreg> n = {6};\n"
        "    afiseaza(n.dublu());\n"
        "    CutieNume<Persoana> cn = {p};\n"
        "    afiseaza(cn.arata());\n"
        "sfarsit\n";
}

void verificaCapacitatiValide() {
    const auto erori =
        verificaSursaSemantica(sursaCapacitatiValide());
    verifica(erori.empty(),
             "instantierile valide respecta cerintele sabloanelor");
}


void verificaEroriCapacitati() {
    const std::string sursa =
        "incepe\n"
        "    sablon T\n"
        "    functie T dubluT(T x) {\n"
        "        returneaza x * 2;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T modT(T x) {\n"
        "        returneaza x % 2;\n"
        "    }\n"
        "    sablon T\n"
        "    functie text exclamareT(T x) {\n"
        "        returneaza x + \"!\";\n"
        "    }\n"
        "    sablon T\n"
        "    functie T plusLogicT(T x) {\n"
        "        returneaza x + adevarat;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T adunaT(T a, T b) {\n"
        "        returneaza a + b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic mareT(T a, T b) {\n"
        "        returneaza a > b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic pozitivT(T x) {\n"
        "        returneaza x > 0;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic egalT(T a, T b) {\n"
        "        returneaza a == b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic egalCuText(T x) {\n"
        "        returneaza x == \"da\";\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic egalCuLogic(T x) {\n"
        "        returneaza x == adevarat;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic siT(T a, T b) {\n"
        "        returneaza a si b;\n"
        "    }\n"
        "    sablon T\n"
        "    functie logic nuT(T a) {\n"
        "        returneaza nu a;\n"
        "    }\n"
        "    sablon T\n"
        "    functie intreg primulT(T x) {\n"
        "        returneaza x[0];\n"
        "    }\n"
        "    sablon T\n"
        "    functie text arataT(T x) {\n"
        "        returneaza x.nume;\n"
        "    }\n"
        "    sablon T\n"
        "    functie text spuneT(T x) {\n"
        "        returneaza x.descriere();\n"
        "    }\n"
        "    sablon T\n"
        "    clasa Numaratoare {\n"
        "        T val;\n"
        "        functie T dublu() {\n"
        "            returneaza val * 2;\n"
        "        }\n"
        "    }\n"
        "    structura P {\n"
        "        intreg x;\n"
        "    }\n"
        "    P p = {1};\n"
        "    afiseaza(dubluT(\"Ana\"));\n"
        "    afiseaza(dubluT<text>(\"Ana\"));\n"
        "    afiseaza(modT(\"Ana\"));\n"
        "    afiseaza(exclamareT(5));\n"
        "    afiseaza(plusLogicT(\"Ana\"));\n"
        "    afiseaza(adunaT(adevarat, fals));\n"
        "    afiseaza(mareT(adevarat, fals));\n"
        "    afiseaza(pozitivT(\"a\"));\n"
        "    afiseaza(egalT(p, p));\n"
        "    afiseaza(egalCuText(5));\n"
        "    afiseaza(egalCuLogic(1));\n"
        "    afiseaza(siT(1, 2));\n"
        "    afiseaza(nuT(5));\n"
        "    afiseaza(primulT(5));\n"
        "    afiseaza(arataT(5));\n"
        "    afiseaza(arataT(p));\n"
        "    afiseaza(spuneT(5));\n"
        "    afiseaza(spuneT(p));\n"
        "    Numaratoare<text> g = {\"x\"};\n"
        "sfarsit\n";
    const auto erori = verificaSursaSemantica(sursa);

    verifica(contineEroare(
                 erori,
                 "functia 'dubluT' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "cerinta de numere este verificata la instantiere");
    verifica(contineEroare(
                 erori,
                 "functia 'modT' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere intregi"),
             "cerinta de numere intregi este verificata");
    verifica(contineEroare(
                 erori,
                 "functia 'exclamareT' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita text"),
             "cerinta de text este verificata");
    verifica(contineEroare(
                 erori,
                 "functia 'adunaT' nu accepta tipul logic pentru "
                 "parametrul sablon 'T': necesita numere sau text"),
             "cerinta de numere sau text este verificata");
    verifica(contineEroare(
                 erori,
                 "functia 'mareT' nu accepta tipul logic pentru "
                 "parametrul sablon 'T': necesita valori ordonabile"),
             "cerinta de valori ordonabile este verificata");
    verifica(contineEroare(
                 erori,
                 "functia 'plusLogicT' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "adunarea cu logic cere numere");
    verifica(contineEroare(
                 erori,
                 "functia 'pozitivT' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "comparatia cu numar cere numere");
    verifica(contineEroare(
                 erori,
                 "functia 'egalT' nu accepta tipul P pentru "
                 "parametrul sablon 'T': necesita valori simple"),
             "cerinta de valori comparabile este verificata");
    verifica(contineEroare(
                 erori,
                 "functia 'egalCuText' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita text"),
             "comparatia cu text cere text");
    verifica(contineEroare(
                 erori,
                 "functia 'egalCuLogic' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita valori logic"),
             "comparatia cu logic cere valori logic");

    verifica(contineEroare(
                 erori,
                 "functia 'siT' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita valori logic"),
             "cerinta de valori logic este verificata la si");
    verifica(contineEroare(
                 erori,
                 "functia 'nuT' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita valori logic"),
             "cerinta de valori logic este verificata la nu");
    verifica(contineEroare(
                 erori,
                 "functia 'primulT' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita un tablou sau un "
                 "pointer"),
             "cerinta de indexare este verificata");
    verifica(contineEroare(
                 erori,
                 "functia 'arataT' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita o structura cu "
                 "campul 'nume'"),
             "cerinta de camp este verificata pentru non-structura");
    verifica(contineEroare(
                 erori,
                 "functia 'arataT' nu accepta tipul P pentru "
                 "parametrul sablon 'T': necesita o structura cu "
                 "campul 'nume'"),
             "cerinta de camp este verificata pentru structura fara camp");
    verifica(contineEroare(
                 erori,
                 "functia 'spuneT' nu accepta tipul intreg pentru "
                 "parametrul sablon 'T': necesita o structura cu "
                 "metoda 'descriere'"),
             "cerinta de metoda este verificata pentru non-structura");
    verifica(contineEroare(
                 erori,
                 "functia 'spuneT' nu accepta tipul P pentru "
                 "parametrul sablon 'T': necesita o structura cu "
                 "metoda 'descriere'"),
             "cerinta de metoda este verificata pentru structura fara "
             "metoda");
    verifica(contineEroare(
                 erori,
                 "clasa 'Numaratoare' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "cerintele clasei generice sunt verificate la instantiere");
}

void verificaEroriCapacitatiClasa() {
    const std::string sursa =
        "incepe\n"
        "    sablon T\n"
        "    clasa CutieNume {\n"
        "        T val;\n"
        "        functie text arata() {\n"
        "            returneaza val.nume;\n"
        "        }\n"
        "    }\n"
        "    structura Punct {\n"
        "        intreg x;\n"
        "    }\n"
        "    Punct punct = {1};\n"
        "    CutieNume<Punct> c = {punct};\n"
        "sfarsit\n";
    const auto erori = verificaSursaSemantica(sursa);
    verifica(contineEroare(
                 erori,
                 "clasa 'CutieNume' nu accepta tipul Punct pentru "
                 "parametrul sablon 'T': necesita o structura cu "
                 "campul 'nume'"),
             "cerinta de camp a clasei generice este verificata");
}

void verificaOrdineVerificare() {
    const std::string sursa =
        "incepe\n"
        "    functie nimic arataDublu() {\n"
        "        afiseaza(dubluT(\"Ana\"));\n"
        "    }\n"
        "    sablon T\n"
        "    functie T dubluT(T x) {\n"
        "        returneaza x * 2;\n"
        "    }\n"
        "    sablon T\n"
        "    clasa Numaratoare {\n"
        "        T val;\n"
        "        functie T dublu() {\n"
        "            returneaza val * 2;\n"
        "        }\n"
        "    }\n"
        "    functie intreg fa() {\n"
        "        Numaratoare<text> g = {\"x\"};\n"
        "        returneaza 0;\n"
        "    }\n"
        "    arataDublu();\n"
        "    afiseaza(fa());\n"
        "sfarsit\n";
    const auto erori = verificaSursaSemantica(sursa);
    verifica(contineEroare(
                 erori,
                 "functia 'dubluT' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "cerintele functiilor generice sunt verificate indiferent "
             "de ordine");
    verifica(contineEroare(
                 erori,
                 "clasa 'Numaratoare' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "cerintele claselor generice sunt verificate in functii");
}

void verificaTipGenericImbricat() {
    const auto erori = verificaSursaSemantica(
        "incepe\n"
        "    sablon T\n"
        "    clasa Cutie {\n"
        "        T valoare;\n"
        "    }\n"
        "    sablon T\n"
        "    functie intreg numara(Cutie<Cutie<T>> c) {\n"
        "        returneaza 1;\n"
        "    }\n"
        "    Cutie<intreg> inner = {7};\n"
        "    Cutie<Cutie<intreg>> c = {inner};\n"
        "    afiseaza(numara<intreg>(c));\n"
        "sfarsit\n");
    verifica(erori.empty(),
             "tipurile generice imbricate in parametri sunt acceptate");
}

void verificaParametruSablonNededus() {
    const auto erori = verificaSursaSemantica(
        "incepe\n"
        "    sablon T, U\n"
        "    functie T prima(T x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    afiseaza(prima(5));\n"
        "sfarsit\n");
    verifica(contineEroare(
                 erori,
                 "nu se pot deduce argumentele sablon pentru "
                 "functia 'prima'"),
             "parametrul sablon nededus este raportat fara crash");
}

} // namespace

int main() {
    verificaParsareApeluriExplicite();
    verificaApeluriExpliciteValide();
    verificaEroriApeluriExplicite();
    verificaCapacitatiValide();
    verificaEroriCapacitati();
    verificaEroriCapacitatiClasa();
    verificaOrdineVerificare();
    verificaTipGenericImbricat();
    verificaParametruSablonNededus();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile sabloanelor avansate au trecut.\n";
    return 0;
}

