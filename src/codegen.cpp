#include "codegen.hpp"

#include <algorithm>

std::string GeneratorCod::genereaza(
    const Program& program,
    const std::vector<OrigineLinie>& origini) const {
    std::string cod =
        "#include <iostream>\n"
        "#include <sstream>\n"
        "#include <string>\n"
        "#include <vector>\n\n";

    for (const Structura* structura : ordoneazaStructuri(program)) {
        emiteOrigine(cod, structura->pozitie, origini);
        cod += antetSablon(structura->sabloane);
        cod += "struct " + structura->nume;
        if (!structura->baza.empty()) {
            cod += " : public " + structura->baza;
        }
        cod += " {\n";
        for (const auto& camp : structura->campuri) {
            emiteOrigine(cod, camp.pozitie, origini);
            cod += "    " + numeTipDeclarare(camp.tip) +
                   ' ' + camp.nume + ";\n";
        }
        for (const auto& metoda : structura->metode) {
            emiteOrigine(cod, metoda->pozitie, origini);
            cod += "    " + numeTipDeclarare(metoda->tipReturn) +
                   ' ' + metoda->nume;
            genereazaParametri(*metoda, cod);
            cod += ";\n";
        }
        cod += "};\n\n";
    }

    for (const auto& functie : program.functii) {
        emiteOrigine(cod, functie->pozitie, origini);
        cod += antetSablon(functie->sabloane);
        cod += numeTipDeclarare(functie->tipReturn) + ' ';
        genereazaSemnatura(*functie, cod);
        cod += ";\n";
    }

    if (!program.functii.empty()) {
        cod += '\n';
    }

    for (const auto& functie : program.functii) {
        genereazaFunctie(*functie, cod, origini);
    }

    for (const auto& structura : program.structuri) {
        for (const auto& metoda : structura->metode) {
            genereazaMetoda(*structura, *metoda, cod, origini);
        }
    }

    cod += "int main() {\n";

    for (const auto& instructiune : program.instructiuni) {
        genereazaInstructiune(*instructiune, cod, 1, origini);
    }

    cod += "    return 0;\n}\n";
    return cod;
}

void GeneratorCod::emiteOrigine(
    std::string& cod,
    const Pozitie& pozitie,
    const std::vector<OrigineLinie>& origini) const {
    if (origini.empty()) {
        return;
    }
    const std::size_t linie = pozitie.linie > 0 ? pozitie.linie : 1;
    const std::size_t index =
        std::min(linie - 1, origini.size() - 1);
    cod += "#line " + std::to_string(origini[index].linie) + " \"" +
           escapaFisier(origini[index].fisier) + "\"\n";
}

std::string GeneratorCod::escapaFisier(const std::string& fisier) const {
    std::string rezultat;
    for (const char caracter : fisier) {
        if (caracter == '"' || caracter == '\\') {
            rezultat += '\\';
        }
        rezultat += caracter;
    }
    return rezultat;
}

