#include "../src/lexer.hpp"

#include <iostream>
#include <string>
#include <vector>

struct LexerTestAccess {
    static void avanseaza(Lexer& lexer) {
        lexer.avanseaza();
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

void verificaDacaSiComparatii() {
    Lexer lexer("daca (x >= 0) { } altfel { }");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 12, "tokenurile pentru daca");
    verifica(tokenuri[0].tip == TipToken::Daca, "cuvantul daca");
    verifica(tokenuri[1].tip == TipToken::ParantezaStanga,
             "paranteza din daca");
    verifica(tokenuri[3].tip == TipToken::MaiMareSauEgal,
             "operatorul mai mare sau egal");
    verifica(tokenuri[3].text == ">=", "textul operatorului");
    verifica(tokenuri[6].tip == TipToken::AccoladaStanga,
             "accolada stanga");
    verifica(tokenuri[7].tip == TipToken::AccoladaDreapta,
             "accolada dreapta");
    verifica(tokenuri[8].tip == TipToken::AltFel,
             "cuvantul altfel");
    verifica(lexer.erori().empty(), "fara erori pentru daca");
}

void verificaCatTimp() {
    Lexer lexer("cat timp (x < 3) { }");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 10, "tokenurile pentru cat timp");
    verifica(tokenuri[0].tip == TipToken::Cat, "cuvantul cat");
    verifica(tokenuri[1].tip == TipToken::Timp, "cuvantul timp");
    verifica(tokenuri[2].tip == TipToken::ParantezaStanga,
             "paranteza din cat timp");
    verifica(tokenuri[4].tip == TipToken::MaiMic,
             "operatorul din cat timp");
    verifica(tokenuri[7].tip == TipToken::AccoladaStanga,
             "accolada din cat timp");
    verifica(lexer.erori().empty(), "fara erori pentru cat timp");
}

void verificaCuvinteAvansateSiComentarii() {
    Lexer lexer(
        "structura clasa importa // comentariu\n"
        "clasa");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 5,
             "cuvintele avansate sunt tokenizate");
    verifica(tokenuri[0].tip == TipToken::Structura,
             "cuvantul structura");
    verifica(tokenuri[1].tip == TipToken::Clasa,
             "cuvantul clasa");
    verifica(tokenuri[2].tip == TipToken::Importa,
             "cuvantul importa");
    verifica(tokenuri[3].tip == TipToken::Clasa,
             "clasa dupa comentariu");
    verifica(lexer.erori().empty(),
             "comentariul // nu produce erori");
}

void verificaFunctieSiApel() {
    Lexer lexer(
        "functie aduna(intreg x, intreg y) { "
        "returneaza x + y; }");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 17,
             "tokenurile pentru functie sunt corecte");
    verifica(tokenuri[0].tip == TipToken::Functie,
             "cuvantul functie");
    verifica(tokenuri[2].tip == TipToken::ParantezaStanga,
             "paranteza functiei");
    verifica(tokenuri[3].tip == TipToken::Intreg,
             "tipul parametrului");
    verifica(tokenuri[5].tip == TipToken::Virgula,
             "virgula dintre parametri");
    verifica(tokenuri[9].tip == TipToken::AccoladaStanga,
             "accolada functiei");
    verifica(tokenuri[10].tip == TipToken::Returneaza,
             "cuvantul returneaza");
    verifica(lexer.erori().empty(), "fara erori pentru functie");
}

