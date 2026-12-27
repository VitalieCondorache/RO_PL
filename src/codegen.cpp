#include "codegen.hpp"

#include <sstream>

std::string GeneratorCod::genereaza(const Program& program) const {
    std::string cod =
        "#include <iostream>\n\n"
        "int main() {\n";

    for (const auto& instructiune : program.instructiuni) {
        genereazaInstructiune(*instructiune, cod);
    }

    cod += "    return 0;\n}\n";
    return cod;
}

void GeneratorCod::genereazaInstructiune(
    const Instructiune& instructiune,
    std::string& cod) const {
    if (const auto* declarare =
            dynamic_cast<const Declarare*>(&instructiune)) {
        cod += "    int " + declarare->nume + " = ";
        genereazaExpresie(*declarare->valoare, cod);
        cod += ";\n";
        return;
    }

    if (const auto* atribuire =
            dynamic_cast<const Atribuire*>(&instructiune)) {
        cod += "    " + atribuire->nume + " = ";
        genereazaExpresie(*atribuire->valoare, cod);
        cod += ";\n";
        return;
    }

    if (const auto* afisare =
            dynamic_cast<const Afisare*>(&instructiune)) {
        cod += "    std::cout << ";
        genereazaExpresie(*afisare->expresie, cod);
        cod += " << '\\n';\n";
    }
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
    }
}
