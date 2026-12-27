#include "semantic.hpp"

#include <typeinfo>

std::vector<EroareSemantica> VerificatorSemantic::verifica(
    const Program& program) {
    variabile_.clear();
    erori_.clear();

    for (const auto& instructiune : program.instructiuni) {
        verificaInstructiune(*instructiune);
    }

    return erori_;
}

void VerificatorSemantic::verificaInstructiune(
    const Instructiune& instructiune) {
    if (const auto* declarare = dynamic_cast<const Declarare*>(
            &instructiune)) {
        if (!variabile_.insert(declarare->nume).second) {
            adaugaEroare(
                "variabila '" + declarare->nume +
                    "' este declarata de doua ori",
                declarare->pozitie);
        }
        verificaExpresie(*declarare->valoare);
        return;
    }

    if (const auto* atribuire = dynamic_cast<const Atribuire*>(
            &instructiune)) {
        if (variabile_.find(atribuire->nume) == variabile_.end()) {
            adaugaEroare(
                "variabila '" + atribuire->nume +
                    "' nu este declarata",
                atribuire->pozitie);
        }
        verificaExpresie(*atribuire->valoare);
        return;
    }

    if (const auto* afisare = dynamic_cast<const Afisare*>(
            &instructiune)) {
        verificaExpresie(*afisare->expresie);
    }
}

void VerificatorSemantic::verificaExpresie(
    const Expresie& expresie) {
    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        if (variabile_.find(variabila->nume) == variabile_.end()) {
            adaugaEroare(
                "variabila '" + variabila->nume +
                    "' nu este declarata",
                variabila->pozitie);
        }
        return;
    }

    if (const auto* binara =
            dynamic_cast<const ExpresieBinara*>(&expresie)) {
        verificaExpresie(*binara->stanga);
        verificaExpresie(*binara->dreapta);
    }
}

void VerificatorSemantic::adaugaEroare(
    const std::string& mesaj,
    const Pozitie& pozitie) {
    erori_.push_back(
        EroareSemantica{mesaj, pozitie.linie, pozitie.coloana});
}
