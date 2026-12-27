#include "../src/parser.hpp"

#include <iostream>
#include <string>
#include <vector>

struct ParserTestAccess {
    static void avanseaza(Parser& parser) {
        parser.avanseaza();
    }
};

namespace {

int esecur = 0;

void verifica(bool conditie, const std::string& mesaj) {
    if (!conditie) {
        std::cerr << "ESEC: " << mesaj << '\n';
        ++esecur;
    }
}

void verificaProgramValid() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "x = x + 2;\n"
        "afiseaza((x + 3) * 4);\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(), "lexerul nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(), "parserul nu produce erori");
    verifica(program.instructiuni.size() == 3,
             "numarul instructiunilor");
    verifica(dynamic_cast<Declarare*>(program.instructiuni[0].get()) !=
                 nullptr,
             "prima instructiune este declarare");
    verifica(dynamic_cast<Atribuire*>(program.instructiuni[1].get()) !=
                 nullptr,
             "a doua instructiune este atribuire");
    verifica(dynamic_cast<Afisare*>(program.instructiuni[2].get()) !=
                 nullptr,
             "a treia instructiune este afisare");
}

void verificaEroareSintaxa() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    parser.analizeaza();
    verifica(parser.erori().size() == 1,
             "parserul produce o eroare pentru ';' lipsa");
    verifica(parser.erori()[0].linie == 3,
             "eroarea indica linia corecta");
    verifica(parser.erori()[0].coloana == 1,
             "eroarea indica coloana corecta");
}

void verificaDacaSiAltFel() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 5;\n"
        "daca (x > 0) {\n"
        "    afiseaza(x);\n"
        "} altfel {\n"
        "    afiseaza(0);\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(), "parserul daca nu produce erori");
    verifica(program.instructiuni.size() == 2,
             "programul contine declararea si daca");

    auto* daca = dynamic_cast<Daca*>(program.instructiuni[1].get());
    verifica(daca != nullptr, "instructiunea este daca");
    verifica(daca->areAltFel, "daca contine altfel");
    verifica(daca->atunci.size() == 1,
             "ramura atunci contine o instructiune");
    verifica(daca->altfel.size() == 1,
             "ramura altfel contine o instructiune");
    verifica(dynamic_cast<ExpresieComparatie*>(
                 daca->conditie.get()) != nullptr,
             "conditia este o comparatie");
}

void verificaCatTimp() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 0;\n"
        "cat timp (x < 3) {\n"
        "    afiseaza(x);\n"
        "    x = x + 1;\n"
        "}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(), "parserul cat timp nu produce erori");
    verifica(program.instructiuni.size() == 2,
             "programul contine declararea si cat timp");

    auto* catTimp =
        dynamic_cast<CatTimp*>(program.instructiuni[1].get());
    verifica(catTimp != nullptr, "instructiunea este cat timp");
    verifica(catTimp->corp.size() == 2,
             "corpul buclei contine doua instructiuni");
    verifica(dynamic_cast<ExpresieComparatie*>(
                 catTimp->conditie.get()) != nullptr,
             "conditia este o comparatie");
}

void verificaFunctieSiApel() {
    Lexer lexer(
        "incepe\n"
        "functie aduna(intreg x, intreg y) {\n"
        "    returneaza x + y;\n"
        "}\n"
        "afiseaza(aduna(2, 3));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(),
             "parserul functiei nu produce erori");
    verifica(program.functii.size() == 1,
             "programul contine o functie");
    verifica(program.instructiuni.size() == 1,
             "programul contine apelul de afisare");

    auto* functie = program.functii[0].get();
    verifica(functie->nume == "aduna", "numele functiei");
    verifica(functie->parametri.size() == 2,
             "functia contine doi parametri");
    verifica(functie->corp.size() == 1,
             "corpul functiei contine o instructiune");
    verifica(dynamic_cast<Returneaza*>(
                 functie->corp[0].get()) != nullptr,
             "corpul contine returneaza");

    auto* afisare =
        dynamic_cast<Afisare*>(program.instructiuni[0].get());
    verifica(afisare != nullptr, "instructiunea este afisare");
    verifica(dynamic_cast<ExpresieApelFunctie*>(
                 afisare->expresie.get()) != nullptr,
             "afisarea contine apel de functie");
}

