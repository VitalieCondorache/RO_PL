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

void verificaMostenireValida() {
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
        "}\n"
        "clasa Student mosteneste Persoana {\n"
        "    text scoala;\n"
        "    functie text descrie() {\n"
        "        returneaza nume + \" - \" + scoala;\n"
        "    }\n"
        "    functie intreg peste(intreg an) {\n"
        "        returneaza aniPanaLa(an) - 18;\n"
        "    }\n"
        "}\n"
        "clasa Doctorand mosteneste Student {\n"
        "    text tema;\n"
        "    functie text completa() {\n"
        "        returneaza descrie() + \" (\" + tema + \")\";\n"
        "    }\n"
        "}\n"
        "clasa Punct {\n"
        "    intreg x;\n"
        "}\n"
        "functie text numePersoana(Persoana p) {\n"
        "    returneaza p.nume;\n"
        "}\n"
        "functie Persoana caPersoana(Student st) {\n"
        "    returneaza st;\n"
        "}\n"
        "Persoana p0 = {\"Ana\", 20};\n"
        "Persoana[] lista = [p0];\n"
        "Student s = {\"Ana\", 20, \"Liceu\"};\n"
        "Doctorand d = {\"Bob\", 25, \"Facultate\", \"Compilatoare\"};\n"
        "s.salut();\n"
        "afiseaza(s.aniPanaLa(2026));\n"
        "afiseaza(s.peste(2030));\n"
        "afiseaza(s.descrie());\n"
        "afiseaza(d.completa());\n"
        "afiseaza(d.aniPanaLa(2027));\n"
        "s.nume = \"Ion\";\n"
        "afiseaza(s.nume);\n"
        "Persoana p = s;\n"
        "afiseaza(p.nume);\n"
        "p = d;\n"
        "afiseaza(p.varsta);\n"
        "Persoana* ptr = &s;\n"
        "afiseaza((*ptr).nume);\n"
        "afiseaza((*ptr).aniPanaLa(2028));\n"
        "afiseaza(numePersoana(s));\n"
        "Persoana p2 = caPersoana(s);\n"
        "afiseaza(p2.nume);\n"
        "Punct pt = {7};\n"
        "afiseaza(pt.x);\n"
        "afiseaza(lista[0].nume);\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul mostenirii nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul mostenirii nu produce erori");
    verifica(program.structuri.size() == 4,
             "toate clasele sunt parsate");
    verifica(program.structuri[1]->baza == "Persoana",
             "clasa de baza este pastrata");
    verifica(program.structuri[2]->baza == "Student",
             "lantul de mostenire este pastrat");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "mostenirea valida nu produce erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("struct Student : public Persoana {") !=
                 std::string::npos,
             "clasa derivata este generata cu baza");
    verifica(cod.find("struct Doctorand : public Student {") !=
                 std::string::npos,
             "lantul de mostenire este generat");
    verifica(cod.find("int Student::peste(int an) {") !=
                 std::string::npos,
             "metoda clasei derivate este generata");
    verifica(cod.find("aniPanaLa(an) - 18") != std::string::npos,
             "metoda derivata apeleaza metoda mostenita");
    verifica(cod.find("Student s = {\"Ana\", 20, \"Liceu\"};") !=
                 std::string::npos,
             "initializarea clasei derivate este generata");
    verifica(cod.find("Persoana p = s;") != std::string::npos,
             "copierea clasei derivate in baza este generata");
    verifica(cod.find("p = d;") != std::string::npos,
             "atribuirea derivatei in baza este generata");
    verifica(cod.find("Persoana* ptr = &s;") != std::string::npos,
             "pointerul catre baza este generat");
    verifica(cod.find("(*ptr).nume") != std::string::npos,
             "membrul mostenit prin pointer este generat corect");
    verifica(cod.find("(*ptr).aniPanaLa(2028)") !=
                 std::string::npos,
             "metoda mostenita prin pointer este generata corect");
    verifica(cod.find("return st;") != std::string::npos,
             "returnarea derivatei ca baza este generata");
}

void verificaTokenMosteneste() {
    Lexer lexer("mosteneste");
    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul cuvantului mosteneste nu produce erori");
    verifica(tokenuri[0].tip == TipToken::Mosteneste,
             "cuvantul mosteneste este recunoscut");
}

