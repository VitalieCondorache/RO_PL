#include "codegen.hpp"

std::string GeneratorCod::genereaza(const Program& program) const {
    std::string cod =
        "#include <iostream>\n"
        "#include <string>\n\n";

    for (const auto& functie : program.functii) {
        cod += numeTipCpp(functie->tipReturn) + ' ';
        genereazaSemnatura(*functie, cod);
        cod += ";\n";
    }

    if (!program.functii.empty()) {
        cod += '\n';
    }

    for (const auto& functie : program.functii) {
        genereazaFunctie(*functie, cod);
    }

    cod += "int main() {\n";

    for (const auto& instructiune : program.instructiuni) {
        genereazaInstructiune(*instructiune, cod, 1);
    }

    cod += "    return 0;\n}\n";
    return cod;
}

void GeneratorCod::genereazaInstructiune(
    const Instructiune& instructiune,
    std::string& cod,
    const std::size_t nivelIndentare) const {
    const std::string indent(nivelIndentare * 4, ' ');

    if (const auto* declarare =
            dynamic_cast<const Declarare*>(&instructiune)) {
        cod += indent + numeTipCpp(declarare->tip) +
               ' ' + declarare->nume + " = ";
        genereazaExpresie(*declarare->valoare, cod);
        cod += ";\n";
        return;
    }

    if (const auto* atribuire =
            dynamic_cast<const Atribuire*>(&instructiune)) {
        cod += indent + atribuire->nume + " = ";
        genereazaExpresie(*atribuire->valoare, cod);
        cod += ";\n";
        return;
    }

    if (const auto* afisare =
            dynamic_cast<const Afisare*>(&instructiune)) {
        cod += indent + "std::cout << ";
        genereazaExpresie(*afisare->expresie, cod);
        cod += " << '\\n';\n";
        return;
    }

    if (const auto* returneaza =
            dynamic_cast<const Returneaza*>(&instructiune)) {
        cod += indent + "return ";
        genereazaExpresie(*returneaza->expresie, cod);
        cod += ";\n";
        return;
    }

    if (const auto* daca =
            dynamic_cast<const Daca*>(&instructiune)) {
        cod += indent + "if (";
        genereazaConditie(*daca->conditie, cod);
        cod += ") {\n";

        for (const auto& ramura : daca->atunci) {
            genereazaInstructiune(
                *ramura, cod, nivelIndentare + 1);
        }

        cod += indent + '}';
        if (daca->areAltFel) {
            cod += " else {\n";
            for (const auto& ramura : daca->altfel) {
                genereazaInstructiune(
                    *ramura, cod, nivelIndentare + 1);
            }
            cod += indent + '}';
        }
        cod += '\n';
        return;
    }

    if (const auto* catTimp =
            dynamic_cast<const CatTimp*>(&instructiune)) {
        cod += indent + "while (";
        genereazaConditie(*catTimp->conditie, cod);
        cod += ") {\n";

        for (const auto& instructiuneCorp : catTimp->corp) {
            genereazaInstructiune(
                *instructiuneCorp, cod, nivelIndentare + 1);
        }

        cod += indent + "}\n";
    }
}

void GeneratorCod::genereazaFunctie(
    const Functie& functie,
    std::string& cod) const {
    cod += numeTipCpp(functie.tipReturn) + ' ';
    genereazaSemnatura(functie, cod);
    cod += " {\n";

    for (const auto& instructiune : functie.corp) {
        genereazaInstructiune(*instructiune, cod, 1);
    }

    cod += "}\n\n";
}

void GeneratorCod::genereazaSemnatura(
    const Functie& functie,
    std::string& cod) const {
    cod += functie.nume + '(';
    for (std::size_t index = 0;
         index < functie.parametri.size();
         ++index) {
        if (index != 0) {
            cod += ", ";
        }
        cod += numeTipCpp(functie.parametri[index].tip) +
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
        default:
            return "int";
    }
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

    if (const auto* apel =
            dynamic_cast<const ExpresieApelFunctie*>(&expresie)) {
        cod += apel->nume + '(';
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
