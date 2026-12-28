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

void verificaTokenCiteste() {
    Lexer lexer("citeste text intreg real");
    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(),
             "lexerul citirii nu produce erori");
    verifica(tokenuri[0].tip == TipToken::Citeste,
             "cuvantul citeste este recunoscut");
    verifica(tokenuri[1].tip == TipToken::Text,
             "tipurile raman recunoscute");
}

void verificaConversiiValide() {
    Lexer lexer(
        "incepe\n"
        "    afiseaza(text(42));\n"
        "    afiseaza(intreg(3.9));\n"
        "    afiseaza(real(5));\n"
        "    afiseaza(text(adevarat));\n"
        "    afiseaza(text(1.5));\n"
        "    afiseaza(intreg(\"12\"));\n"
        "    afiseaza(real(\"2.5\"));\n"
        "    logic ok = adevarat;\n"
        "    afiseaza(intreg(ok));\n"
        "    afiseaza(real(ok));\n"
        "    text t = \"ana\";\n"
        "    afiseaza(text(t));\n"
        "    intreg n = 3;\n"
        "    afiseaza(intreg(n));\n"
        "    real r = 2.5;\n"
        "    afiseaza(real(r));\n"
        "    afiseaza(\"x\" + text(7));\n"
        "    afiseaza(text(fals));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul conversiilor nu produce erori");

    auto* afisare = dynamic_cast<Afisare*>(
        program.instructiuni[0].get());
    verifica(afisare != nullptr, "prima instructiune este afisare");
    if (afisare != nullptr) {
        auto* conversie =
            dynamic_cast<ExpresieConversie*>(afisare->expresie.get());
        verifica(conversie != nullptr &&
                     conversie->tinta == TipData::Text,
                 "conversia spre text este parsata");
    }

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "conversiile valide nu produc erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("std::cout << std::to_string(42)") !=
                 std::string::npos,
             "intregul este convertit in text");
    verifica(cod.find("std::cout << static_cast<int>(3.9)") !=
                 std::string::npos,
             "realul este convertit in intreg");
    verifica(cod.find("std::cout << static_cast<double>(5)") !=
                 std::string::npos,
             "intregul este convertit in real");
    verifica(cod.find(
                 "((true) ? std::string(\"adevarat\") : std::string(\"fals\"))") !=
                 std::string::npos,
             "logic este convertit in text");
    verifica(cod.find(
                 "[&]() { std::ostringstream o; o << (1.5); "
                 "return o.str(); }()") != std::string::npos,
             "realul este convertit in text");
    verifica(cod.find("std::cout << std::stoi(\"12\")") !=
                 std::string::npos,
             "textul este convertit in intreg");
    verifica(cod.find("std::cout << std::stod(\"2.5\")") !=
                 std::string::npos,
             "textul este convertit in real");
    verifica(cod.find("std::cout << ((ok) ? 1 : 0)") !=
                 std::string::npos,
             "logic este convertit in intreg");
    verifica(cod.find("std::cout << ((ok) ? 1.0 : 0.0)") !=
                 std::string::npos,
             "logic este convertit in real");
    verifica(cod.find("std::cout << std::string(t) << '\\n';") !=
                 std::string::npos,
             "conversia de acelasi tip este generata");
    verifica(cod.find("(\"x\" + std::to_string(7))") !=
                 std::string::npos,
             "conversia este generata in expresie");
    verifica(cod.find(
                 "((false) ? std::string(\"adevarat\") : std::string(\"fals\"))") !=
                 std::string::npos,
             "falsul este convertit in text");
}

void verificaCitesteValid() {
    Lexer lexer(
        "incepe\n"
        "    text nume = \"\";\n"
        "    intreg varsta = 0;\n"
        "    real medie = 0.0;\n"
        "    citeste nume;\n"
        "    citeste varsta;\n"
        "    citeste medie;\n"
        "    afiseaza(nume);\n"
        "    afiseaza(varsta);\n"
        "    afiseaza(medie);\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "parserul citirii nu produce erori");
    verifica(program.instructiuni.size() == 9,
             "instructiunile de citire sunt parsate");

    auto* citeste = dynamic_cast<Citeste*>(
        program.instructiuni[3].get());
    verifica(citeste != nullptr && citeste->nume == "nume",
             "instructiunea citeste este parsata");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "citirea valida nu produce erori semantice");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find(
                 "    std::getline(std::cin >> std::ws, nume);\n") !=
                 std::string::npos,
             "citirea textului este generata");
    verifica(cod.find("    std::cin >> varsta;\n") !=
                 std::string::npos,
             "citirea intregului este generata");
    verifica(cod.find("    std::cin >> medie;\n") !=
                 std::string::npos,
             "citirea realului este generata");
}

void verificaEroriCitesteSiConversii() {
    Lexer lexer(
        "incepe\n"
        "    intreg total = 1;\n"
        "    citeste totl;\n"
        "    logic ok = adevarat;\n"
        "    citeste ok;\n"
        "    clasa P {\n"
        "        intreg x;\n"
        "    }\n"
        "    P p = {1};\n"
        "    citeste p;\n"
        "    intreg[] v = [];\n"
        "    citeste v;\n"
        "    functie nimic f() {}\n"
        "    intreg a = intreg(f());\n"
        "    text b = text(p);\n"
        "    text c = text(v);\n"
        "    afiseaza(text(lipsa));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul erorilor de citire nu produce erori");
    verifica(contineEroare(
                 erori,
                 "variabila 'totl' nu este declarata; poate ai vrut 'total'"),
             "citirea unei variabile lipsa este raportata");
    verifica(contineEroare(
                 erori, "citeste functioneaza numai cu intreg, real sau text"),
             "citirea intr-un tip nepotrivit este respinsa");
    verifica(contineEroare(
                 erori, "conversia nu se poate aplica tipului nimic"),
             "conversia unei valori nimic este respinsa");
    verifica(contineEroare(
                 erori, "conversia nu se poate aplica tipului P"),
             "conversia unei structuri este respinsa");
    verifica(contineEroare(
                 erori, "conversia nu se poate aplica tipului intreg[]"),
             "conversia unui tablou este respinsa");
    verifica(contineEroare(
                 erori, "variabila 'lipsa' nu este declarata"),
             "sursa lipsa a conversiei este raportata");
}

void verificaConversieSablon() {
    Lexer lexer(
        "incepe\n"
        "    sablon T\n"
        "    functie T f(T x) {\n"
        "        returneaza intreg(x);\n"
        "    }\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul conversiei sablon nu produce erori");
    verifica(contineEroare(
                 erori,
                 "conversia nu este suportata pentru valori sablon"),
             "conversia valorilor sablon este respinsa");
}

void verificaEroriSintaxa() {
    const std::vector<std::string> surse = {
        "incepe citeste sfarsit",
        "incepe citeste 5; sfarsit",
        "incepe citeste x sfarsit",
        "incepe intreg x = text(5; sfarsit",
        "incepe intreg x = text(; sfarsit",
        "incepe intreg x = text(5 6); sfarsit",
        "incepe logic l = logic(1); sfarsit"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        Parser parser(lexer.analizeaza());
        parser.analizeaza();
        verifica(!parser.erori().empty(),
                 "sintaxa invalida de citire produce eroare");
    }
}

} // namespace

int main() {
    verificaTokenCiteste();
    verificaConversiiValide();
    verificaCitesteValid();
    verificaEroriCitesteSiConversii();
    verificaConversieSablon();
    verificaEroriSintaxa();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile citirii si conversiilor au trecut.\n";
    return 0;
}

