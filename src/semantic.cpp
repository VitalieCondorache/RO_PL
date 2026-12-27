#include "semantic.hpp"

std::vector<EroareSemantica> VerificatorSemantic::verifica(
    const Program& program) {
    scopuri_.clear();
    erori_.clear();
    intraInBloc();

    for (const auto& instructiune : program.instructiuni) {
        verificaInstructiune(*instructiune);
    }

    return erori_;
}

void VerificatorSemantic::verificaInstructiune(
    const Instructiune& instructiune) {
    if (const auto* declarare = dynamic_cast<const Declarare*>(
            &instructiune)) {
        if (!declara(declarare->nume)) {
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
        if (!esteDeclarata(atribuire->nume)) {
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
        return;
    }

    if (const auto* daca = dynamic_cast<const Daca*>(
            &instructiune)) {
        verificaExpresie(*daca->conditie);

        intraInBloc();
        for (const auto& ramura : daca->atunci) {
            verificaInstructiune(*ramura);
        }
        iesiDinBloc();

        if (daca->areAltFel) {
            intraInBloc();
            for (const auto& ramura : daca->altfel) {
                verificaInstructiune(*ramura);
            }
            iesiDinBloc();
        }
    }

    if (const auto* catTimp = dynamic_cast<const CatTimp*>(
            &instructiune)) {
        verificaExpresie(*catTimp->conditie);

        intraInBloc();
        for (const auto& instructiuneCorp : catTimp->corp) {
            verificaInstructiune(*instructiuneCorp);
        }
        iesiDinBloc();
    }
}

void VerificatorSemantic::verificaExpresie(
    const Expresie& expresie) {
    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        if (!esteDeclarata(variabila->nume)) {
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

    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        verificaExpresie(*comparatie->stanga);
        verificaExpresie(*comparatie->dreapta);
    }
}

bool VerificatorSemantic::declara(const std::string& nume) {
    return scopuri_.back().insert(nume).second;
}

bool VerificatorSemantic::esteDeclarata(const std::string& nume) const {
    for (auto iter = scopuri_.rbegin(); iter != scopuri_.rend(); ++iter) {
        if (iter->find(nume) != iter->end()) {
            return true;
        }
    }
    return false;
}

void VerificatorSemantic::intraInBloc() {
    scopuri_.emplace_back();
}

void VerificatorSemantic::iesiDinBloc() {
    scopuri_.pop_back();
}

void VerificatorSemantic::adaugaEroare(
    const std::string& mesaj,
    const Pozitie& pozitie) {
    erori_.push_back(
        EroareSemantica{mesaj, pozitie.linie, pozitie.coloana});
}
