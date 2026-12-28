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

bool contineEroareSintaxa(
    const std::vector<EroareSintaxa>& erori,
    const std::string& fragment) {
    for (const auto& eroare : erori) {
        if (eroare.mesaj.find(fragment) != std::string::npos) {
            return true;
        }
    }
    return false;
}

std::string sursaMinusValida() {
    return
        "incepe\n"
        "    functie intreg negativ(intreg v) {\n"
        "        returneaza -v;\n"
        "    }\n"
        "    functie intreg dubluNegativ(intreg v) {\n"
        "        returneaza -(-v);\n"
        "    }\n"
        "    functie intreg dublu(intreg v) {\n"
        "        returneaza v * 2;\n"
        "    }\n"
        "    intreg x = 5;\n"
        "    afiseaza(-x);\n"
        "    afiseaza(-(-x));\n"
        "    afiseaza(-0);\n"
        "    afiseaza(-(0 - 5));\n"
        "    afiseaza(-5 * 2);\n"
        "    afiseaza(2 * -5);\n"
        "    afiseaza(2 - -3);\n"
        "    afiseaza(--5);\n"
        "    afiseaza(-(0 - 2147483647 - 1));\n"
        "    afiseaza(-2147483648);\n"
        "    real r = -2.5;\n"
        "    afiseaza(r);\n"
        "    afiseaza(-r);\n"
        "    real zero = -0.0;\n"
        "    afiseaza(zero);\n"
        "    afiseaza(negativ(x));\n"
        "    afiseaza(dubluNegativ(x));\n"
        "    afiseaza(-dublu(1));\n"
        "sfarsit\n";
}

void verificaMinusValid() {
    const std::string sursa = sursaMinusValida();
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "programul cu minus unar se parseaza");

    VerificatorSemantic verificator;
    const auto erori = verificator.verifica(program);
    verifica(erori.empty(),
             "programul cu minus unar este valid semantic");

    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);
    GeneratorCod generator;
    const std::string cod = generator.genereaza(program);

    verifica(contine(cod, "return -(v);"),
             "minusul unar pe parametru ajunge in codul C++");
    verifica(contine(cod, "return v;"),
             "dublul minus unar pe variabila este simplificat");
    verifica(contine(cod, "std::cout << -5 << '\\n';"),
             "minusul pe constanta este pliat");
    verifica(contine(cod, "std::cout << 5 << '\\n';"),
             "dublul minus si scaderea cu negativ sunt pliate");
    verifica(contine(cod, "std::cout << 0 << '\\n';"),
             "minus zero intreg este pliat");
    verifica(contine(cod, "std::cout << -10 << '\\n';"),
             "inmultirea cu numar negativ este pliata");
    verifica(contine(cod, "-(-2147483648)"),
             "negarea valorii minime intregi nu depaseste domeniul");
    verifica(contine(cod, "std::cout << -2147483648 << '\\n';"),
             "numarul minim intreg este acceptat direct");
    verifica(contine(cod, "-(dublu(1))"),
             "minusul unar ramane in fata unui apel");
    verifica(contine(cod, "std::cout << -2.5 << '\\n';") &&
                 contine(cod, "std::cout << 2.5 << '\\n';"),
             "minusul pe real si dublul minus real sunt pliate");
    verifica(contine(cod, "std::cout << -0.0 << '\\n';"),
             "minusul pe zero real este pastrat");
}

void verificaEroriMinus() {
    const std::string sursa =
        "incepe\n"
        "    text s = \"Ana\";\n"
        "    afiseaza(-s);\n"
        "sfarsit\n";
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "eroarea de minus se verifica dupa parsare");
    VerificatorSemantic verificator;
    const auto erori = verificator.verifica(program);
    verifica(contineEroare(erori,
                           "operatorul '-' necesita o valoare numerica"),
             "minusul unar cere o valoare numerica");

    Lexer lexerGol("-");
    Parser parserGol(lexerGol.analizeaza());
    parserGol.analizeaza();
    verifica(!parserGol.erori().empty(),
             "minusul fara operand produce eroare de sintaxa");

    std::string numarUrias = "1";
    numarUrias += std::string(400, '0');
    numarUrias += ".0";
    const std::string sursaRealUrias =
        "incepe\n    afiseaza(" + numarUrias + ");\nsfarsit\n";
    Lexer lexerRealUrias(sursaRealUrias);
    Parser parserRealUrias(lexerRealUrias.analizeaza());
    parserRealUrias.analizeaza();
    verifica(contineEroareSintaxa(
                 parserRealUrias.erori(),
                 "numarul real este prea mare"),
             "numarul real urias este raportat fara exceptie");

    const std::string numarIntregUrias(40, '9');
    const std::vector<std::string> surseIntregiUriase = {
        "incepe\n    afiseaza(" + numarIntregUrias + ");\nsfarsit\n",
        "incepe\n    afiseaza(-" + numarIntregUrias + ");\nsfarsit\n"
    };
    for (const std::string& sursaUrias : surseIntregiUriase) {
        Lexer lexerUrias(sursaUrias);
        Parser parserUrias(lexerUrias.analizeaza());
        parserUrias.analizeaza();
        verifica(contineEroareSintaxa(
                     parserUrias.erori(),
                     "numarul intreg este prea mare"),
                 "numarul intreg urias este raportat fara exceptie");
    }

    const std::string sursaSablonTablou =
        "incepe\n"
        "    sablon T\n"
        "    functie T incercare(T[] v) {\n"
        "        returneaza -v;\n"
        "    }\n"
        "sfarsit\n";
    Lexer lexerTablou(sursaSablonTablou);
    Parser parserTablou(lexerTablou.analizeaza());
    Program programTablou = parserTablou.analizeaza();
    VerificatorSemantic verificatorTablou;
    const auto eroriTablou = verificatorTablou.verifica(programTablou);
    verifica(contineEroare(
                 eroriTablou,
                 "operatorul '-' necesita o valoare numerica"),
             "minusul unar respinge tablourile sablon");
}