void GeneratorCod::genereazaInstructiune(
    const Instructiune& instructiune,
    std::string& cod,
    const std::size_t nivelIndentare,
    const std::vector<OrigineLinie>& origini) const {
    const std::string indent(nivelIndentare * 4, ' ');

    if (const auto* declarare =
            dynamic_cast<const Declarare*>(&instructiune)) {
        emiteOrigine(cod, declarare->pozitie, origini);
        cod += indent + numeTipDeclarare(declarare->tip) +
               ' ' + declarare->nume + " = ";
        genereazaExpresie(*declarare->valoare, cod);
        cod += ";\n";
        return;
    }

    if (const auto* atribuire =
            dynamic_cast<const Atribuire*>(&instructiune)) {
        emiteOrigine(cod, atribuire->pozitie, origini);
        cod += indent;
        genereazaExpresie(*atribuire->destinatie, cod);
        cod += " = ";
        genereazaExpresie(*atribuire->valoare, cod);
        cod += ";\n";
        return;
    }

    if (const auto* afisare =
            dynamic_cast<const Afisare*>(&instructiune)) {
        emiteOrigine(cod, afisare->pozitie, origini);
        cod += indent + "std::cout << ";
        genereazaExpresie(*afisare->expresie, cod);
        cod += " << '\\n';\n";
        return;
    }

    if (const auto* apel =
            dynamic_cast<const ApelFunctieInstr*>(&instructiune)) {
        emiteOrigine(cod, apel->pozitie, origini);
        cod += indent;
        genereazaExpresie(*apel->expresie, cod);
        cod += ";\n";
        return;
    }

    if (const auto* returneaza =
            dynamic_cast<const Returneaza*>(&instructiune)) {
        emiteOrigine(cod, returneaza->pozitie, origini);
        cod += indent + "return ";
        genereazaExpresie(*returneaza->expresie, cod);
        cod += ";\n";
        return;
    }

    if (const auto* daca =
            dynamic_cast<const Daca*>(&instructiune)) {
        emiteOrigine(cod, daca->pozitie, origini);
        cod += indent + "if (";
        genereazaConditie(*daca->conditie, cod);
        cod += ") {\n";

        for (const auto& ramura : daca->atunci) {
            genereazaInstructiune(
                *ramura, cod, nivelIndentare + 1, origini);
        }

        cod += indent + '}';
        if (daca->areAltFel) {
            cod += " else {\n";
            for (const auto& ramura : daca->altfel) {
                genereazaInstructiune(
                    *ramura, cod, nivelIndentare + 1, origini);
            }
            cod += indent + '}';
        }
        cod += '\n';
        return;
    }

    if (const auto* catTimp =
            dynamic_cast<const CatTimp*>(&instructiune)) {
        emiteOrigine(cod, catTimp->pozitie, origini);
        cod += indent + "while (";
        genereazaConditie(*catTimp->conditie, cod);
        cod += ") {\n";

        for (const auto& instructiuneCorp : catTimp->corp) {
            genereazaInstructiune(
                *instructiuneCorp, cod, nivelIndentare + 1, origini);
        }

        cod += indent + "}\n";
        return;
    }

    if (const auto* pentru =
            dynamic_cast<const Pentru*>(&instructiune)) {
        emiteOrigine(cod, pentru->pozitie, origini);
        cod += indent + "for (";
        genereazaInstructiuneInHeader(*pentru->initializare, cod);
        cod += "; ";
        genereazaConditie(*pentru->conditie, cod);
        cod += "; ";
        genereazaInstructiuneInHeader(*pentru->pas, cod);
        cod += ") {\n";

        for (const auto& instructiuneCorp : pentru->corp) {
            genereazaInstructiune(
                *instructiuneCorp, cod, nivelIndentare + 1, origini);
        }

        cod += indent + "}\n";
        return;
    }

    if (const auto* pentruFiecare =
            dynamic_cast<const PentruFiecare*>(&instructiune)) {
        emiteOrigine(cod, pentruFiecare->pozitie, origini);
        cod += indent + "for (auto " + pentruFiecare->nume + " : ";
        if (dynamic_cast<const ExpresieLista*>(
                pentruFiecare->colectie.get()) != nullptr) {
            cod += "std::vector<" +
                   numeTipDeclarare(pentruFiecare->tipElement) + ">";
        }
        genereazaExpresie(*pentruFiecare->colectie, cod);
        cod += ") {\n";

        for (const auto& instructiuneCorp : pentruFiecare->corp) {
            genereazaInstructiune(
                *instructiuneCorp, cod, nivelIndentare + 1, origini);
        }

        cod += indent + "}\n";
        return;
    }

    if (const auto* opreste =
            dynamic_cast<const Opreste*>(&instructiune)) {
        emiteOrigine(cod, opreste->pozitie, origini);
        cod += indent + "break;\n";
        return;
    }

    if (const auto* continua =
            dynamic_cast<const Continua*>(&instructiune)) {
        emiteOrigine(cod, continua->pozitie, origini);
        cod += indent + "continue;\n";
        return;
    }

    if (const auto* citeste =
            dynamic_cast<const Citeste*>(&instructiune)) {
        emiteOrigine(cod, citeste->pozitie, origini);
        if (citeste->esteText) {
            cod += indent + "std::getline(std::cin >> std::ws, " +
                   citeste->nume + ");\n";
        } else {
            cod += indent + "std::cin >> " + citeste->nume + ";\n";
        }
        return;
    }
}

