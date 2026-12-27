#include "semantic.hpp"

std::vector<EroareSemantica> VerificatorSemantic::verifica(
    const Program& program) {
    scopuri_.clear();
    erori_.clear();
    functii_.clear();
    intraInBloc();

    for (const auto& functie : program.functii) {
        if (!functii_.insert(
                {functie->nume, functie->parametri.size()}).second) {
            adaugaEroare(
                "functia '" + functie->nume +
                    "' este declarata de doua ori",
                functie->pozitie);
        }
    }

    for (const auto& functie : program.functii) {
        verificaFunctie(*functie);
    }

    for (const auto& instructiune : program.instructiuni) {
        verificaInstructiune(*instructiune);
    }

    return erori_; }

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

    if (const auto* returneaza = dynamic_cast<const Returneaza*>(
            &instructiune)) {
        verificaExpresie(*returneaza->expresie);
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

    if (const auto* apel =
            dynamic_cast<const ExpresieApelFunctie*>(&expresie)) {
        const auto functie = functii_.find(apel->nume);
        if (functie == functii_.end()) {
            adaugaEroare(
                "functia '" + apel->nume + "' nu este declarata",
                apel->pozitie);
        } else if (functie->second != apel->argumente.size()) {
            adaugaEroare(
                "functia '" + apel->nume +
                    "' asteapta " + std::to_string(functie->second) +
                    " argumente",
                apel->pozitie);
        }

        for (const auto& argument : apel->argumente) {
            verificaExpresie(*argument);
        }
    }
}

void VerificatorSemantic::verificaFunctie(const Functie& functie) {
    intraInBloc();
    for (const auto& parametru : functie.parametri) {
        if (!declara(parametru.nume)) {
            adaugaEroare(
                "parametrul '" + parametru.nume +
                    "' este declarat de doua ori",
                parametru.pozitie);
        }
    }

    for (const auto& instructiune : functie.corp) {
        verificaInstructiune(*instructiune);
    }
    iesiDinBloc();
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