void verificaMinusSabloane() {
    const std::string valida =
        "incepe\n"
        "    sablon T\n"
        "    functie T negativT(T x) {\n"
        "        returneaza -x;\n"
        "    }\n"
        "    sablon T\n"
        "    functie T negativPlus(T x) {\n"
        "        returneaza -(x + 1);\n"
        "    }\n"
        "    afiseaza(negativT(5));\n"
        "    afiseaza(negativT(1.5));\n"
        "    afiseaza(negativPlus(5));\n"
        "sfarsit\n";
    Lexer lexer(valida);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "sablonul cu minus unar se parseaza");
    VerificatorSemantic verificator;
    const auto erori = verificator.verifica(program);
    verifica(erori.empty(),
             "sablonul cu minus unar este valid semantic");

    const std::string invalida =
        "incepe\n"
        "    sablon T\n"
        "    functie T negativT(T x) {\n"
        "        returneaza -x;\n"
        "    }\n"
        "    afiseaza(negativT(\"Ana\"));\n"
        "sfarsit\n";
    Lexer lexerInvalida(invalida);
    Parser parserInvalida(lexerInvalida.analizeaza());
    Program programInvalida = parserInvalida.analizeaza();
    VerificatorSemantic verificatorInvalida;
    const auto eroriInvalide = verificatorInvalida.verifica(programInvalida);
    verifica(contineEroare(
                 eroriInvalide,
                 "functia 'negativT' nu accepta tipul text pentru "
                 "parametrul sablon 'T': necesita numere (intreg sau "
                 "real)"),
             "minusul unar pe sablon cere numere la instantiere");
}

bool parserAreEroareCu(
    const std::vector<EroareSintaxa>& erori,
    const std::string& fragment) {
    return contineEroareSintaxa(erori, fragment);
}

void verificaAdancimeMaxima() {
    const std::string paranteze =
        "incepe\n    afiseaza(" + std::string(500, '(') + "1" +
        std::string(500, ')') + ");\nsfarsit\n";
    Lexer lexerParanteze(paranteze);
    Parser parserParanteze(lexerParanteze.analizeaza());
    parserParanteze.analizeaza();
    verifica(parserAreEroareCu(
                 parserParanteze.erori(),
                 "prea adanc imbricate"),
             "parantezele foarte adanci sunt raportate fara crash");

    const std::string minusuri =
        "incepe\n    afiseaza(" + std::string(500, '-') +
        "1);\nsfarsit\n";
    Lexer lexerMinusuri(minusuri);
    Parser parserMinusuri(lexerMinusuri.analizeaza());
    parserMinusuri.analizeaza();
    verifica(parserAreEroareCu(
                 parserMinusuri.erori(),
                 "prea adanc imbricate"),
             "minusurile foarte multe sunt raportate fara crash");

    std::string blocuri = "incepe\n";
    for (int index = 0; index < 500; ++index) {
        blocuri += "    daca (adevarat) {\n";
    }
    blocuri += "        afiseaza(1);\n";
    for (int index = 0; index < 500; ++index) {
        blocuri += "    }\n";
    }
    blocuri += "sfarsit\n";
    Lexer lexerBlocuri(blocuri);
    Parser parserBlocuri(lexerBlocuri.analizeaza());
    parserBlocuri.analizeaza();
    verifica(parserAreEroareCu(
                 parserBlocuri.erori(),
                 "prea adanc imbricat"),
             "blocurile foarte adanci sunt raportate fara crash");
}

} // namespace

int main() {
    verificaMinusValid();
    verificaEroriMinus();
    verificaMinusSabloane();
    verificaAdancimeMaxima();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile minusului unar au trecut.\n";
    return 0;
}
