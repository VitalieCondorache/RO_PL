#include "../src/codegen.hpp"
#include "../src/optimizer.hpp"
#include "../src/parser.hpp"
#include "../src/semantic.hpp"

#include <iostream>
#include <limits>
#include <memory>
#include <string>
#include <utility>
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

std::string optimizeazaSursa(
    const std::string& sursa,
    const bool deDouaOri = false) {
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "sursa de test se parseaza fara erori");
    VerificatorSemantic verificator;
    const auto erori = verificator.verifica(program);
    verifica(erori.empty(),
             "sursa de test trece verificarea semantica");
    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);
    if (deDouaOri) {
        optimizator.optimizeaza(program);
    }
    GeneratorCod generator;
    return generator.genereaza(program);
}

void verificaPliereIntregi() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    afiseaza(2 + 3 * 4);\n"
        "    afiseaza((10 - 4) / 2);\n"
        "    afiseaza(17 % 5);\n"
        "    afiseaza((0 - 7) / 2);\n"
        "    afiseaza((0 - 7) % 2);\n"
        "sfarsit\n");
    verifica(contine(cod, "std::cout << 14 << '\\n';"),
             "inmultirea si adunarea sunt pliate");
    verifica(contine(cod, "std::cout << 3 << '\\n';"),
             "scaderea si impartirea sunt pliate");
    verifica(contine(cod, "std::cout << 2 << '\\n';"),
             "modulo este pliat");
    verifica(contine(cod, "std::cout << -3 << '\\n';"),
             "impartirea cu negative este pliata");
    verifica(contine(cod, "std::cout << -1 << '\\n';"),
             "modulo cu negative este pliat");
}

void verificaLimiteIntregi() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    afiseaza(1 / 0);\n"
        "    afiseaza(1 % 0);\n"
        "    afiseaza(2147483647 + 1);\n"
        "    afiseaza(0 - 2147483647 - 2);\n"
        "    afiseaza(100000 * 100000);\n"
        "sfarsit\n");
    verifica(contine(cod, "(1 / 0)"),
             "impartirea la zero nu este pliata");
    verifica(contine(cod, "(1 % 0)"),
             "modulo la zero nu este pliat");
    verifica(contine(cod, "(2147483647 + 1)"),
             "depasirea superioara nu este pliata");
    verifica(contine(cod, "(-2147483647 - 2)"),
             "depasirea inferioara nu este pliata");
    verifica(contine(cod, "(100000 * 100000)"),
             "inmultirea care depaseste intregul nu este pliata");
}

void verificaOperatiiNecunoscute() {
    Program program;
    auto binaraInt = std::make_unique<ExpresieBinara>(
        '&',
        std::make_unique<ExpresieNumar>(1),
        std::make_unique<ExpresieNumar>(2));
    auto binaraReal = std::make_unique<ExpresieBinara>(
        '&',
        std::make_unique<ExpresieNumarReal>(1.5, "1.5"),
        std::make_unique<ExpresieNumarReal>(2.5, "2.5"));
    program.instructiuni.push_back(std::make_unique<Afisare>(
        std::move(binaraInt), Pozitie{1, 1}));
    program.instructiuni.push_back(std::make_unique<Afisare>(
        std::move(binaraReal), Pozitie{2, 1}));
    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(contine(cod, "(1 & 2)"),
             "operatia intreaga necunoscuta nu este pliata");
    verifica(contine(cod, "(1.5 & 2.5)"),
             "operatia reala necunoscuta nu este pliata");
}

