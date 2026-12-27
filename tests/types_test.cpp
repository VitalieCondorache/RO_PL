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

void verificaTipuriValide() {
    Lexer lexer(
        "incepe\n"
        "text nume = \"Ana\";\n"
        "logic activ = adevarat;\n"
        "real pret = 12.50;\n"
        "intreg nr = 2;\n"
        "real total = pret + nr;\n"
        "functie text salut(text nume) {\n"
        "    returneaza \"Salut \" + nume;\n"
        "}\n"
        "functie logic pozitiv(real x) {\n"
        "    returneaza x > 0;\n"
        "}\n"
        "functie real dublu(real x) {\n"
        "    returneaza x * 2;\n"
        "}\n"
        "daca (activ == adevarat) {\n"
        "    afiseaza(salut(nume));\n"
        "}\n"
        "daca (pozitiv(total)) {\n"
        "    afiseaza(dublu(2.5));\n"
        "}\n"
        "daca (1 == 1.5) {}\n"
        "daca (1 > 1.5) {}\n"
        "daca (1.5 > 1.0) {}\n"
        "daca (\"a\" == \"b\") {}\n"
        "daca (\"a\" < \"b\") {}\n"
        "afiseaza(total);\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();
    verifica(lexer.erori().empty(), "lexerul tipurilor nu produce erori");

    Parser parser(tokenuri);
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(), "parserul tipurilor nu produce erori");

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(), "tipurile valide nu produc erori");

    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);
    verifica(cod.find("std::string nume") != std::string::npos,
             "text este generat ca std::string");
    verifica(cod.find("bool activ") != std::string::npos,
             "logic este generat ca bool");
    verifica(cod.find("double pret") != std::string::npos,
             "real este generat ca double");
    verifica(cod.find("std::string salut(std::string nume)") !=
                 std::string::npos,
             "functie text este generata corect");
    verifica(cod.find("bool pozitiv(double x)") != std::string::npos,
             "functie logic este generata corect");
    verifica(cod.find("double dublu(double x)") != std::string::npos,
             "functie real este generata corect");
}

void verificaExpresieNecunoscuta() {
    Program program;
    program.instructiuni.push_back(
        std::make_unique<Afisare>(
            std::make_unique<ExpresieNecunoscuta>(),
            Pozitie{1, 1}));

    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);
    verifica(erori.empty(),
             "expresia necunoscuta nu produce eroare semantica");
}

void verificaTipuriInvalide() {
    Lexer lexer(
        "incepe\n"
        "text nume = 1;\n"
        "logic activ = 2;\n"
        "real pret = \"unu\";\n"
        "intreg nr = adevarat;\n"
        "nr = \"unu\";\n"
        "daca (1) {}\n"
        "cat timp (1) {}\n"
        "daca (1 si adevarat) {}\n"
        "daca (nu 1) {}\n"
        "intreg invalid = \"a\" + 1;\n"
        "daca (adevarat < fals) {}\n"
        "functie text gresit() {\n"
        "    returneaza 1;\n"
        "}\n"
        "functie real suma(real x, real y) {\n"
        "    returneaza x + y;\n"
        "}\n"
        "afiseaza(suma(1, \"doi\"));\n"
        "afiseaza(suma(1));\n"
        "afiseaza(lipsa(1));\n"
        "sfarsit");

    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    VerificatorSemantic verificator;
    const std::vector<EroareSemantica> erori =
        verificator.verifica(program);

    verifica(parser.erori().empty(),
             "parserul tipurilor invalide nu produce erori");
    verifica(erori.size() == 15,
             "se raporteaza toate incompatibilitatile de tip");
}

void verificaLiterele() {
    Lexer lexer(
        "text s = \"Salut\\n\\\"Ana\\\"\";\n"
        "real x = 12.50;\n"
        "logic ok = fals;");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(lexer.erori().empty(),
             "lexerul literalelor nu produce erori");
    verifica(tokenuri.size() == 16,
             "literalurile sunt tokenizate corect");
    verifica(tokenuri[3].tip == TipToken::TextLiteral,
             "textul este recunoscut");
    verifica(tokenuri[3].text == "Salut\\n\\\"Ana\\\"",
             "escaparea textului este pastrata");
    verifica(tokenuri[8].tip == TipToken::NumarReal,
             "numarul real este recunoscut");
    verifica(tokenuri[8].text == "12.50",
             "textul numarului real este pastrat");
    verifica(tokenuri[13].tip == TipToken::Fals,
             "litera fals este recunoscuta");
}

} // namespace

int main() {
    verificaTipuriValide();
    verificaTipuriInvalide();
    verificaLiterele();
    verificaExpresieNecunoscuta();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile tipurilor au trecut.\n";
    return 0;
}
