#include "codegen.hpp"

std::string GeneratorCod::genereaza(const Program& program) const {
    std::string cod =
        "#include <iostream>\n\n"
        "int main() {\n";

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
        cod += indent + "int " + declarare->nume + " = ";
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
    }
}