void verificaPliereReale() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    afiseaza(1.5 + 2.25);\n"
        "    afiseaza(1 + 2.5);\n"
        "    afiseaza(2.5 + 1);\n"
        "    afiseaza(7.5 - 2.5);\n"
        "    afiseaza(1.5 * 2.0);\n"
        "    afiseaza(7.5 / 2.5);\n"
        "    afiseaza(4.0 / 2.0);\n"
        "    afiseaza(10000000000.0 * 10000000000.0);\n"
        "    afiseaza(1.0 / 0.0);\n"
        "sfarsit\n");
    verifica(contine(cod, "std::cout << 3.75 << '\\n';"),
             "adunarea reala este pliata");
    verifica(contine(cod, "std::cout << 3.5 << '\\n';"),
             "adunarea mixta este pliata");
    verifica(contine(cod, "std::cout << 5.0 << '\\n';"),
             "scaderea reala este pliata");
    verifica(contine(cod, "std::cout << 3.0 << '\\n';"),
             "inmultirea si impartirea reala sunt pliate");
    verifica(contine(cod, "std::cout << 2.0 << '\\n';"),
             "rezultatul real intreg primeste zecimale");
    verifica(contine(cod, "std::cout << 1e+20 << '\\n';"),
             "rezultatul real mare este formatat corect");
    verifica(contine(cod, "(1.0 / 0.0)"),
             "impartirea reala la zero nu este pliata");
}

void verificaRealInfinit() {
    Program program;
    auto expresie = std::make_unique<ExpresieBinara>(
        '*',
        std::make_unique<ExpresieNumarReal>(
            std::numeric_limits<double>::max(),
            "1.7976931348623157e308"),
        std::make_unique<ExpresieNumarReal>(2.0, "2.0"));
    program.instructiuni.push_back(std::make_unique<Afisare>(
        std::move(expresie), Pozitie{1, 1}));
    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(contine(cod, "(1.7976931348623157e308 * 2.0)"),
             "realul infinit nu este pliat");
}

void verificaTextSiEscape() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    afiseaza(\"a\\n\" < \"a \");\n"
        "    afiseaza(\"a\\t\" < \"a \");\n"
        "    afiseaza(\"a\\\"b\" == \"a\\\"b\");\n"
        "    afiseaza(\"a\\\\b\" == \"a\\\\b\");\n"
        "sfarsit\n");
    verifica(contine(cod, "std::cout << true << '\\n';"),
             "comparatiile de text cu escape-uri sunt pliate corect");
    verifica(!contine(cod, "false"),
             "escape-urile sunt decodate inainte de comparatie");
}

void verificaTextSiComparatii() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    afiseaza(\"Sa\" + \"lut\");\n"
        "    afiseaza(\"a\" + \"b\" == \"ab\");\n"
        "    afiseaza(\"a\" == \"b\");\n"
        "    afiseaza(\"a\" < \"b\");\n"
        "    afiseaza(\"b\" > \"a\");\n"
        "    afiseaza(1 < 2);\n"
        "    afiseaza(2 <= 2);\n"
        "    afiseaza(3 > 4);\n"
        "    afiseaza(4 > 3);\n"
        "    afiseaza(4 >= 4);\n"
        "    afiseaza(5 == 5);\n"
        "    afiseaza(6 != 6);\n"
        "    afiseaza(1.5 < 2.5);\n"
        "    afiseaza(2.5 > 1.5);\n"
        "    afiseaza(2.5 >= 2.5);\n"
        "    afiseaza(1 < 2.5);\n"
        "    afiseaza(2.5 > 1);\n"
        "    afiseaza(adevarat == fals);\n"
        "    afiseaza(adevarat != fals);\n"
        "    afiseaza(adevarat si fals);\n"
        "    afiseaza(adevarat sau fals);\n"
        "    afiseaza(nu adevarat);\n"
        "    afiseaza(nu fals);\n"
        "sfarsit\n");
    verifica(contine(cod, "std::cout << \"Salut\" << '\\n';"),
             "concatenarea de text este pliata");
    verifica(contine(cod, "std::cout << true << '\\n';"),
             "comparatiile adevarate sunt pliate");
    verifica(contine(cod, "std::cout << false << '\\n';"),
             "comparatiile false sunt pliate");
    verifica(!contine(cod, "(1 < 2)") &&
                 !contine(cod, "(5 == 5)") &&
                 !contine(cod, "(2 <= 2)"),
             "comparatiile numerice nu mai apar in cod");
    verifica(!contine(cod, "&&") && !contine(cod, "||") &&
                 !contine(cod, "(!"),
             "operatiile logice constante sunt pliate");
}