void GeneratorCod::genereazaInstructiuneInHeader(
    const Instructiune& instructiune,
    std::string& cod) const {
    if (const auto* declarare =
            dynamic_cast<const Declarare*>(&instructiune)) {
        cod += numeTipDeclarare(declarare->tip) + ' ' +
               declarare->nume + " = ";
        genereazaExpresie(*declarare->valoare, cod);
        return;
    }
    if (const auto* atribuire =
            dynamic_cast<const Atribuire*>(&instructiune)) {
        genereazaExpresie(*atribuire->destinatie, cod);
        cod += " = ";
        genereazaExpresie(*atribuire->valoare, cod);
    }
}

void GeneratorCod::genereazaFunctie(
    const Functie& functie,
    std::string& cod,
    const std::vector<OrigineLinie>& origini) const {
    emiteOrigine(cod, functie.pozitie, origini);
    cod += antetSablon(functie.sabloane);
    cod += numeTipDeclarare(functie.tipReturn) + ' ';
    genereazaSemnatura(functie, cod);
    cod += " {\n";

    for (const auto& instructiune : functie.corp) {
        genereazaInstructiune(*instructiune, cod, 1, origini);
    }

    cod += "}\n\n";
}

void GeneratorCod::genereazaMetoda(
    const Structura& structura,
    const Functie& metoda,
    std::string& cod,
    const std::vector<OrigineLinie>& origini) const {
    emiteOrigine(cod, metoda.pozitie, origini);
    cod += antetSablon(structura.sabloane);
    cod += numeTipDeclarare(metoda.tipReturn) + ' ' +
           numeClasa(structura) + "::" + metoda.nume;
    genereazaParametri(metoda, cod);
    cod += " {\n";

    for (const auto& instructiune : metoda.corp) {
        genereazaInstructiune(*instructiune, cod, 1, origini);
    }

    cod += "}\n\n";
}

void GeneratorCod::genereazaSemnatura(
    const Functie& functie,
    std::string& cod) const {
    cod += functie.nume;
    genereazaParametri(functie, cod);
}

void GeneratorCod::genereazaParametri(
    const Functie& functie,
    std::string& cod) const {
    cod += '(';
    for (std::size_t index = 0;
         index < functie.parametri.size();
         ++index) {
        if (index != 0) {
            cod += ", ";
        }
        cod += numeTipDeclarare(functie.parametri[index].tip) +
               ' ' + functie.parametri[index].nume;
    }

    cod += ')';
}

std::string GeneratorCod::numeTipCpp(const TipData tip) const {
    switch (tip) {
        case TipData::Text:
            return "std::string";
        case TipData::Logic:
            return "bool";
        case TipData::Real:
            return "double";
        case TipData::Nimic:
            return "void";
        default:
            return "int";
    }

}

std::string GeneratorCod::numeTipDeclarare(
    const TipValoare& tip) const {
    std::string rezultat =
        tip.tipStructura.empty() ? numeTipCpp(tip.tip) :
                                   tip.tipStructura;
    if (!tip.argumenteSablon.empty()) {
        rezultat += '<';
        for (std::size_t index = 0;
             index < tip.argumenteSablon.size();
             ++index) {
            if (index != 0) {
                rezultat += ", ";
            }
            rezultat += numeTipDeclarare(tip.argumenteSablon[index]);
        }
        rezultat += '>';
    }
    if (tip.esteTablou) {
        for (std::size_t nivel = 0;
             nivel < tip.dimensiuniTablou;
             ++nivel) {
            rezultat = "std::vector<" + rezultat + ">";
        }
    }
    if (tip.estePointer) {
        rezultat += '*';
    }
    return rezultat;
}

std::string GeneratorCod::antetSablon(
    const std::vector<std::string>& nume) const {
    if (nume.empty()) {
        return "";
    }
    std::string antet = "template <";
    for (std::size_t index = 0; index < nume.size(); ++index) {
        if (index != 0) {
            antet += ", ";
        }
        antet += "typename " + nume[index];
    }
    antet += ">\n";
    return antet;
}

