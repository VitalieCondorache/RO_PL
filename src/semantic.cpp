#include "semantic.hpp"

std::vector<EroareSemantica> VerificatorSemantic::verifica(
    const Program& program) {
    scopuri_.clear();
    erori_.clear();
    functii_.clear();
    intraInBloc();

    for (const auto& functie : program.functii) {
        SemnaturaFunctie semnatura{
            functie->tipReturn, {}};
        for (const auto& parametru : functie->parametri) {
            semnatura.parametri.push_back(parametru.tip);
        }

        if (!functii_.insert(
                {functie->nume, std::move(semnatura)}).second) {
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
        if (!declara(declarare->nume, declarare->tip)) {
            adaugaEroare(
                "variabila '" + declarare->nume +
                    "' este declarata de doua ori",
                declarare->pozitie);
        }
        const TipData tipValoare =
            verificaExpresie(*declarare->valoare, declarare->pozitie);
        if (!suntCompatibile(declarare->tip, tipValoare)) {
            adaugaEroare(
                "variabila '" + declarare->nume +
                    "' este de tip " + numeTip(declarare->tip) +
                    ", nu " + numeTip(tipValoare),
                declarare->pozitie);
        }
        return;
    }

    if (const auto* atribuire = dynamic_cast<const Atribuire*>(
            &instructiune)) {
        const auto tipVariabila = this->tipVariabila(atribuire->nume);
        if (!tipVariabila.has_value()) {
            adaugaEroare(
                "variabila '" + atribuire->nume +
                    "' nu este declarata",
                atribuire->pozitie);
        }
        const TipData tipValoare =
            verificaExpresie(*atribuire->valoare, atribuire->pozitie);
        if (tipVariabila.has_value() &&
            !suntCompatibile(*tipVariabila, tipValoare)) {
            adaugaEroare(
                "variabila '" + atribuire->nume +
                    "' este de tip " + numeTip(*tipVariabila) +
                    ", nu " + numeTip(tipValoare),
                atribuire->pozitie);
        }
        return;
    }

    if (const auto* afisare = dynamic_cast<const Afisare*>(
            &instructiune)) {
        verificaExpresie(*afisare->expresie, afisare->pozitie);
        return;
    }

    if (const auto* apel =
            dynamic_cast<const ApelFunctieInstr*>(&instructiune)) {
        verificaExpresie(*apel->apel, apel->apel->pozitie);
        return;
    }

    if (const auto* returneaza = dynamic_cast<const Returneaza*>(
            &instructiune)) {
        const TipData tipValoare =
            verificaExpresie(*returneaza->expresie, returneaza->pozitie);
        if (tipReturn_.has_value() &&
            !suntCompatibile(*tipReturn_, tipValoare)) {
            adaugaEroare(
                "functie returneaza " + numeTip(tipValoare) +
                    ", se astepta " + numeTip(*tipReturn_),
                returneaza->pozitie);
        }
        return;
    }

    if (const auto* daca = dynamic_cast<const Daca*>(
            &instructiune)) {
        const TipData tipConditie =
            verificaExpresie(*daca->conditie, daca->pozitie);
        if (tipConditie != TipData::Logic) {
            adaugaEroare(
                "conditia daca trebuie sa fie de tip logic",
                daca->pozitie);
        }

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
        const TipData tipConditie =
            verificaExpresie(*catTimp->conditie, catTimp->pozitie);
        if (tipConditie != TipData::Logic) {
            adaugaEroare(
                "conditia cat timp trebuie sa fie de tip logic",
                catTimp->pozitie);
        }

        intraInBloc();
        for (const auto& instructiuneCorp : catTimp->corp) {
            verificaInstructiune(*instructiuneCorp);
        }
        iesiDinBloc();
    }
}

TipData VerificatorSemantic::verificaExpresie(
    const Expresie& expresie,
    const Pozitie& pozitie) {
    if (dynamic_cast<const ExpresieNumar*>(&expresie) != nullptr) {
        return TipData::Intreg;
    }

    if (dynamic_cast<const ExpresieNumarReal*>(&expresie) != nullptr) {
        return TipData::Real;
    }

    if (dynamic_cast<const ExpresieText*>(&expresie) != nullptr) {
        return TipData::Text;
    }

    if (dynamic_cast<const ExpresieLogic*>(&expresie) != nullptr) {
        return TipData::Logic;
    }

    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        const auto tip = tipVariabila(variabila->nume);
        if (!tip.has_value()) {
            adaugaEroare(
                "variabila '" + variabila->nume +
                    "' nu este declarata",
                variabila->pozitie);
            return TipData::Intreg;
        }
        return *tip;
    }

    if (const auto* binara =
            dynamic_cast<const ExpresieBinara*>(&expresie)) {
        const TipData stanga =
            verificaExpresie(*binara->stanga, pozitie);
        const TipData dreapta =
            verificaExpresie(*binara->dreapta, pozitie);

        if (binara->operatie == '+' &&
            stanga == TipData::Text &&
            dreapta == TipData::Text) {
            return TipData::Text;
        }

        if ((stanga == TipData::Intreg ||
             stanga == TipData::Real) &&
            (dreapta == TipData::Intreg ||
             dreapta == TipData::Real)) {
            return tipPromovat(stanga, dreapta);
        }

        adaugaEroare(
            "operatorul '" + std::string(1, binara->operatie) +
                "' nu este valid pentru tipurile " +
                numeTip(stanga) + " si " + numeTip(dreapta),
            pozitie);
        return TipData::Intreg;
    }

    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        const TipData stanga =
            verificaExpresie(*comparatie->stanga, pozitie);
        const TipData dreapta =
            verificaExpresie(*comparatie->dreapta, pozitie);

        if ((comparatie->operatie == "==" ||
             comparatie->operatie == "!=") &&
            (suntCompatibile(stanga, dreapta) ||
             suntCompatibile(dreapta, stanga))) {
            return TipData::Logic;
        }

        if (((stanga == TipData::Intreg ||
              stanga == TipData::Real) &&
             (dreapta == TipData::Intreg ||
              dreapta == TipData::Real) &&
             (suntCompatibile(stanga, dreapta) ||
              suntCompatibile(dreapta, stanga))) ||
            (stanga == TipData::Text &&
             dreapta == TipData::Text)) {
            return TipData::Logic;
        }

        adaugaEroare(
            "comparatia nu este valida pentru tipurile " +
                numeTip(stanga) + " si " + numeTip(dreapta),
            pozitie);
        return TipData::Logic;
    }

    if (const auto* logica =
            dynamic_cast<const ExpresieLogica*>(&expresie)) {
        const TipData stanga =
            verificaExpresie(*logica->stanga, pozitie);
        const TipData dreapta =
            verificaExpresie(*logica->dreapta, pozitie);
        if (stanga == TipData::Logic &&
            dreapta == TipData::Logic) {
            return TipData::Logic;
        }
        adaugaEroare(
            "operatorul logic necesita valori logic",
            pozitie);
        return TipData::Logic;
    }

    if (const auto* negare =
            dynamic_cast<const ExpresieNegare*>(&expresie)) {
        const TipData tip =
            verificaExpresie(*negare->expresie, pozitie);
        if (tip != TipData::Logic) {
            adaugaEroare(
                "operatorul nu necesita o valoare logic",
                pozitie);
        }
        return TipData::Logic;
    }

    if (const auto* apel =
            dynamic_cast<const ExpresieApelFunctie*>(&expresie)) {
        const auto functie = functii_.find(apel->nume);
        if (functie == functii_.end()) {
            adaugaEroare(
                "functia '" + apel->nume + "' nu este declarata",
                apel->pozitie);
        } else if (functie->second.parametri.size() !=
                   apel->argumente.size()) {
            adaugaEroare(
                "functia '" + apel->nume +
                    "' asteapta " +
                    std::to_string(functie->second.parametri.size()) +
                    " argumente",
                apel->pozitie);
        }

        for (std::size_t index = 0;
             index < apel->argumente.size();
             ++index) {
            const TipData tipArgument =
                verificaExpresie(*apel->argumente[index], apel->pozitie);
            if (functie != functii_.end() &&
                index < functie->second.parametri.size() &&
                !suntCompatibile(
                    functie->second.parametri[index], tipArgument)) {
                adaugaEroare(
                    "argumentul " + std::to_string(index + 1) +
                        " este de tip " + numeTip(tipArgument) +
                        ", se astepta " +
                        numeTip(functie->second.parametri[index]),
                    apel->pozitie);
            }
        }

        if (functie == functii_.end()) {
            return TipData::Intreg;
        }
        return functie->second.tipReturn;
    }

    return TipData::Intreg;
}