void verificaEroriSemantice() {
    Lexer lexer(
        "incepe\n"
        "clasa Baza {\n"
        "    text nume;\n"
        "    intreg varsta;\n"
        "    functie nimic salut() {}\n"
        "    functie nimic f() {}\n"
        "}\n"
        "clasa Derivata mosteneste Baza {\n"
        "    intreg nume;\n"
        "    intreg f;\n"
        "    functie nimic salut() {}\n"
        "    functie nimic varsta() {}\n"
        "}\n"
        "clasa Nepot mosteneste Derivata {\n"
        "    intreg nume;\n"
        "}\n"
        "clasa LipsaBaza mosteneste Necunoscuta {\n"
        "    intreg a;\n"
        "}\n"
        "clasa Singura mosteneste Singura {\n"
        "    intreg b;\n"
        "}\n"
        "clasa Ramura mosteneste CicluA {\n"
        "    intreg e;\n"
        "}\n"
        "clasa CicluA mosteneste CicluB {\n"
        "    intreg c;\n"
        "}\n"
        "clasa CicluB mosteneste CicluA {\n"
        "    intreg d;\n"
        "}\n"
        "clasa Alta mosteneste Baza {\n"
        "    text scoala;\n"
        "}\n"
        "clasa Punct {\n"
        "    intreg x;\n"
        "}\n"
        "Baza b = {\"Ana\", 20};\n"
        "Derivata d = {\"Ana\", 20, \"Liceu\"};\n"
        "Alta a1 = {\"Ana\", \"x\", \"Liceu\"};\n"
        "Alta a2 = {\"Ana\"};\n"
        "Punct pt = {1};\n"
        "Alta a3 = pt;\n"
        "Derivata d2 = b;\n"
        "Lipsa nec = {};\n"
        "Baza b2 = nec;\n"
        "text t1 = d.lipsa;\n"
        "d.lipsa2();\n"
        "text t2 = b.necunoscut;\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de mostenire nu produce erori");
    verifica(contineEroare(erori,
                          "clasa de baza 'Necunoscuta' nu este declarata"),
             "clasa de baza lipsa este raportata");
    verifica(contineEroare(erori,
                          "mostenirea clasei 'Singura' creeaza un ciclu"),
             "mostenirea de sine este respinsa");
    verifica(contineEroare(erori,
                          "mostenirea clasei 'CicluA' creeaza un ciclu"),
             "ciclu de mostenire este respins");
    verifica(contineEroare(erori,
                          "campul 'nume' este deja declarat in clasa de baza 'Derivata'"),
             "campul duplicat fata de parinte este raportat");
    verifica(contineEroare(erori,
                          "campul 'nume' este deja declarat in clasa de baza 'Baza'"),
             "campul duplicat fata de stramos este raportat");
    verifica(contineEroare(erori,
                          "campul 'f' este deja declarat in clasa de baza 'Baza'"),
             "campul cu numele metodei de baza este raportat");
    verifica(contineEroare(erori,
                          "metoda 'salut' este deja declarata in clasa de baza 'Baza'"),
             "metoda duplicata fata de parinte este raportata");
    verifica(contineEroare(erori,
                          "metoda 'varsta' este deja declarata in clasa de baza 'Baza'"),
             "metoda cu numele campului de baza este raportata");
    verifica(contineEroare(erori,
                          "initializarea structurii 'Derivata' necesita 4 valori"),
             "numarul de valori pentru derivata este verificat");
    verifica(contineEroare(erori,
                          "initializarea structurii 'Alta' necesita 3 valori"),
             "numarul prea mic de valori este raportat");
    verifica(contineEroare(erori,
                          "campul 'varsta' este de tip intreg, nu text"),
             "tipul campului mostenit este verificat");
    verifica(contineEroare(erori,
                          "variabila 'a3' este de tip Alta, nu Punct"),
             "clasa fara relatie de mostenire este respinsa");
    verifica(contineEroare(erori,
                          "variabila 'd2' este de tip Derivata, nu Baza"),
             "baza nu poate fi atribuita derivatei");
    verifica(contineEroare(erori,
                          "structura 'Derivata' nu contine membrul 'lipsa'"),
             "membrul lipsa din derivata este raportat");
    verifica(contineEroare(erori,
                          "structura 'Derivata' nu are metoda 'lipsa2'"),
             "metoda lipsa din derivata este raportata");
    verifica(contineEroare(erori,
                          "structura 'Baza' nu contine membrul 'necunoscut'"),
             "membrul lipsa din baza este raportat");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe clasa A mosteneste {} sfarsit",
        "incepe clasa A mosteneste B C {} sfarsit",
        "incepe mosteneste B {} sfarsit",
        "incepe clasa A mosteneste B { intreg x; } clasa sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida a mostenirii produce eroare");
    }
}

} // namespace

int main() {
    verificaMostenireValida();
    verificaTokenMosteneste();
    verificaEroriSemantice();
    verificaEroriSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile mostenirii au trecut.\n";
    return 0;
}