std::string GeneratorCod::numeClasa(
    const Structura& structura) const {
    if (structura.sabloane.empty()) {
        return structura.nume;
    }
    std::string rezultat = structura.nume + '<';
    for (std::size_t index = 0;
         index < structura.sabloane.size();
         ++index) {
        if (index != 0) {
            rezultat += ", ";
        }
        rezultat += structura.sabloane[index];
    }
    rezultat += '>';
    return rezultat;
}

void GeneratorCod::genereazaConversie(
    const ExpresieConversie& conversie,
    std::string& cod) const {
    if (conversie.tinta == conversie.sursaTip) {
        if (conversie.tinta == TipData::Text) {
            cod += "std::string(";
            genereazaExpresie(*conversie.valoare, cod);
            cod += ')';
        } else {
            genereazaExpresie(*conversie.valoare, cod);
        }
        return;
    }
    if (conversie.tinta == TipData::Text) {
        if (conversie.sursaTip == TipData::Logic) {
            cod += "((";
            genereazaExpresie(*conversie.valoare, cod);
            cod += ") ? std::string(\"adevarat\") : std::string(\"fals\"))";
            return;
        }
        if (conversie.sursaTip == TipData::Real) {
            cod += "[&]() { std::ostringstream o; o << (";
            genereazaExpresie(*conversie.valoare, cod);
            cod += "); return o.str(); }()";
            return;
        }
        cod += "std::to_string(";
        genereazaExpresie(*conversie.valoare, cod);
        cod += ')';
        return;
    }
    if (conversie.tinta == TipData::Intreg) {
        if (conversie.sursaTip == TipData::Text) {
            cod += "std::stoi(";
            genereazaExpresie(*conversie.valoare, cod);
            cod += ')';
            return;
        }
        if (conversie.sursaTip == TipData::Logic) {
            cod += "((";
            genereazaExpresie(*conversie.valoare, cod);
            cod += ") ? 1 : 0)";
            return;
        }
        cod += "static_cast<int>(";
        genereazaExpresie(*conversie.valoare, cod);
        cod += ')';
        return;
    }
    if (conversie.sursaTip == TipData::Text) {
        cod += "std::stod(";
        genereazaExpresie(*conversie.valoare, cod);
        cod += ')';
        return;
    }
    if (conversie.sursaTip == TipData::Logic) {
        cod += "((";
        genereazaExpresie(*conversie.valoare, cod);
        cod += ") ? 1.0 : 0.0)";
        return;
    }
    cod += "static_cast<double>(";
    genereazaExpresie(*conversie.valoare, cod);
    cod += ')';
}

void GeneratorCod::genereazaMetodaTablou(
    const ExpresieApelMetoda& apel,
    std::string& cod) const {
    if (apel.nume == "lungime") {
        cod += "static_cast<int>(";
        genereazaExpresie(*apel.baza, cod);
        cod += ".size())";
        return;
    }

    if (apel.nume == "adauga") {
        genereazaExpresie(*apel.baza, cod);
        cod += ".push_back(";
        genereazaExpresie(*apel.argumente[0], cod);
        cod += ')';
        return;
    }

    if (apel.nume == "sterge") {
        genereazaExpresie(*apel.baza, cod);
        cod += ".pop_back()";
        return;
    }

    if (apel.nume == "goleste") {
        genereazaExpresie(*apel.baza, cod);
        cod += ".clear()";
        return;
    }

    if (apel.nume == "ultimul") {
        genereazaExpresie(*apel.baza, cod);
        cod += ".back()";
        return;
    }

    cod += "[&]() { auto&& t = ";
    genereazaExpresie(*apel.baza, cod);
    cod += "; t.insert(t.begin() + (";
    genereazaExpresie(*apel.argumente[0], cod);
    cod += "), ";
    genereazaExpresie(*apel.argumente[1], cod);
    cod += "); }()";
}