void verificaFluxSiCodMort() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    functie intreg f() {\n"
        "        returneaza 1 + 2;\n"
        "        afiseaza(\"mort dupa returneaza\");\n"
        "        returneaza 4;\n"
        "    }\n"
        "    functie intreg g() {\n"
        "        daca (adevarat) {\n"
        "            returneaza 7;\n"
        "        }\n"
        "        afiseaza(\"mort dupa daca\");\n"
        "        returneaza 8;\n"
        "    }\n"
        "    daca (adevarat) {\n"
        "        afiseaza(\"ramura\");\n"
        "    } altfel {\n"
        "        afiseaza(\"moarta1\");\n"
        "    }\n"
        "    daca (fals) {\n"
        "        afiseaza(\"moarta2\");\n"
        "    } altfel {\n"
        "        afiseaza(\"ramura else\");\n"
        "    }\n"
        "    daca (fals) {\n"
        "        afiseaza(\"fara else\");\n"
        "    }\n"
        "    daca (adevarat) {\n"
        "        intreg x = 1 + 2;\n"
        "        afiseaza(x);\n"
        "    } altfel {\n"
        "        afiseaza(\"moarta3\");\n"
        "    }\n"
        "    daca (fals) {\n"
        "        afiseaza(\"moarta5\");\n"
        "    } altfel {\n"
        "        intreg y = 3;\n"
        "        afiseaza(y);\n"
        "    }\n"
        "    cat timp (fals) {\n"
        "        afiseaza(\"bucla moarta\");\n"
        "    }\n"
        "    intreg i = 0;\n"
        "    cat timp (adevarat) {\n"
        "        i = i + 1;\n"
        "        daca (i == 2) {\n"
        "            opreste;\n"
        "            afiseaza(\"mort dupa opreste\");\n"
        "        }\n"
        "        daca (i == 3) {\n"
        "            continua;\n"
        "            afiseaza(\"mort dupa continua\");\n"
        "        }\n"
        "        afiseaza(\"dupa\");\n"
        "    }\n"
        "    pentru (intreg k = 1 + 2; k < 5; k = k + 0) {\n"
        "        afiseaza(k);\n"
        "    }\n"
        "    afiseaza(f());\n"
        "    afiseaza(g());\n"
        "    afiseaza(i);\n"
        "sfarsit\n");
    verifica(contine(cod, "return 3;"),
             "expresia din returneaza este pliata");
    verifica(contine(cod, "return 7;"),
             "ramura constanta cu returneaza este integrata");
    verifica(!contine(cod, "mort dupa returneaza") &&
                 !contine(cod, "return 4;"),
             "codul mort dupa returneaza este eliminat");
    verifica(!contine(cod, "mort dupa daca") &&
                 !contine(cod, "return 8;"),
             "codul mort dupa daca constanta este eliminat");
    verifica(contine(cod, "std::cout << \"ramura\" << '\\n';") &&
                 !contine(cod, "moarta1"),
             "ramura adevarata fara declarari este integrata");
    verifica(contine(cod, "std::cout << \"ramura else\" << '\\n';") &&
                 !contine(cod, "moarta2"),
             "ramura altfel fara declarari este integrata");
    verifica(!contine(cod, "fara else"),
             "daca falsa fara altfel este eliminata");
    verifica(contine(cod, "if (true)") &&
                 contine(cod, "int x = 3;") &&
                 !contine(cod, "moarta3"),
             "ramura adevarata cu declarari pastreaza blocul");
    verifica(contine(cod, "if (false)") &&
                 contine(cod, "int y = 3;") &&
                 !contine(cod, "moarta5"),
             "ramura altfel cu declarari pastreaza blocul");
    verifica(!contine(cod, "bucla moarta") &&
                 !contine(cod, "while (false)"),
             "bucla cat timp falsa este eliminata");
    verifica(contine(cod, "while (true)"),
             "bucla cat timp adevarata este pastrata");
    verifica(!contine(cod, "mort dupa opreste") &&
                 !contine(cod, "mort dupa continua"),
             "codul mort dupa opreste si continua este eliminat");
    verifica(contine(cod, "int k = 3;"),
             "initializarea buclei pentru este pliata");
    verifica(contine(cod, "dupa"),
             "codul reachable din bucla este pastrat");
}