void verificaComparatiiSiAritmetica() {
    Lexer lexer(
        "incepe\n"
        "intreg x = 10;\n"
        "afiseaza(x - 2 * 3 / 2);\n"
        "daca (x == 10) {}\n"
        "daca (x != 9) {}\n"
        "daca (x < 11) {}\n"
        "daca (x <= 10) {}\n"
        "daca (x > 9) {}\n"
        "daca (x >= 10) {}\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();

    verifica(parser.erori().empty(),
             "toate operatorii sunt parsati");
    verifica(program.instructiuni.size() == 8,
             "toate instructiunile sunt create");

    for (std::size_t index = 2; index < 8; ++index) {
        auto* daca =
            dynamic_cast<Daca*>(program.instructiuni[index].get());
        verifica(daca != nullptr, "instructiunea este daca");
        verifica(daca->areAltFel == false,
                 "daca fara altfel este parsat");
    }
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "intreg x = 1; sfarsit",
        "incepe intreg x = 1;",
        "incepe + sfarsit",
        "incepe intreg = 1; sfarsit",
        "incepe intreg x 1; sfarsit",
        "incepe intreg x intreg y = 1; sfarsit",
        "incepe intreg x y = 1; sfarsit",
        "incepe intreg x afiseaza(1); sfarsit",
        "incepe intreg x daca (1) {} sfarsit",
        "incepe x 1; sfarsit",
        "incepe x = 1 sfarsit",
        "incepe afiseaza 1); sfarsit",
        "incepe afiseaza(1; sfarsit",
        "incepe afiseaza(1) sfarsit",
        "incepe daca 1) {} sfarsit",
        "incepe daca (1 {} sfarsit",
        "incepe daca (1) afiseaza(1); sfarsit",
        "incepe daca (1) altfel {} sfarsit",
        "incepe cat 1) {} sfarsit",
        "incepe cat timp 1) {} sfarsit",
        "incepe cat timp (1 {} sfarsit",
        "incepe cat timp (1) afiseaza(1); sfarsit",
        "incepe cat timp (1) { afiseaza(1); sfarsit",
        "incepe daca (1) { afiseaza(1); sfarsit",
        "incepe afiseaza(); sfarsit",
        "incepe afiseaza((1; sfarsit",
        "incepe altfel sfarsit",
        "incepe } sfarsit"
        ,
        "incepe 1 sfarsit",
        "incepe clasa sfarsit",
        "incepe clasa Persoana intreg sfarsit",
        "incepe clasa Persoana { 1; } sfarsit",
        "incepe clasa Persoana { intreg; } sfarsit",
        "incepe clasa Persoana { intreg x } sfarsit",
        "incepe clasa Persoana { intreg x; sfarsit",
        "incepe salut() sfarsit",
        "incepe intreg[] valori = [1 2]; sfarsit",
        "incepe intreg[] x = [1; sfarsit",
        "incepe intreg[ x = 1; sfarsit",
        "incepe intreg x = valori[1; sfarsit",
        "incepe intreg x = p.; sfarsit",
        "incepe intreg[ x = 1; sfarsit"
        ,
        "incepe functie sfarsit",
        "incepe functie aduna x) {} sfarsit",
        "incepe functie aduna(intreg x intreg y) {} sfarsit",
        "incepe functie aduna(1) {} sfarsit",
        "incepe functie aduna(x) {} sfarsit",
        "incepe functie aduna(intreg) {} sfarsit",
        "incepe functie aduna(intreg x) { returneaza 1 } sfarsit",
        "incepe functie aduna(intreg x) afiseaza(1); sfarsit",
        "incepe afiseaza(aduna(1); sfarsit",
        "incepe afiseaza(aduna(1; sfarsit",
        "incepe returneaza 1; sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "programul invalid produce eroare");
    }
}

void verificaAvanseazaLaSfarsit() {
    Parser parser(
        std::vector<Token>{{TipToken::SfarsitFisier, "", 1, 1}});
    ParserTestAccess::avanseaza(parser);
    verifica(parser.erori().empty(),
             "avanseaza la sfarsit nu produce eroare");
}

} // namespace

int main() {
    verificaProgramValid();
    verificaEroareSintaxa();
    verificaDacaSiAltFel();
    verificaCatTimp();
    verificaFunctieSiApel();
    verificaComparatiiSiAritmetica();
    verificaEroriSintaxa();
    verificaAvanseazaLaSfarsit();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile parserului au trecut.\n";
    return 0;
}