void verificaOperatoriSiErori() {
    Lexer lexer("-*/==!=< <= > >= ! =");
    const std::vector<Token> tokenuri = lexer.analizeaza();

    verifica(tokenuri.size() == 12, "toate operatorii sunt tokenizati");
    verifica(tokenuri[0].tip == TipToken::Minus, "operatorul minus");
    verifica(tokenuri[1].tip == TipToken::Inmultire,
             "operatorul inmultire");
    verifica(tokenuri[2].tip == TipToken::Impartire,
             "operatorul impartire");
    verifica(tokenuri[3].tip == TipToken::EgalEgal,
             "operatorul egal egal");
    verifica(tokenuri[4].tip == TipToken::Diferit,
             "operatorul diferit");
    verifica(tokenuri[5].tip == TipToken::MaiMic,
             "operatorul mai mic");
    verifica(tokenuri[6].tip == TipToken::MaiMicSauEgal,
             "operatorul mai mic sau egal");
    verifica(tokenuri[7].tip == TipToken::MaiMare,
             "operatorul mai mare");
    verifica(tokenuri[8].tip == TipToken::MaiMareSauEgal,
             "operatorul mai mare sau egal");
    verifica(tokenuri[9].tip == TipToken::Nu,
             "operatorul nu");
    verifica(tokenuri[10].tip == TipToken::Egal,
             "egalul dupa operatorul nu");
    verifica(lexer.erori().empty(),
             "operatorul nu nu produce eroare");
}

void verificaCaractereLaSfarsit() {
    Lexer egalLaSfarsit("=");
    const std::vector<Token> tokenuri = egalLaSfarsit.analizeaza();

    verifica(tokenuri.size() == 2,
             "egalul de la sfarsit este tokenizat");
    verifica(tokenuri[0].tip == TipToken::Egal,
             "egalul de la sfarsit este egal simplu");

    Lexer lexerGol("");
    LexerTestAccess::avanseaza(lexerGol);
    verifica(lexerGol.erori().empty(),
             "avanseaza la sfarsit nu produce eroare");
}

void verificaEroriText() {
    const std::vector<std::string> surse = {
        "\"text\n",
        "\"text\\",
        "\"text\\q\"",
        "\"text"
    };

    for (const std::string& sursa : surse) {
        Lexer lexer(sursa);
        lexer.analizeaza();
        verifica(!lexer.erori().empty(),
                 "textul invalid produce eroare");
    }
}

void verificaBomSiCuvinteRezervate() {
    const std::string sursaBom =
        std::string("\xEF\xBB\xBF") + "incepe\nsfarsit\n";
    Lexer lexerBom(sursaBom);
    const std::vector<Token> tokenuriBom = lexerBom.analizeaza();
    verifica(lexerBom.erori().empty(), "BOM-ul UTF-8 este ignorat");
    verifica(tokenuriBom.size() == 3, "tokenurile dupa BOM");
    verifica(tokenuriBom[0].tip == TipToken::Incepe &&
                 tokenuriBom[0].linie == 1 &&
                 tokenuriBom[0].coloana == 1,
             "primul token dupa BOM are pozitia 1:1");
    verifica(tokenuriBom[1].tip == TipToken::Sfarsit,
             "cuvantul sfarsit dupa BOM");

    Lexer lexerRezervat("incepe\nintreg int = 5;\nsfarsit\n");
    lexerRezervat.analizeaza();
    verifica(lexerRezervat.erori().size() == 1,
             "un singur nume rezervat raportat");
    verifica(lexerRezervat.erori()[0].mesaj.find("'int'") !=
                 std::string::npos,
             "mesajul pentru numele rezervat");
    verifica(lexerRezervat.erori()[0].linie == 2 &&
                 lexerRezervat.erori()[0].coloana == 8,
             "pozitia numelui rezervat");

    Lexer lexerStd("incepe\nintreg std = 5;\nsfarsit\n");
    lexerStd.analizeaza();
    verifica(lexerStd.erori().size() == 1,
             "numele std este rezervat");
}

} // namespace

int main() {
    verificaTokenuri();
    verificaPozitiiSiErori();
    verificaDacaSiComparatii();
    verificaCatTimp();
    verificaFunctieSiApel();
    verificaCuvinteAvansateSiComentarii();
    verificaOperatoriSiErori();
    verificaCaractereLaSfarsit();
    verificaEroriText();
    verificaBomSiCuvinteRezervate();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile lexerului au trecut.\n";
    return 0;
}