void verificaExpresiiDiverse() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    functie intreg dublu(intreg x) {\n"
        "        returneaza x + x;\n"
        "    }\n"
        "    functie nimic arata(intreg v) {\n"
        "        afiseaza(v);\n"
        "    }\n"
        "    clasa Cutie {\n"
        "        intreg val;\n"
        "        functie intreg obtine() {\n"
        "            returneaza val;\n"
        "        }\n"
        "        functie intreg aduna(intreg v) {\n"
        "            returneaza val + v;\n"
        "        }\n"
        "    }\n"
        "    Cutie c = {1 + 2};\n"
        "    afiseaza(c.val);\n"
        "    afiseaza(c.obtine());\n"
        "    afiseaza(c.aduna(1 + 1));\n"
        "    intreg[] lista = [1 + 1, 2 + 2];\n"
        "    afiseaza(lista[0 + 1]);\n"
        "    intreg x = 5;\n"
        "    intreg* p = &x;\n"
        "    afiseaza(*p);\n"
        "    afiseaza(dublu(1 + 2));\n"
        "    afiseaza(text(1 + 2));\n"
        "    arata(2 + 3);\n"
        "    intreg citit = 0;\n"
        "    citeste citit;\n"
        "    afiseaza(1 + x);\n"
        "    afiseaza(x + 1);\n"
        "sfarsit\n");
    verifica(contine(cod, "Cutie c = {3};"),
             "initializarea structurii este pliata");
    verifica(contine(cod, "c.aduna(2)"),
             "argumentele apelului de metoda sunt pliate");
    verifica(contine(cod, "std::vector<int> lista = {2, 4};"),
             "elementele listei sunt pliate");
    verifica(contine(cod, "lista[1]"),
             "indexul este pliat");
    verifica(contine(cod, "dublu(3)"),
             "argumentul apelului de functie este pliat");
    verifica(contine(cod, "std::cout << \"3\" << '\\n';") &&
                 !contine(cod, "std::to_string(3)"),
             "expresia din conversie este pliata");
    verifica(contine(cod, "arata(5);"),
             "argumentul apelului ca instructiune este pliat");
    verifica(contine(cod, "(1 + x)") &&
                 contine(cod, "(x + 1)"),
             "expresiile cu variabile nu sunt pliate");
}

void verificaIdempotenta() {
    const std::string sursa =
        "incepe\n"
        "    daca (adevarat) {\n"
        "        afiseaza(1 + 2 * 3);\n"
        "    }\n"
        "    intreg x = 4 + 5;\n"
        "    x = x + 1;\n"
        "    afiseaza(x);\n"
        "sfarsit\n";
    const std::string oData = optimizeazaSursa(sursa);
    const std::string deDouaOri = optimizeazaSursa(sursa, true);
    verifica(oData == deDouaOri, "optimizarea este idempotenta");
}