void VerificatorSemantic::verificaFunctie(const Functie& functie) {
    intraInBloc();
    for (const auto& parametru : functie.parametri) {
        if (!declara(parametru.nume, parametru.tip)) {
            adaugaEroare(
                "parametrul '" + parametru.nume +
                    "' este declarat de doua ori",
                parametru.pozitie);
        }
    }

    tipReturn_ = functie.tipReturn;
    for (const auto& instructiune : functie.corp) {
        verificaInstructiune(*instructiune);
    }
    tipReturn_.reset();
    iesiDinBloc();
}

bool VerificatorSemantic::declara(
    const std::string& nume,
    const TipData tip) {
    return scopuri_.back().insert({nume, tip}).second; }

std::optional<TipData> VerificatorSemantic::tipVariabila(
    const std::string& nume) const {
    for (auto iter = scopuri_.rbegin(); iter != scopuri_.rend(); ++iter) {
        const auto variabila = iter->find(nume);
        if (variabila != iter->end()) {
            return variabila->second;
        }
    }
    return std::nullopt;
}

bool VerificatorSemantic::suntCompatibile(
    const TipData asteptat,
    const TipData primit) const {
    return asteptat == primit ||
           (asteptat == TipData::Real &&
            primit == TipData::Intreg);
}

TipData VerificatorSemantic::tipPromovat(
    const TipData stanga,
    const TipData dreapta) const {
    if (stanga == TipData::Real || dreapta == TipData::Real) {
        return TipData::Real;
    }
    return TipData::Intreg;
}

std::string VerificatorSemantic::numeTip(const TipData tip) const {
    switch (tip) {
        case TipData::Text:
            return "text";
        case TipData::Logic:
            return "logic";
        case TipData::Real:
            return "real";
        default:
            return "intreg";
    }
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