std::vector<const Structura*> GeneratorCod::ordoneazaStructuri(
    const Program& program) const {
    std::vector<const Structura*> rezultat;
    std::vector<bool> emis(program.structuri.size(), false);
    while (rezultat.size() < program.structuri.size()) {
        bool progres = false;
        for (std::size_t index = 0;
             index < program.structuri.size();
             ++index) {
            if (emis[index]) {
                continue;
            }
            const Structura& structura = *program.structuri[index];
            bool gata = true;
            for (std::size_t altul = 0;
                 altul < program.structuri.size();
                 ++altul) {
                if (altul == index || emis[altul]) {
                    continue;
                }
                if (depindeDe(
                        structura,
                        program.structuri[altul]->nume)) {
                    gata = false;
                    break;
                }
            }
            if (gata) {
                rezultat.push_back(&structura);
                emis[index] = true;
                progres = true;
            }
        }
        if (!progres) {
            for (std::size_t index = 0;
                 index < program.structuri.size();
                 ++index) {
                if (!emis[index]) {
                    rezultat.push_back(program.structuri[index].get());
                    emis[index] = true;
                }
            }
        }
    }
    return rezultat;
}

bool GeneratorCod::depindeDe(
    const Structura& structura,
    const std::string& nume) const {
    if (structura.baza == nume) {
        return true;
    }
    for (const auto& camp : structura.campuri) {
        if (tipFolosesteStructura(camp.tip, nume)) {
            return true;
        }
    }
    return false;
}

bool GeneratorCod::tipFolosesteStructura(
    const TipValoare& tip,
    const std::string& nume) const {
    if (tip.tipStructura == nume) {
        return true;
    }
    for (const auto& argument : tip.argumenteSablon) {
        if (tipFolosesteStructura(argument, nume)) {
            return true;
        }
    }
    return false;
}

void GeneratorCod::genereazaConditie(
    const Expresie& expresie,
    std::string& cod) const {
    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        genereazaExpresie(*comparatie->stanga, cod);
        cod += ' ';
        cod += comparatie->operatie;
        cod += ' ';
        genereazaExpresie(*comparatie->dreapta, cod);
        return;
    }

    if (const auto* logica =
            dynamic_cast<const ExpresieLogica*>(&expresie)) {
        cod += '(';
        genereazaExpresie(*logica->stanga, cod);
        cod += logica->operatie == "si" ? " && " : " || ";
        genereazaExpresie(*logica->dreapta, cod);
        cod += ')';
        return;
    }

    if (const auto* negare =
            dynamic_cast<const ExpresieNegare*>(&expresie)) {
        cod += "(!";
        genereazaExpresie(*negare->expresie, cod);
        cod += ')';
        return;
    }

    genereazaExpresie(expresie, cod);
}