void verificaIdentitatiAlgebrice() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    functie intreg simplifica(intreg x, intreg y) {\n"
        "        returneaza (x + 0) + (0 + y) + (x - 0) + (x * 1) + (1 * y) + (x / 1);\n"
        "    }\n"
        "    functie text lipeste(text s) {\n"
        "        returneaza (s + \"\") + (\"\" + s);\n"
        "    }\n"
        "    functie real pastreaza(real r) {\n"
        "        returneaza r + 0.0;\n"
        "    }\n"
        "    functie intreg zero(intreg x) {\n"
        "        returneaza x * 0 + x;\n"
        "    }\n"
        "    functie logic dubluNu(logic v) {\n"
        "        returneaza nu nu v;\n"
        "    }\n"
        "    functie logic simpluNu(logic v) {\n"
        "        returneaza nu v;\n"
        "    }\n"
        "    afiseaza(simplifica(1, 2));\n"
        "    afiseaza(lipeste(\"a\"));\n"
        "    afiseaza(pastreaza(2.5));\n"
        "    afiseaza(zero(3));\n"
        "    afiseaza(dubluNu(adevarat));\n"
        "    afiseaza(simpluNu(fals));\n"
        "sfarsit\n");
    verifica(!contine(cod, "x + 0") && !contine(cod, "0 + y") &&
                 !contine(cod, "x - 0") && !contine(cod, "x * 1") &&
                 !contine(cod, "1 * y") && !contine(cod, "x / 1"),
             "identitatile cu 0 si 1 sunt simplificate");
    verifica(contine(cod, "(x * 0)"),
             "inmultirea cu 0 nu este simplificata");
    verifica(contine(cod, "(s + s)") && !contine(cod, "\"\""),
             "textul gol este eliminat din concatenare");
    verifica(contine(cod, "(r + 0.0)"),
             "zero real nu este eliminat");
    verifica(contine(cod, "return v;"),
             "dubla negatie este simplificata");
    verifica(contine(cod, "return (!v);"),
             "negatia simpla ramane neschimbata");
}

void verificaPropagareConstante() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    functie nimic schimba(intreg v) {\n"
        "        intreg z = 1;\n"
        "        z = v;\n"
        "        z = v;\n"
        "        afiseaza(z);\n"
        "    }\n"
        "    functie real jumatate() {\n"
        "        real rr = 5;\n"
        "        returneaza rr / 2;\n"
        "    }\n"
        "    intreg a = 1 + 2;\n"
        "    intreg b = a + 4;\n"
        "    intreg c = b * 2;\n"
        "    text mesaj = \"Sa\";\n"
        "    mesaj = mesaj + \"lut\";\n"
        "    intreg n = 4;\n"
        "    n = n + 1;\n"
        "    real r = 2.5;\n"
        "    r = r + 1.0;\n"
        "    logic f = fals;\n"
        "    intreg[] lista = [a, a + 1];\n"
        "    afiseaza(a);\n"
        "    afiseaza(b);\n"
        "    afiseaza(c);\n"
        "    afiseaza(mesaj);\n"
        "    afiseaza(n);\n"
        "    afiseaza(r);\n"
        "    afiseaza(f);\n"
        "    afiseaza(lista[1]);\n"
        "    logic ok = adevarat;\n"
        "    daca (ok) {\n"
        "        intreg local = 2 + 3;\n"
        "        afiseaza(local);\n"
        "    } altfel {\n"
        "        afiseaza(\"nu\");\n"
        "    }\n"
        "    schimba(1);\n"
        "    afiseaza(jumatate());\n"
        "sfarsit\n");
    verifica(contine(cod, "int a = 3;") &&
                 contine(cod, "int b = 7;") &&
                 contine(cod, "int c = 14;"),
             "lantul de constante este pliat in declaratii");
    verifica(contine(cod, "std::cout << 3 << '\\n';") &&
                 contine(cod, "std::cout << 7 << '\\n';") &&
                 contine(cod, "std::cout << 14 << '\\n';"),
             "valorile constante sunt propagate in afiseaza");
    verifica(contine(cod, "std::string mesaj = \"Sa\";") &&
                 contine(cod, "mesaj = \"Salut\";") &&
                 contine(cod, "std::cout << \"Salut\" << '\\n';"),
             "constantul de text este propagat prin atribuire");
    verifica(contine(cod, "int n = 4;") &&
                 contine(cod, "n = 5;") &&
                 contine(cod, "double r = 2.5;") &&
                 contine(cod, "r = 3.5;") &&
                 contine(cod, "std::cout << 3.5 << '\\n';"),
             "atribuirile actualizeaza constantele");
    verifica(contine(cod, "bool f = false;") &&
                 contine(cod, "std::cout << false << '\\n';"),
             "constantul logic este propagat");
    verifica(contine(cod, "std::vector<int> lista = {3, 4};") &&
                 contine(cod, "std::cout << lista[1] << '\\n';"),
             "lista foloseste constantele propagate");
    verifica(contine(cod, "if (true)") &&
                 contine(cod, "int local = 5;") &&
                 contine(cod, "std::cout << 5 << '\\n';") &&
                 !contine(cod, "\"nu\""),
             "conditia constanta este propagata si ramura este pliata");
    verifica(contine(cod, "return (rr / 2);"),
             "realul initializat cu intreg nu este propagat gresit");
    verifica(contine(cod, "z = v;"),
             "atribuirea catre o variabila necunoscuta nu este pliata");
}

