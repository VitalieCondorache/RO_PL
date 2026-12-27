#include "../src/lexer.hpp"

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

void verificaTokenuri() {
    Lexer lexer(
        "incepe\n"
        "intreg valoare = 12;\n"
        "afiseaza(valoare + 2);\n"
        "sfarsit");

    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 15, "numarul de tokenuri");
    verifica(tokenuri[0].tip == TipToken::Incepe, "cuvantul incepe");
    verifica(tokenuri[1].tip == TipToken::Intreg, "cuvantul intreg");
    verifica(tokenuri[2].tip == TipToken::Identificator,
             "identificatorul");
    verifica(tokenuri[2].text == "valoare", "textul identificatorului");
    verifica(tokenuri[3].tip == TipToken::Egal, "operatorul egal");
    verifica(tokenuri[4].tip == TipToken::Numar, "numarul");
    verifica(tokenuri[4].text == "12", "textul numarului");
    verifica(tokenuri[5].tip == TipToken::PunctSiVirgula,
             "punctul si virgula");
    verifica(tokenuri[6].tip == TipToken::Afiseaza,
             "cuvantul afiseaza");
    verifica(tokenuri[7].tip == TipToken::ParantezaStanga,
             "paranteza stanga");
    verifica(tokenuri[8].tip == TipToken::Identificator,
             "identificatorul din expresie");
    verifica(tokenuri[9].tip == TipToken::Plus, "operatorul plus");
    verifica(tokenuri[10].tip == TipToken::Numar,
             "numarul din expresie");
    verifica(tokenuri[11].tip == TipToken::ParantezaDreapta,
             "paranteza dreapta");
    verifica(tokenuri[12].tip == TipToken::PunctSiVirgula,
             "punctul si virgula din afisare");
    verifica(tokenuri[13].tip == TipToken::Sfarsit,
             "cuvantul sfarsit");
    verifica(tokenuri[14].tip == TipToken::SfarsitFisier,
             "sfarsitul fisierului");
    verifica(lexer.erori().empty(), "fara erori lexicale");
}

void verificaPozitiiSiErori() {
    Lexer lexer("incepe\n  @");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 2, "tokenuri cu caracter invalid");
    verifica(tokenuri[0].linie == 1 && tokenuri[0].coloana == 1,
             "pozitia cuvantului incepe");
    verifica(tokenuri[1].tip == TipToken::SfarsitFisier,
             "sfarsitul fisierului dupa eroare");
    verifica(lexer.erori().size() == 1, "o eroare lexica");
    verifica(lexer.erori()[0].linie == 2, "linia erorii");
    verifica(lexer.erori()[0].coloana == 3, "coloana erorii");
}

} // namespace

int main() {
    verificaTokenuri();
    verificaPozitiiSiErori();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile lexerului au trecut.\n";
    return 0;
}