void GeneratorCod::genereazaExpresie(
    const Expresie& expresie,
    std::string& cod) const {
    if (const auto* numar =
            dynamic_cast<const ExpresieNumar*>(&expresie)) {
        cod += std::to_string(numar->valoare);
        return;
    }

    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        cod += variabila->nume;
        return;
    }

    if (const auto* real =
            dynamic_cast<const ExpresieNumarReal*>(&expresie)) {
        cod += real->text;
        return;
    }

    if (const auto* text =
            dynamic_cast<const ExpresieText*>(&expresie)) {
        cod += '"' + text->valoare + '"';
        return;
    }

    if (const auto* logic =
            dynamic_cast<const ExpresieLogic*>(&expresie)) {
        cod += logic->valoare ? "true" : "false";
        return;
    }

    if (const auto* conversie =
            dynamic_cast<const ExpresieConversie*>(&expresie)) {
        genereazaConversie(*conversie, cod);
        return;
    }

    if (const auto* lista =
            dynamic_cast<const ExpresieLista*>(&expresie)) {
        cod += '{';
        for (std::size_t index = 0;
             index < lista->elemente.size();
             ++index) {
            if (index != 0) {
                cod += ", ";
            }
            genereazaExpresie(*lista->elemente[index], cod);
        }
        cod += '}';
        return;
    }

    if (const auto* indexare =
            dynamic_cast<const ExpresieIndexare*>(&expresie)) {
        genereazaExpresie(*indexare->baza, cod);
        cod += '[';
        genereazaExpresie(*indexare->index, cod);
        cod += ']';
        return;
    }

    if (const auto* membru =
            dynamic_cast<const ExpresieMembru*>(&expresie)) {
        const bool paranteze =
            dynamic_cast<const ExpresieDereferentiere*>(
                membru->baza.get()) != nullptr;
        if (paranteze) {
            cod += '(';
        }
        genereazaExpresie(*membru->baza, cod);
        if (paranteze) {
            cod += ')';
        }
        cod += '.';
        cod += membru->membru;
        return;
    }

    if (const auto* adresa =
            dynamic_cast<const ExpresieAdresa*>(&expresie)) {
        cod += '&';
        genereazaExpresie(*adresa->expresie, cod);
        return;
    }

    if (const auto* dereferentiere =
            dynamic_cast<const ExpresieDereferentiere*>(&expresie)) {
        cod += '*';
        genereazaExpresie(*dereferentiere->expresie, cod);
        return;
    }

    if (const auto* binara =
            dynamic_cast<const ExpresieBinara*>(&expresie)) {
        cod += '(';
        genereazaExpresie(*binara->stanga, cod);
        cod += ' ';
        cod += binara->operatie;
        cod += ' ';
        genereazaExpresie(*binara->dreapta, cod);
        cod += ')';
        return;
    }

    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        cod += '(';
        genereazaExpresie(*comparatie->stanga, cod);
        cod += ' ';
        cod += comparatie->operatie;
        cod += ' ';
        genereazaExpresie(*comparatie->dreapta, cod);
        cod += ')';
        return;
    }

    if (const auto* logica =
            dynamic_cast<const ExpresieLogica*>(&expresie)) {
        cod += '(';
        genereazaExpresie(*logica->stanga, cod);
        cod += logica->operatie == "si" ? " && " : " || ";
        genereazaExpresie(*logica->dreapta, cod);
        cod += ')';
        return;
    }

    if (const auto* negare =
            dynamic_cast<const ExpresieNegare*>(&expresie)) {
        cod += "(!";
        genereazaExpresie(*negare->expresie, cod);
        cod += ')';
        return;
    }

    if (const auto* minus =
            dynamic_cast<const ExpresieMinus*>(&expresie)) {
        cod += "-(";
        genereazaExpresie(*minus->expresie, cod);
        cod += ')';
        return;
    }

    if (const auto* apelMetoda =
            dynamic_cast<const ExpresieApelMetoda*>(&expresie)) {
        if (apelMetoda->tablou) {
            genereazaMetodaTablou(*apelMetoda, cod);
            return;
        }
        const bool paranteze =
            dynamic_cast<const ExpresieDereferentiere*>(
                apelMetoda->baza.get()) != nullptr;
        if (paranteze) {
            cod += '(';
        }
        genereazaExpresie(*apelMetoda->baza, cod);
        if (paranteze) {
            cod += ')';
        }
        cod += '.';
        cod += apelMetoda->nume;
        cod += '(';
        for (std::size_t index = 0;
             index < apelMetoda->argumente.size();
             ++index) {
            if (index != 0) {
                cod += ", ";
            }
            genereazaExpresie(*apelMetoda->argumente[index], cod);
        }
        cod += ')';
        return;
    }

    if (const auto* apel =
            dynamic_cast<const ExpresieApelFunctie*>(&expresie)) {
        cod += apel->nume;
        if (!apel->argumenteSablon.empty()) {
            cod += '<';
            for (std::size_t index = 0;
                 index < apel->argumenteSablon.size();
                 ++index) {
                if (index != 0) {
                    cod += ", ";
                }
                cod += numeTipDeclarare(apel->argumenteSablon[index]);
            }
            cod += '>';
        }
        cod += '(';
        for (std::size_t index = 0;
             index < apel->argumente.size();
             ++index) {
            if (index != 0) {
                cod += ", ";
            }
            genereazaExpresie(*apel->argumente[index], cod);
        }
        cod += ')';
    }
}