void verificaPropagareSiguranta() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    functie nimic muta(intreg* q) {\n"
        "        *q = 8;\n"
        "    }\n"
        "    functie intreg dublu(intreg v) {\n"
        "        returneaza v * 2;\n"
        "    }\n"
        "    functie intreg apel() {\n"
        "        returneaza dublu(1);\n"
        "    }\n"
        "    intreg x = 5;\n"
        "    intreg* p = &x;\n"
        "    *p = 9;\n"
        "    afiseaza(x);\n"
        "    intreg y = 7;\n"
        "    citeste y;\n"
        "    afiseaza(y);\n"
        "    intreg z = 3;\n"
        "    muta(&z);\n"
        "    afiseaza(z);\n"
        "    intreg w = 4;\n"
        "    w = dublu(1);\n"
        "    afiseaza(w);\n"
        "    intreg q = 6;\n"
        "    afiseaza(q + dublu(1));\n"
        "    afiseaza(q);\n"
        "    intreg t = 8;\n"
        "    intreg u = t + q;\n"
        "    afiseaza(u);\n"
        "    afiseaza(apel());\n"
        "sfarsit\n");
    verifica(contine(cod, "std::cout << x << '\\n';"),
             "adresa pastreaza variabila nepropagata");
    verifica(contine(cod, "std::cout << y << '\\n';"),
             "citeste invalideaza constanta");
    verifica(contine(cod, "std::cout << z << '\\n';"),
             "apelul invalideaza constantele");
    verifica(contine(cod, "std::cout << w << '\\n';"),
             "atribuirea cu apel invalideaza constantele");
    verifica(contine(cod, "(q + dublu(1))") &&
                 contine(cod, "std::cout << q << '\\n';"),
             "expresia cu apel nu propaga constante");
    verifica(contine(cod, "std::cout << u << '\\n';"),
             "declaratia neconstanta nu este inlocuita");
    verifica(contine(cod, "return dublu(1);"),
             "returneaza cu apel nu propaga constante");
}


void verificaPliereConversii() {
    const std::string cod = optimizeazaSursa(
        "incepe\n"
        "    afiseaza(text(42));\n"
        "    afiseaza(text(-7));\n"
        "    afiseaza(text(adevarat));\n"
        "    afiseaza(text(fals));\n"
        "    afiseaza(text(1.5));\n"
        "    afiseaza(text(2.0));\n"
        "    afiseaza(text(1.23456789));\n"
        "    afiseaza(intreg(3.9));\n"
        "    afiseaza(intreg(-3.9));\n"
        "    afiseaza(intreg(2147483647.9));\n"
        "    afiseaza(intreg(3000000000.0));\n"
        "    afiseaza(real(5));\n"
        "    afiseaza(real(adevarat));\n"
        "    afiseaza(real(fals));\n"
        "    afiseaza(intreg(adevarat));\n"
        "    afiseaza(intreg(fals));\n"
        "    afiseaza(intreg(\"  42abc\"));\n"
        "    afiseaza(intreg(\"\\t42\"));\n"
        "    afiseaza(intreg(\"-7\"));\n"
        "    afiseaza(intreg(\"2147483648\"));\n"
        "    afiseaza(intreg(\"abc\"));\n"
        "    afiseaza(real(\"2.5abc\"));\n"
        "    afiseaza(real(\"1e999\"));\n"
        "    afiseaza(real(\"inf\"));\n"
        "    afiseaza(\"x\" + text(7));\n"
        "    afiseaza(intreg(3.9) + 1);\n"
        "    text s = \"Salut\";\n"
        "    afiseaza(text(s));\n"
        "    intreg n = 3;\n"
        "    afiseaza(intreg(n));\n"
        "    real r = 2.5;\n"
        "    afiseaza(real(r));\n"
        "    afiseaza(text(\"Salut\"));\n"
        "    afiseaza(intreg(5));\n"
        "    afiseaza(real(2.5));\n"
        "sfarsit\n");
    verifica(contine(cod, "std::cout << \"42\" << '\\n';") &&
                 contine(cod, "std::cout << \"-7\" << '\\n';"),
             "conversiile intreg la text sunt pliate");
    verifica(contine(cod, "std::cout << \"adevarat\" << '\\n';") &&
                 contine(cod, "std::cout << \"fals\" << '\\n';"),
             "conversiile logic la text sunt pliate");
    verifica(contine(cod, "std::cout << \"1.5\" << '\\n';") &&
                 contine(cod, "std::cout << \"2\" << '\\n';") &&
                 contine(cod, "std::cout << \"1.23457\" << '\\n';"),
             "conversiile real la text folosesc formatarea implicita");
    verifica(contine(cod, "std::cout << 3 << '\\n';") &&
                 contine(cod, "std::cout << -3 << '\\n';") &&
                 contine(cod, "std::cout << 2147483647 << '\\n';"),
             "conversiile real la intreg sunt pliate");
    verifica(contine(cod, "std::cout << 5.0 << '\\n';") &&
                 contine(cod, "std::cout << 1.0 << '\\n';") &&
                 contine(cod, "std::cout << 0.0 << '\\n';"),
             "conversiile intreg si logic la real sunt pliate");
    verifica(contine(cod, "std::cout << 1 << '\\n';") &&
                 contine(cod, "std::cout << 0 << '\\n';"),
             "conversiile logic la intreg sunt pliate");
    verifica(contine(cod, "std::cout << 42 << '\\n';") &&
                 contine(cod, "std::cout << -7 << '\\n';"),
             "conversiile text la intreg sunt pliate");
    verifica(contine(cod, "std::cout << 2.5 << '\\n';"),
             "conversia text la real este pliata");
    verifica(contine(cod, "std::cout << \"x7\" << '\\n';") &&
                 contine(cod, "std::cout << 4 << '\\n';"),
             "conversiile pliate se combina cu restul optimizarii");
    verifica(contine(cod, "std::cout << \"Salut\" << '\\n';") &&
                 contine(cod, "std::cout << 5 << '\\n';") &&
                 contine(cod, "std::cout << 2.5 << '\\n';"),
             "conversiile de acelasi tip sunt simplificate");
    verifica(contine(
                 cod,
                 "std::cout << static_cast<int>(3000000000.0) << '\\n';"),
             "conversia real la intreg in afara domeniului ramane");
    verifica(contine(cod, "std::cout << std::stoi(\"2147483648\")") &&
                 contine(cod, "std::cout << std::stoi(\"abc\")") &&
                 contine(cod, "std::cout << std::stod(\"1e999\")") &&
                 contine(cod, "std::cout << std::stod(\"inf\")"),
             "conversiile cu text invalid sau depasire raman");
    verifica(!contine(cod, "std::to_string(") &&
                 !contine(cod, "std::stoi(\"  42abc\")") &&
                 !contine(cod, "std::stoi(\"-7\")") &&
                 !contine(cod, "std::stod(\"2.5abc\")"),
             "conversiile valide nu mai apeleaza functiile din biblioteca");
}

} // namespace

int main() {
    verificaPliereIntregi();
    verificaLimiteIntregi();
    verificaOperatiiNecunoscute();
    verificaPliereReale();
    verificaRealInfinit();
    verificaTextSiEscape();
    verificaTextSiComparatii();
    verificaFluxSiCodMort();
    verificaExpresiiDiverse();
    verificaIdempotenta();
    verificaIdentitatiAlgebrice();
    verificaPropagareConstante();
    verificaPropagareSiguranta();
    verificaPliereConversii();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile optimizarilor au trecut.\n";
    return 0;
}

