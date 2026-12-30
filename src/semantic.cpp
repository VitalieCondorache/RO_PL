#include "semantic.hpp"

#include <algorithm>
#include <utility>

namespace {

std::size_t distantaEditare(
    const std::string& stanga,
    const std::string& dreapta) {
    std::vector<std::size_t> anterior(dreapta.size() + 1);
    std::vector<std::size_t> curent(dreapta.size() + 1);
    for (std::size_t index = 0; index <= dreapta.size(); ++index) {
        anterior[index] = index;
    }
    for (std::size_t i = 1; i <= stanga.size(); ++i) {
        curent[0] = i;
        for (std::size_t j = 1; j <= dreapta.size(); ++j) {
            const std::size_t cost =
                stanga[i - 1] == dreapta[j - 1] ? 0 : 1;
            curent[j] = std::min(
                std::min(anterior[j] + 1, curent[j - 1] + 1),
                anterior[j - 1] + cost);
        }
        anterior = curent;
    }
    return anterior[dreapta.size()];
}

} // namespace

std::vector<EroareSemantica> VerificatorSemantic::verifica(
    const Program& program) {
    scopuri_.clear();
    erori_.clear();
    functii_.clear();
    structuri_.clear();
    tipReturn_.reset();
    clasaCurenta_ = nullptr;
    sabloaneCurente_.clear();
    cerinteCurente_ = nullptr;
    cerinteFunctiiInAsteptare_.clear();
    cerinteClaseInAsteptare_.clear();
    intraInBloc();

    for (const auto& structura : program.structuri) {
        InfoStructura info;
        info.baza = structura->baza;
        info.sabloane = structura->sabloane;
        for (const auto& camp : structura->campuri) {
            if (!info.campuri.insert(
                    {camp.nume, camp.tip}).second) {
                adaugaEroare(
                    "campul '" + camp.nume +
                        "' este declarat de doua ori",
                    camp.pozitie);
            } else {
                info.ordineaCampurilor.push_back(camp.nume);
            }
        }
        for (const auto& metoda : structura->metode) {
            if (info.campuri.find(metoda->nume) !=
                info.campuri.end()) {
                adaugaEroare(
                    "membrul '" + metoda->nume +
                        "' este declarat de doua ori",
                    metoda->pozitie);
            }
            if (metoda->nume == structura->nume) {
                adaugaEroare(
                    "metoda '" + metoda->nume +
                        "' are acelasi nume ca structura",
                    metoda->pozitie);
            }
            SemnaturaFunctie semnatura{
                metoda->tipReturn, {}, {}, {}};
            for (const auto& parametru : metoda->parametri) {
                semnatura.parametri.push_back(parametru.tip);
            }
            if (!info.metode.insert(
                    {metoda->nume, std::move(semnatura)}).second) {
                adaugaEroare(
                    "metoda '" + metoda->nume +
                        "' este declarata de doua ori",
                    metoda->pozitie);
            }
        }
        if (!structuri_.insert(
                {structura->nume, std::move(info)}).second) {
            adaugaEroare(
                "structura '" + structura->nume +
                    "' este declarata de doua ori",
                structura->pozitie);
        }
    }

    for (const auto& structura : program.structuri) {
        verificaNumeSabloane(structura->sabloane, structura->pozitie);
    }
    for (const auto& functie : program.functii) {
        verificaNumeSabloane(functie->sabloane, functie->pozitie);
    }

    verificaMosteniri(program);

    for (const auto& structura : program.structuri) {
        for (const auto& nume : structura->sabloane) {
            sabloaneCurente_.push_back(nume);
        }
        for (const auto& camp : structura->campuri) {
            verificaTipStructura(camp.tip, camp.pozitie);
        }
        for (std::size_t index = 0;
             index < structura->sabloane.size();
             ++index) {
            sabloaneCurente_.pop_back();
        }
    }

    for (const auto& functie : program.functii) {
        SemnaturaFunctie semnatura{
            functie->tipReturn, {}, {}, {}};
        for (const auto& parametru : functie->parametri) {
            semnatura.parametri.push_back(parametru.tip);
        }
        semnatura.sabloane = functie->sabloane;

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

    for (const auto& structura : program.structuri) {
        for (const auto& metoda : structura->metode) {
            verificaMetoda(*structura, *metoda);
        }
    }

    for (const auto& instructiune : program.instructiuni) {
        verificaInstructiune(*instructiune);
    }

    valideazaCerinteInAsteptare();
    return erori_; }

TipValoare VerificatorSemantic::verificaMetodaTablou(
    const TipValoare& baza,
    const ExpresieApelMetoda& apel) {
    TipValoare element = baza;
    if (baza.dimensiuniTablou > 1) {
        element.dimensiuniTablou = baza.dimensiuniTablou - 1;
    } else {
        element.esteTablou = false;
        element.dimensiuniTablou = 1;
    }

    std::vector<TipValoare> argumente;
    for (const auto& argument : apel.argumente) {
        argumente.push_back(verificaExpresie(*argument, apel.pozitie));
    }

    if (apel.nume == "adauga") {
        apel.tablou = true;
        if (argumente.size() != 1) {
            adaugaEroare(
                "metoda 'adauga' a tabloului asteapta " +
                    numarArgumente(1),
                apel.pozitie);
        } else if (!suntCompatibile(element, argumente[0])) {
            adaugaEroare(
                "argumentul 1 este de tip " + numeTip(argumente[0]) +
                    ", se astepta " + numeTip(element),
                apel.pozitie);
        }
        return TipValoare{TipData::Nimic, false, false, "", {}, 1};
    }

    if (apel.nume == "lungime") {
        apel.tablou = true;
        if (!argumente.empty()) {
            adaugaEroare(
                "metoda 'lungime' a tabloului asteapta " +
                    numarArgumente(0),
                apel.pozitie);
        }
        return TipValoare{TipData::Intreg, false, false, "", {}, 1};
    }

    if (apel.nume == "sterge") {
        apel.tablou = true;
        if (!argumente.empty()) {
            adaugaEroare(
                "metoda 'sterge' a tabloului asteapta " +
                    numarArgumente(0),
                apel.pozitie);
        }
        return TipValoare{TipData::Nimic, false, false, "", {}, 1};
    }

    if (apel.nume == "goleste") {
        apel.tablou = true;
        if (!argumente.empty()) {
            adaugaEroare(
                "metoda 'goleste' a tabloului asteapta " +
                    numarArgumente(0),
                apel.pozitie);
        }
        return TipValoare{TipData::Nimic, false, false, "", {}, 1};
    }

    if (apel.nume == "ultimul") {
        apel.tablou = true;
        if (!argumente.empty()) {
            adaugaEroare(
                "metoda 'ultimul' a tabloului asteapta " +
                    numarArgumente(0),
                apel.pozitie);
        }
        return element;
    }

    if (apel.nume == "insereaza") {
        apel.tablou = true;
        if (argumente.size() != 2) {
            adaugaEroare(
                "metoda 'insereaza' a tabloului asteapta " +
                    numarArgumente(2),
                apel.pozitie);
        } else {
            if (argumente[0].tip != TipData::Intreg ||
                argumente[0].esteTablou ||
                argumente[0].estePointer) {
                adaugaEroare(
                    "argumentul 1 este de tip " +
                        numeTip(argumente[0]) +
                        ", se astepta intreg",
                    apel.pozitie);
            }
            if (!suntCompatibile(element, argumente[1])) {
                adaugaEroare(
                    "argumentul 2 este de tip " +
                        numeTip(argumente[1]) +
                        ", se astepta " + numeTip(element),
                    apel.pozitie);
            }
        }
        return TipValoare{TipData::Nimic, false, false, "", {}, 1};
    }

    adaugaEroare(
        "tabloul nu are metoda '" + apel.nume + "'",
        apel.pozitie);
    return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
}

void VerificatorSemantic::verificaMosteniri(const Program& program) {
    for (const auto& structura : program.structuri) {
        auto& info = structuri_.at(structura->nume);
        if (structura->baza.empty()) {
            continue;
        }
        if (!info.sabloane.empty()) {
            adaugaEroare(
                "clasa sablon '" + structura->nume +
                    "' nu poate mosteni",
                structura->pozitie);
            info.baza.clear();
            continue;
        }
        const auto baza = structuri_.find(structura->baza);
        if (baza == structuri_.end()) {
            adaugaEroare(
                "clasa de baza '" + structura->baza +
                    "' nu este declarata" +
                    sugestie(structura->baza, numeStructuri()),
                structura->pozitieBaza);
            info.baza.clear();
        } else if (!baza->second.sabloane.empty()) {
            adaugaEroare(
                "mostenirea de la clasa sablon '" + structura->baza +
                    "' nu este suportata",
                structura->pozitieBaza);
            info.baza.clear();
        }
    }

    for (const auto& structura : program.structuri) {
        auto& info = structuri_.at(structura->nume);
        if (info.baza.empty()) {
            continue;
        }
        std::string curent = info.baza;
        std::vector<std::string> vizitate;
        bool ciclu = false;
        while (!curent.empty()) {
            if (curent == structura->nume) {
                ciclu = true;
                break;
            }
            if (std::find(vizitate.begin(), vizitate.end(), curent) !=
                vizitate.end()) {
                break;
            }
            vizitate.push_back(curent);
            curent = structuri_.at(curent).baza;
        }
        if (ciclu) {
            adaugaEroare(
                "mostenirea clasei '" + structura->nume +
                    "' creeaza un ciclu",
                structura->pozitieBaza);
            info.baza.clear();
        }
    }

    for (const auto& structura : program.structuri) {
        const auto& info = structuri_.at(structura->nume);
        if (info.baza.empty()) {
            continue;
        }
        std::string curent = info.baza;
        while (!curent.empty()) {
            const auto& bazaInfo = structuri_.at(curent);
            for (const auto& camp : structura->campuri) {
                if (bazaInfo.campuri.find(camp.nume) !=
                        bazaInfo.campuri.end() ||
                    bazaInfo.metode.find(camp.nume) !=
                        bazaInfo.metode.end()) {
                    adaugaEroare(
                        "campul '" + camp.nume +
                            "' este deja declarat in clasa de baza '" +
                            curent + "'",
                        camp.pozitie);
                }
            }
            for (const auto& metoda : structura->metode) {
                if (bazaInfo.campuri.find(metoda->nume) !=
                        bazaInfo.campuri.end() ||
                    bazaInfo.metode.find(metoda->nume) !=
                        bazaInfo.metode.end()) {
                    adaugaEroare(
                        "metoda '" + metoda->nume +
                            "' este deja declarata in clasa de baza '" +
                            curent + "'",
                        metoda->pozitie);
                }
            }
            curent = bazaInfo.baza;
        }
    }
}

void VerificatorSemantic::verificaInstructiune(
    const Instructiune& instructiune) {
    if (const auto* declarare =
            dynamic_cast<const Declarare*>(&instructiune)) {
        if (!declara(declarare->nume, declarare->tip)) {
            adaugaEroare(
                "variabila '" + declarare->nume +
                    "' este declarata de doua ori",
                declarare->pozitie);
        }

        verificaTipStructura(declarare->tip, declarare->pozitie);

        if (!declarare->tip.tipStructura.empty() &&
            !declarare->tip.esteTablou &&
            !declarare->tip.estePointer &&
            dynamic_cast<const ExpresieLista*>(
                declarare->valoare.get()) != nullptr) {
            verificaInitializareStructura(
                declarare->tip,
                *dynamic_cast<const ExpresieLista*>(
                    declarare->valoare.get()),
                declarare->pozitie);
        } else {
            const TipValoare tipValoare =
                verificaExpresie(
                    *declarare->valoare, declarare->pozitie);
            if (!suntCompatibile(declarare->tip, tipValoare)) {
                adaugaEroare(
                    "variabila '" + declarare->nume +
                        "' este de tip " + numeTip(declarare->tip) +
                        ", nu " + numeTip(tipValoare),
                    declarare->pozitie);
            }
        }
        return;
    }

    if (const auto* atribuire =
            dynamic_cast<const Atribuire*>(&instructiune)) {
        if (!esteLValue(*atribuire->destinatie)) {
            adaugaEroare(
                "destinatia atribuirii nu este o variabila",
                atribuire->pozitie);
        }

        const TipValoare tipDestinatie =
            verificaExpresie(
                *atribuire->destinatie, atribuire->pozitie);

        if (!tipDestinatie.tipStructura.empty() &&
            !tipDestinatie.esteTablou &&
            !tipDestinatie.estePointer &&
            dynamic_cast<const ExpresieLista*>(
                atribuire->valoare.get()) != nullptr) {
            verificaInitializareStructura(
                tipDestinatie,
                *dynamic_cast<const ExpresieLista*>(
                    atribuire->valoare.get()),
                atribuire->pozitie);
        } else {
            const TipValoare tipValoare =
                verificaExpresie(
                    *atribuire->valoare, atribuire->pozitie);
            if (!suntCompatibile(tipDestinatie, tipValoare)) {
                adaugaEroare(
                    "destinatia atribuirii este de tip " +
                        numeTip(tipDestinatie) +
                        ", nu " + numeTip(tipValoare),
                    atribuire->pozitie);
            }

        }
        return;
    }

    if (const auto* afisare =
            dynamic_cast<const Afisare*>(&instructiune)) {
        const TipValoare tip =
            verificaExpresie(*afisare->expresie, afisare->pozitie);
        if (tip.tip == TipData::Nimic) {
            adaugaEroare(
                "nu se poate afisa o functie nimic",
                afisare->pozitie);
        }
        return;
    }

    if (const auto* apel =
            dynamic_cast<const ApelFunctieInstr*>(&instructiune)) {
        verificaExpresie(*apel->expresie, apel->pozitie);
        return;
    }

    if (const auto* returneaza =
            dynamic_cast<const Returneaza*>(&instructiune)) {
        if (tipReturn_.has_value() &&
            tipReturn_->tip == TipData::Nimic) {
            adaugaEroare(
                "functia nimic nu poate returna o valoare",
                returneaza->pozitie);
            return;
        }

        if (tipReturn_.has_value() &&
            !tipReturn_->tipStructura.empty() &&
            !tipReturn_->esteTablou &&
            !tipReturn_->estePointer &&
            dynamic_cast<const ExpresieLista*>(
                returneaza->expresie.get()) != nullptr) {
            verificaInitializareStructura(
                *tipReturn_,
                *dynamic_cast<const ExpresieLista*>(
                    returneaza->expresie.get()),
                returneaza->pozitie);
            return;
        }

        const TipValoare tipValoare =
            verificaExpresie(
                *returneaza->expresie, returneaza->pozitie);
        if (tipReturn_.has_value() &&
            !suntCompatibile(*tipReturn_, tipValoare)) {
            adaugaEroare(
                "functie returneaza " + numeTip(tipValoare) +
                    ", se astepta " + numeTip(*tipReturn_),
                returneaza->pozitie);
        }
        return;
    }

    if (const auto* daca =
            dynamic_cast<const Daca*>(&instructiune)) {
        const TipValoare tipConditie =
            verificaExpresie(*daca->conditie, daca->pozitie);
        if (tipConditie.tip != TipData::Logic ||
            tipConditie.esteTablou ||
            tipConditie.estePointer) {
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

    if (const auto* catTimp =
            dynamic_cast<const CatTimp*>(&instructiune)) {
        const TipValoare tipConditie =
            verificaExpresie(*catTimp->conditie, catTimp->pozitie);
        if (tipConditie.tip != TipData::Logic ||
            tipConditie.esteTablou ||
            tipConditie.estePointer) {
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

    if (const auto* pentru =
            dynamic_cast<const Pentru*>(&instructiune)) {
        intraInBloc();
        verificaInstructiune(*pentru->initializare);
        const TipValoare tipConditie =
            verificaExpresie(*pentru->conditie, pentru->pozitie);
        if (tipConditie.tip != TipData::Logic ||
            tipConditie.esteTablou ||
            tipConditie.estePointer) {
            adaugaEroare(
                "conditia pentru trebuie sa fie de tip logic",
                pentru->pozitie);
        }
        verificaInstructiune(*pentru->pas);

        intraInBloc();
        for (const auto& instructiuneCorp : pentru->corp) {
            verificaInstructiune(*instructiuneCorp);
        }
        iesiDinBloc();
        iesiDinBloc();
    }

    if (const auto* pentruFiecare =
            dynamic_cast<const PentruFiecare*>(&instructiune)) {
        const TipValoare tipColectie = verificaExpresie(
            *pentruFiecare->colectie, pentruFiecare->pozitie);
        TipValoare element = tipColectie;
        if (tipColectie.esteTablou && !tipColectie.estePointer) {
            if (tipColectie.dimensiuniTablou > 1) {
                element.dimensiuniTablou -= 1;
            } else {
                element.esteTablou = false;
                element.dimensiuniTablou = 1;
            }
            if (element.tip == TipData::Necunoscut &&
                element.tipStructura.empty()) {
                adaugaEroare(
                    "nu se poate determina tipul elementelor tabloului",
                    pentruFiecare->pozitie);
            }
        } else {
            adaugaEroare(
                "bucla pentru fiecare necesita un tablou",
                pentruFiecare->pozitie);
            element = TipValoare{
                TipData::Necunoscut, false, false, "", {}, 1};
        }
        pentruFiecare->tipElement = element;
        intraInBloc();
        declara(pentruFiecare->nume, element);
        intraInBloc();
        for (const auto& instructiuneCorp : pentruFiecare->corp) {
            verificaInstructiune(*instructiuneCorp);
        }
        iesiDinBloc();
        iesiDinBloc();
    }

    if (const auto* citeste =
            dynamic_cast<const Citeste*>(&instructiune)) {
        const auto tip = tipVariabila(citeste->nume);
        if (!tip.has_value()) {
            adaugaEroare(
                "variabila '" + citeste->nume +
                    "' nu este declarata" +
                    sugestie(citeste->nume, numeVariabile()),
                citeste->pozitie);
            return;
        }
        const bool suportat =
            tip->tipStructura.empty() &&
            !tip->esteTablou &&
            !tip->estePointer &&
            (tip->tip == TipData::Intreg ||
             tip->tip == TipData::Real ||
             tip->tip == TipData::Text);
        if (!suportat) {
            adaugaEroare(
                "citeste functioneaza numai cu intreg, real sau text",
                citeste->pozitie);
            return;
        }
        citeste->esteText = tip->tip == TipData::Text;
        return;
    }

    if (dynamic_cast<const Opreste*>(&instructiune) != nullptr ||
        dynamic_cast<const Continua*>(&instructiune) != nullptr) {
        return;
    }
}

bool VerificatorSemantic::esteLValue(
    const Expresie& expresie) const {
    return dynamic_cast<const ExpresieVariabila*>(&expresie) !=
               nullptr ||
           dynamic_cast<const ExpresieIndexare*>(&expresie) !=
               nullptr ||
           dynamic_cast<const ExpresieMembru*>(&expresie) !=
               nullptr ||
           dynamic_cast<const ExpresieDereferentiere*>(&expresie) !=
               nullptr;
}

TipValoare VerificatorSemantic::verificaExpresie(
    const Expresie& expresie,
    const Pozitie& pozitie) {
    if (dynamic_cast<const ExpresieNumar*>(&expresie) != nullptr) {
        return TipValoare{TipData::Intreg, false, false, "", {}, 1};
    }

    if (dynamic_cast<const ExpresieNumarReal*>(&expresie) != nullptr) {
        return TipValoare{TipData::Real, false, false, "", {}, 1};
    }

    if (dynamic_cast<const ExpresieText*>(&expresie) != nullptr) {
        return TipValoare{TipData::Text, false, false, "", {}, 1};
    }

    if (dynamic_cast<const ExpresieLogic*>(&expresie) != nullptr) {
        return TipValoare{TipData::Logic, false, false, "", {}, 1};
    }

    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        const auto tip = tipVariabila(variabila->nume);
        if (!tip.has_value()) {
            adaugaEroare(
                "variabila '" + variabila->nume +
                    "' nu este declarata" +
                    sugestie(variabila->nume, numeVariabile()),
                variabila->pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        return *tip;
    }

    if (const auto* binara =
            dynamic_cast<const ExpresieBinara*>(&expresie)) {
        const TipValoare stanga =
            verificaExpresie(*binara->stanga, pozitie);
        const TipValoare dreapta =
            verificaExpresie(*binara->dreapta, pozitie);

        if (binara->operatie == '+' &&
            stanga.tip == TipData::Text &&
            dreapta.tip == TipData::Text &&
            !stanga.esteTablou &&
            !dreapta.esteTablou &&
            !stanga.estePointer &&
            !dreapta.estePointer) {
            return TipValoare{TipData::Text, false, false, "", {}, 1};
        }

        if (esteTipSablon(stanga) || esteTipSablon(dreapta)) {
            inregistreazaOperatieBinara(
                binara->operatie, stanga, dreapta);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        if (binara->operatie == '%' &&
            esteNumar(stanga) && esteNumar(dreapta) &&
            (stanga.tip != TipData::Intreg ||
             dreapta.tip != TipData::Intreg)) {
            adaugaEroare(
                "operatorul '%' necesita numere intregi",
                pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        if (esteNumar(stanga) && esteNumar(dreapta)) {
            return tipPromovat(stanga, dreapta);
        }

        adaugaEroare(
            "operatorul '" + std::string(1, binara->operatie) +
                "' nu este valid pentru tipurile " +
                numeTip(stanga) + " si " + numeTip(dreapta),
            pozitie);
        return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
    }

    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        const TipValoare stanga =
            verificaExpresie(*comparatie->stanga, pozitie);
        const TipValoare dreapta =
            verificaExpresie(*comparatie->dreapta, pozitie);

        if (esteTipSablon(stanga) || esteTipSablon(dreapta)) {
            const bool egalitate =
                comparatie->operatie == "==" ||
                comparatie->operatie == "!=";
            inregistreazaComparatie(stanga, dreapta, egalitate);
            inregistreazaComparatie(dreapta, stanga, egalitate);
            return TipValoare{TipData::Logic, false, false, "", {}, 1};
        }

        if ((stanga.tip == TipData::Nimic ||
             dreapta.tip == TipData::Nimic ||
             !stanga.tipStructura.empty() ||
             !dreapta.tipStructura.empty()) &&
            (comparatie->operatie == "==" ||
             comparatie->operatie == "!=")) {
            adaugaEroare(
                "comparatia nu este valida pentru tipurile " +
                    numeTip(stanga) + " si " + numeTip(dreapta),
                pozitie);
            return TipValoare{TipData::Logic, false, false, "", {}, 1};
        }

        if ((comparatie->operatie == "==" ||
             comparatie->operatie == "!=") &&
            (suntCompatibile(stanga, dreapta) ||
             suntCompatibile(dreapta, stanga))) {
            return TipValoare{TipData::Logic, false, false, "", {}, 1};
        }

        const bool comparatieNumerica = esteNumar(stanga) && esteNumar(dreapta);
        const bool comparatieText =
            stanga.tip == TipData::Text &&
            dreapta.tip == TipData::Text &&
            !stanga.esteTablou &&
            !dreapta.esteTablou &&
            !stanga.estePointer &&
            !dreapta.estePointer;
        if (comparatieNumerica || comparatieText) {
            return TipValoare{TipData::Logic, false, false, "", {}, 1};
        }

        adaugaEroare(
            "comparatia nu este valida pentru tipurile " +
                numeTip(stanga) + " si " + numeTip(dreapta),
            pozitie);
        return TipValoare{TipData::Logic, false, false, "", {}, 1};
    }

    if (const auto* logica =
            dynamic_cast<const ExpresieLogica*>(&expresie)) {
        const TipValoare stanga =
            verificaExpresie(*logica->stanga, pozitie);
        const TipValoare dreapta =
            verificaExpresie(*logica->dreapta, pozitie);
        if (stanga.tip == TipData::Logic &&
            dreapta.tip == TipData::Logic &&
            !stanga.esteTablou &&
            !dreapta.esteTablou &&
            !stanga.estePointer &&
            !dreapta.estePointer) {
            return TipValoare{TipData::Logic, false, false, "", {}, 1};
        }
        if (esteTipSablon(stanga) || esteTipSablon(dreapta)) {
            inregistreazaCerinta(stanga, CERINTA_LOGIC);
            inregistreazaCerinta(dreapta, CERINTA_LOGIC);
            return TipValoare{TipData::Logic, false, false, "", {}, 1};
        }
        adaugaEroare(
            "operatorul logic necesita valori logic",
            pozitie);
        return TipValoare{TipData::Logic, false, false, "", {}, 1};
    }

    if (const auto* negare =
            dynamic_cast<const ExpresieNegare*>(&expresie)) {
        const TipValoare tip =
            verificaExpresie(*negare->expresie, pozitie);
        if (tip.tip != TipData::Logic ||
            tip.esteTablou ||
            tip.estePointer) {
            if (esteTipSablon(tip)) {
                inregistreazaCerinta(tip, CERINTA_LOGIC);
                return TipValoare{TipData::Logic, false, false, "", {}, 1};
            }
            adaugaEroare(
                "operatorul nu necesita o valoare logic",
                pozitie);
        }
        return TipValoare{TipData::Logic, false, false, "", {}, 1};
    }

    if (const auto* minus =
            dynamic_cast<const ExpresieMinus*>(&expresie)) {
        const TipValoare tip =
            verificaExpresie(*minus->expresie, pozitie);
        if (esteTipSablon(tip)) {
            if (!tip.esteTablou && !tip.estePointer) {
                inregistreazaCerinta(tip, CERINTA_NUMAR);
                return tip;
            }
        }
        if (tip.tip == TipData::Necunoscut) {
            return tip;
        }
        if (!esteNumar(tip)) {
            adaugaEroare(
                "operatorul '-' necesita o valoare numerica",
                pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        return tip;
    }

    if (const auto* conversie =
            dynamic_cast<const ExpresieConversie*>(&expresie)) {
        const TipValoare sursa =
            verificaExpresie(*conversie->valoare, pozitie);
        if (sursa.tip == TipData::Necunoscut) {
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        if (esteTipSablon(sursa)) {
            adaugaEroare(
                "conversia nu este suportata pentru valori sablon",
                conversie->pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        if (!sursa.tipStructura.empty() ||
            sursa.esteTablou ||
            sursa.estePointer ||
            sursa.tip == TipData::Nimic) {
            adaugaEroare(
                "conversia nu se poate aplica tipului " +
                    numeTip(sursa),
                conversie->pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        conversie->sursaTip = sursa.tip;
        return TipValoare{conversie->tinta, false, false, "", {}, 1};
    }

    if (const auto* lista =
            dynamic_cast<const ExpresieLista*>(&expresie)) {
        if (lista->elemente.empty()) {
            return TipValoare{
                TipData::Necunoscut, true, false, "", {}, 1};
        }

        TipValoare tipElement =
            verificaExpresie(*lista->elemente[0], pozitie);
        if (tipElement.tip == TipData::Nimic) {
            adaugaEroare(
                "tabloul nu poate contine valori nimic",
                pozitie);
        }
        for (std::size_t index = 1;
             index < lista->elemente.size();
             ++index) {
            const TipValoare tip =
                verificaExpresie(*lista->elemente[index], pozitie);
            const bool numericCompatibil =
                tipElement.tipStructura.empty() &&
                tipElement.tip == TipData::Intreg &&
                !tipElement.esteTablou &&
                !tipElement.estePointer &&
                esteNumar(tip) &&
                tip.tip == TipData::Real;
            if (!suntCompatibile(tipElement, tip) &&
                !suntCompatibile(tip, tipElement)) {
                adaugaEroare(
                    "elementele tabloului au tipuri diferite",
                    pozitie);
            } else if (numericCompatibil) {
                tipElement = tip;
            }
        }
        if (tipElement.esteTablou) {
            tipElement.dimensiuniTablou += 1;
        } else {
            tipElement.esteTablou = true;
            tipElement.dimensiuniTablou = 1;
        }
        return tipElement;
    }

    if (const auto* indexare =
            dynamic_cast<const ExpresieIndexare*>(&expresie)) {
        const TipValoare baza =
            verificaExpresie(*indexare->baza, pozitie);
        const TipValoare index =
            verificaExpresie(*indexare->index, pozitie);
        if (index.tip != TipData::Intreg ||
            index.esteTablou ||
            index.estePointer) {
            adaugaEroare(
                "indexul tabloului trebuie sa fie intreg",
                pozitie);
        }
        if (esteTipSablon(baza)) {
            inregistreazaCerinta(baza, CERINTA_INDEXABIL);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        if (!baza.esteTablou && !baza.estePointer) {
            adaugaEroare(
                "indexarea necesita un tablou sau pointer",
                pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        TipValoare rezultat = baza;
        if (baza.esteTablou) {
            if (baza.dimensiuniTablou > 1) {
                rezultat.dimensiuniTablou = baza.dimensiuniTablou - 1;
            } else {
                rezultat.esteTablou = false;
                rezultat.dimensiuniTablou = 1;
            }
        } else {
            rezultat.estePointer = false;
        }
        return rezultat;
    }

    if (const auto* membru =
            dynamic_cast<const ExpresieMembru*>(&expresie)) {
        const TipValoare baza =
            verificaExpresie(*membru->baza, pozitie);
        if (baza.tipStructura.empty() ||
            baza.esteTablou ||
            baza.estePointer) {
            adaugaEroare(
                "accesul la membru necesita o structura",
                pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        if (esteTipSablon(baza)) {
            inregistreazaMembru(baza, membru->membru, false);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        const auto structura =
            structuri_.find(baza.tipStructura);
        if (structura == structuri_.end()) {
            adaugaEroare(
                "structura '" + baza.tipStructura +
                    "' nu este declarata" +
                    sugestie(baza.tipStructura, numeStructuri()),
                pozitie);
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        const auto camp = cautaCamp(baza.tipStructura, membru->membru);
        if (!camp.has_value()) {
            if (cautaMetoda(baza.tipStructura, membru->membru) != nullptr) {
                adaugaEroare(
                    "membrul '" + membru->membru +
                        "' este o metoda si trebuie apelata",
                    pozitie);
            } else {
                adaugaEroare(
                    "structura '" + baza.tipStructura +
                        "' nu contine membrul '" + membru->membru + "'" +
                        sugestie(
                            membru->membru,
                            numeMembri(baza.tipStructura, false)),
                    pozitie);
            }
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        const auto substitutie =
            substitutieClasa(structura->second, baza);
        return substituieSabloane(*camp, substitutie);
    }

    if (const auto* apelMetoda =
            dynamic_cast<const ExpresieApelMetoda*>(&expresie)) {
        const TipValoare baza =
            verificaExpresie(*apelMetoda->baza, apelMetoda->pozitie);
        if (baza.esteTablou && !baza.estePointer) {
            return verificaMetodaTablou(baza, *apelMetoda);
        }
        if (esteTipSablon(baza)) {
            for (const auto& argument : apelMetoda->argumente) {
                verificaExpresie(*argument, apelMetoda->pozitie);
            }
            if (!baza.estePointer) {
                inregistreazaMembru(baza, apelMetoda->nume, true);
            }
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }
        if (baza.tipStructura.empty() ||
            baza.esteTablou ||
            baza.estePointer) {
            adaugaEroare(
                "metoda poate fi apelata numai pe o structura sau un tablou",
                apelMetoda->pozitie);
            for (const auto& argument : apelMetoda->argumente) {
                verificaExpresie(*argument, apelMetoda->pozitie);
            }
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        const auto structura = structuri_.find(baza.tipStructura);
        if (structura == structuri_.end()) {
            adaugaEroare(
                "structura '" + baza.tipStructura +
                    "' nu este declarata" +
                    sugestie(baza.tipStructura, numeStructuri()),
                apelMetoda->pozitie);
            for (const auto& argument : apelMetoda->argumente) {
                verificaExpresie(*argument, apelMetoda->pozitie);
            }
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        const SemnaturaFunctie* metoda =
            cautaMetoda(baza.tipStructura, apelMetoda->nume);
        if (metoda == nullptr) {
            if (cautaCamp(baza.tipStructura, apelMetoda->nume).has_value()) {
                adaugaEroare(
                    "membrul '" + apelMetoda->nume +
                        "' este un camp, nu o metoda",
                    apelMetoda->pozitie);
            } else {
                adaugaEroare(
                    "structura '" + baza.tipStructura +
                        "' nu are metoda '" + apelMetoda->nume + "'" +
                        sugestie(
                            apelMetoda->nume,
                            numeMembri(baza.tipStructura, true)),
                    apelMetoda->pozitie);
            }
            for (const auto& argument : apelMetoda->argumente) {
                verificaExpresie(*argument, apelMetoda->pozitie);
            }
            return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
        }

        const auto substitutie =
            substitutieClasa(structura->second, baza);
        SemnaturaFunctie semnatura;
        semnatura.tipReturn =
            substituieSabloane(metoda->tipReturn, substitutie);
        for (const auto& tipParametru : metoda->parametri) {
            semnatura.parametri.push_back(
                substituieSabloane(tipParametru, substitutie));
        }
        verificaArgumente(
            "metoda '" + apelMetoda->nume + "'",
            semnatura,
            apelMetoda->argumente,
            apelMetoda->pozitie);
        return semnatura.tipReturn;
    }

    if (const auto* adresa =
            dynamic_cast<const ExpresieAdresa*>(&expresie)) {
        TipValoare tip =
            verificaExpresie(*adresa->expresie, pozitie);
        if (tip.tip == TipData::Nimic) {
            adaugaEroare(
                "nu se poate lua adresa unei valori nimic",
                pozitie);
            return TipValoare{
                TipData::Necunoscut, false, false, "", {}, 1};
        }
        tip.estePointer = true;
        return tip;
    }

    if (const auto* dereferentiere =
            dynamic_cast<const ExpresieDereferentiere*>(&expresie)) {
        const TipValoare tip =
            verificaExpresie(*dereferentiere->expresie, pozitie);
        if (!tip.estePointer) {
            adaugaEroare(
                "dereferentierea necesita un pointer",
                pozitie);
            return TipValoare{
                TipData::Necunoscut, false, false, "", {}, 1};
        }
        TipValoare rezultat = tip;
        rezultat.estePointer = false;
        return rezultat;
    }

    if (const auto* apel =
            dynamic_cast<const ExpresieApelFunctie*>(&expresie)) {
        if (clasaCurenta_ != nullptr) {
            const SemnaturaFunctie* metoda =
                cautaMetoda(clasaCurenta_->nume, apel->nume);
            if (metoda != nullptr) {
                return verificaApelGeneric(
                    "metoda '" + apel->nume + "'",
                    *metoda,
                    *apel);
            }
        }

        const auto functie = functii_.find(apel->nume);
        if (functie == functii_.end()) {
            adaugaEroare(
                "functia '" + apel->nume + "' nu este declarata" +
                    sugestie(apel->nume, numeFunctii()),
                apel->pozitie);
            for (const auto& argument : apel->argumente) {
                verificaExpresie(*argument, apel->pozitie);
            }
            return TipValoare{
                TipData::Necunoscut, false, false, "", {}, 1};
        }

        return verificaApelGeneric(
            "functia '" + apel->nume + "'",
            functie->second,
            *apel);
    }

    return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
}

void VerificatorSemantic::verificaInitializareStructura(
    const TipValoare& tip,
    const ExpresieLista& lista,
    const Pozitie& pozitie) {
    const auto structura = structuri_.find(tip.tipStructura);
    if (structura == structuri_.end()) {
        adaugaEroare(
            "structura '" + tip.tipStructura +
                "' nu este declarata" +
                sugestie(tip.tipStructura, numeStructuri()),
            pozitie);
        return;
    }

    const auto substitutie =
        substitutieClasa(structura->second, tip);
    const auto campuri = campuriEffective(tip.tipStructura);
    if (lista.elemente.size() != campuri.size()) {
        adaugaEroare(
            "initializarea structurii '" + tip.tipStructura +
                "' necesita " +
                std::to_string(campuri.size()) +
                " valori",
            pozitie);
        return;
    }

    for (std::size_t index = 0;
         index < lista.elemente.size();
         ++index) {
        const std::string& numeCamp = campuri[index].first;
        const TipValoare tipCamp =
            substituieSabloane(campuri[index].second, substitutie);
        const TipValoare tipValoare =
            verificaExpresie(*lista.elemente[index], pozitie);
        if (!suntCompatibile(tipCamp, tipValoare)) {
            adaugaEroare(
                "campul '" + numeCamp + "' este de tip " +
                    numeTip(tipCamp) + ", nu " +
                    numeTip(tipValoare),
                pozitie);
        }
    }
}

void VerificatorSemantic::verificaFunctie(const Functie& functie) {
    intraInBloc();
    for (const auto& nume : functie.sabloane) {
        sabloaneCurente_.push_back(nume);
    }
    if (!functie.sabloane.empty()) {
        cerinteCurente_ =
            &functii_.at(functie.nume).cerinte;
    }
    for (const auto& parametru : functie.parametri) {
        verificaTipStructura(parametru.tip, parametru.pozitie);
        if (!declara(parametru.nume, parametru.tip)) {
            adaugaEroare(
                "parametrul '" + parametru.nume +
                    "' este declarat de doua ori",
                parametru.pozitie);
        }
    }

    verificaTipStructura(functie.tipReturn, functie.pozitie);

    tipReturn_ = functie.tipReturn;
    for (const auto& instructiune : functie.corp) {
        verificaInstructiune(*instructiune);
    }
    if (functie.tipReturn.tip != TipData::Nimic &&
        !returneazaPeToateCaile(functie.corp)) {
        adaugaEroare(
            "functia '" + functie.nume +
                "' nu returneaza o valoare",
            functie.pozitie);
    }
    tipReturn_.reset();
    cerinteCurente_ = nullptr;
    for (std::size_t index = 0;
         index < functie.sabloane.size();
         ++index) {
        sabloaneCurente_.pop_back();
    }
    iesiDinBloc();
}

void VerificatorSemantic::verificaMetoda(
    const Structura& structura,
    const Functie& metoda) {
    intraInBloc();
    for (const auto& nume : structura.sabloane) {
        sabloaneCurente_.push_back(nume);
    }
    if (!structura.sabloane.empty()) {
        cerinteCurente_ =
            &structuri_.at(structura.nume).cerinte;
    }
    for (const auto& camp : campuriEffective(structura.nume)) {
        declara(camp.first, camp.second);
    }
    intraInBloc();
    for (const auto& parametru : metoda.parametri) {
        verificaTipStructura(parametru.tip, parametru.pozitie);
        if (!declara(parametru.nume, parametru.tip)) {
            adaugaEroare(
                "parametrul '" + parametru.nume +
                    "' este declarat de doua ori",
                parametru.pozitie);
        }
    }

    verificaTipStructura(metoda.tipReturn, metoda.pozitie);

    tipReturn_ = metoda.tipReturn;
    clasaCurenta_ = &structura;
    for (const auto& instructiune : metoda.corp) {
        verificaInstructiune(*instructiune);
    }
    if (metoda.tipReturn.tip != TipData::Nimic &&
        !returneazaPeToateCaile(metoda.corp)) {
        adaugaEroare(
            "metoda '" + metoda.nume +
                "' nu returneaza o valoare",
            metoda.pozitie);
    }
    clasaCurenta_ = nullptr;
    tipReturn_.reset();
    cerinteCurente_ = nullptr;
    for (std::size_t index = 0;
         index < structura.sabloane.size();
         ++index) {
        sabloaneCurente_.pop_back();
    }
    iesiDinBloc();
    iesiDinBloc();
}

bool VerificatorSemantic::returneazaPeToateCaile(
    const std::vector<std::unique_ptr<Instructiune>>& instructiuni) const {
    for (const auto& instructiune : instructiuni) {
        if (returneazaPeToateCaile(*instructiune)) {
            return true;
        }
    }
    return false;
}

bool VerificatorSemantic::returneazaPeToateCaile(
    const Instructiune& instructiune) const {
    if (dynamic_cast<const Returneaza*>(&instructiune) != nullptr) {
        return true;
    }

    const auto* daca = dynamic_cast<const Daca*>(&instructiune);
    return daca != nullptr && daca->areAltFel &&
           returneazaPeToateCaile(daca->atunci) &&
           returneazaPeToateCaile(daca->altfel);
}

void VerificatorSemantic::verificaArgumente(
    const std::string& eticheta,
    const SemnaturaFunctie& semnatura,
    const std::vector<std::unique_ptr<Expresie>>& argumente,
    const Pozitie& pozitie) {
    if (semnatura.parametri.size() != argumente.size()) {
        adaugaEroare(
            eticheta + " asteapta " +
                numarArgumente(semnatura.parametri.size()),
            pozitie);
    }

    for (std::size_t index = 0;
         index < argumente.size();
         ++index) {
        const TipValoare tipArgument =
            verificaExpresie(*argumente[index], pozitie);
        if (index < semnatura.parametri.size() &&
            !suntCompatibile(
                semnatura.parametri[index], tipArgument)) {
            adaugaEroare(
                "argumentul " + std::to_string(index + 1) +
                    " este de tip " + numeTip(tipArgument) +
                    ", se astepta " +
                    numeTip(semnatura.parametri[index]),
                pozitie);
        }
    }
}

void VerificatorSemantic::deduceSablon(
    const TipValoare& parametru,
    const TipValoare& argument,
    const std::vector<std::string>& sabloane,
    std::unordered_map<std::string, TipValoare>& substitutie) const {
    if (!parametru.tipStructura.empty() &&
        std::find(sabloane.begin(), sabloane.end(),
                  parametru.tipStructura) != sabloane.end()) {
        if (substitutie.find(parametru.tipStructura) ==
            substitutie.end()) {
            TipValoare valoare = argument;
            if (parametru.esteTablou) {
                if (valoare.esteTablou &&
                    valoare.dimensiuniTablou >
                        parametru.dimensiuniTablou) {
                    valoare.dimensiuniTablou -=
                        parametru.dimensiuniTablou;
                } else {
                    valoare.esteTablou = false;
                    valoare.dimensiuniTablou = 1;
                }
            }
            if (parametru.estePointer) {
                valoare.estePointer = false;
            }
            substitutie[parametru.tipStructura] = valoare;
        }
        return;
    }

    if (!parametru.tipStructura.empty() &&
        parametru.tipStructura == argument.tipStructura) {
        for (std::size_t index = 0;
             index < parametru.argumenteSablon.size() &&
             index < argument.argumenteSablon.size();
             ++index) {
            deduceSablon(
                parametru.argumenteSablon[index],
                argument.argumenteSablon[index],
                sabloane,
                substitutie);
        }
    }
}

TipValoare VerificatorSemantic::verificaApelGeneric(
    const std::string& eticheta,
    const SemnaturaFunctie& semnatura,
    const ExpresieApelFunctie& apel) {
    const auto& argumente = apel.argumente;
    const auto& pozitie = apel.pozitie;
    const bool areExplicite =
        !apel.argumenteSablonExplicite.empty();
    if (semnatura.sabloane.empty()) {
        if (areExplicite) {
            adaugaEroare(
                eticheta + " nu are parametri sablon",
                pozitie);
            for (const auto& argument : argumente) {
                verificaExpresie(*argument, pozitie);
            }
            return TipValoare{
                TipData::Necunoscut, false, false, "", {}, 1};
        }
        verificaArgumente(eticheta, semnatura, argumente, pozitie);
        return semnatura.tipReturn;
    }

    std::vector<TipValoare> tipuriArgumente;
    for (const auto& argument : argumente) {
        tipuriArgumente.push_back(verificaExpresie(*argument, pozitie));
    }

    if (semnatura.parametri.size() != argumente.size()) {
        adaugaEroare(
            eticheta + " asteapta " +
                numarArgumente(semnatura.parametri.size()),
            pozitie);
    }

    std::unordered_map<std::string, TipValoare> substitutie;
    if (areExplicite) {
        if (apel.argumenteSablonExplicite.size() !=
            semnatura.sabloane.size()) {
            adaugaEroare(
                eticheta + " asteapta " +
                    numarArgumente(semnatura.sabloane.size()) +
                    " sablon",
                pozitie);
            return TipValoare{
                TipData::Necunoscut, false, false, "", {}, 1};
        }
        for (std::size_t index = 0;
             index < semnatura.sabloane.size();
             ++index) {
            verificaTipStructura(
                apel.argumenteSablonExplicite[index], pozitie);
            substitutie[semnatura.sabloane[index]] =
                apel.argumenteSablonExplicite[index];
        }
    } else {
        for (std::size_t index = 0;
             index < tipuriArgumente.size() &&
             index < semnatura.parametri.size();
             ++index) {
            deduceSablon(
                semnatura.parametri[index],
                tipuriArgumente[index],
                semnatura.sabloane,
                substitutie);
        }
    }

    for (const auto& nume : semnatura.sabloane) {
        sabloaneCurente_.push_back(nume);
    }
    for (std::size_t index = 0;
         index < tipuriArgumente.size() &&
         index < semnatura.parametri.size();
         ++index) {
        const TipValoare asteptat = substituieSabloane(
            semnatura.parametri[index], substitutie);
        if (!suntCompatibile(asteptat, tipuriArgumente[index])) {
            adaugaEroare(
                "argumentul " + std::to_string(index + 1) +
                    " este de tip " +
                    numeTip(tipuriArgumente[index]) +
                    ", se astepta " + numeTip(asteptat),
                pozitie);
        }
    }
    TipValoare rezultat = substituieSabloane(
        semnatura.tipReturn, substitutie);
    bool nedeterminat = false;
    if (!areExplicite) {
        std::vector<std::string> neduse;
        for (const auto& nume : semnatura.sabloane) {
            if (substitutie.find(nume) == substitutie.end()) {
                neduse.push_back(nume);
            }
        }
        nedeterminat = !neduse.empty();
    }
    for (std::size_t index = 0;
         index < semnatura.sabloane.size();
         ++index) {
        sabloaneCurente_.pop_back();
    }
    if (!semnatura.sabloane.empty()) {
        std::unordered_map<std::string, TipValoare> concrete;
        for (const auto& intrare : substitutie) {
            if (!contineNumeSablon(intrare.second, sabloaneCurente_)) {
                concrete.insert(intrare);
            }
        }
        if (!concrete.empty()) {
            cerinteFunctiiInAsteptare_.push_back(
                {eticheta, &semnatura, std::move(concrete), pozitie});
        }
    }
    if (nedeterminat) {
        adaugaEroare(
            "nu se pot deduce argumentele sablon pentru " +
                eticheta,
            pozitie);
        return TipValoare{TipData::Necunoscut, false, false, "", {}, 1};
    }
    if (areExplicite) {
        apel.argumenteSablon = apel.argumenteSablonExplicite;
    } else {
        for (const auto& nume : semnatura.sabloane) {
            apel.argumenteSablon.push_back(substitutie.at(nume));
        }
    }
    return rezultat;
}

bool VerificatorSemantic::esteNumeSablon(const std::string& nume) const {
    return std::find(sabloaneCurente_.begin(), sabloaneCurente_.end(),
                     nume) != sabloaneCurente_.end();
}

bool VerificatorSemantic::esteTipSablon(const TipValoare& tip) const {
    return !tip.tipStructura.empty() &&
           esteNumeSablon(tip.tipStructura);
}

void VerificatorSemantic::inregistreazaCerinta(
    const TipValoare& operand,
    const unsigned masca) {
    if (operand.tipStructura.empty() ||
        operand.esteTablou ||
        operand.estePointer) {
        return;
    }
    (*cerinteCurente_)[operand.tipStructura].masti |= masca;
}

void VerificatorSemantic::inregistreazaOperatieBinara(
    const char operatie,
    const TipValoare& stanga,
    const TipValoare& dreapta) {
    const auto cere = [this, operatie](
                          const TipValoare& operand,
                          const TipValoare& celalalt) {
        if (operand.tipStructura.empty() ||
            operand.esteTablou ||
            operand.estePointer) {
            return;
        }
        const bool simplu = celalalt.tipStructura.empty() &&
                            !celalalt.esteTablou &&
                            !celalalt.estePointer;
        unsigned masca = CERINTA_NUMAR;
        if (operatie == '+') {
            if (esteTipSablon(celalalt)) {
                masca = CERINTA_NUMAR_SAU_TEXT;
            } else if (simplu && celalalt.tip == TipData::Text) {
                masca = CERINTA_TEXT;
            }
        } else if (operatie == '%') {
            masca = CERINTA_INTREG;
        }
        (*cerinteCurente_)[operand.tipStructura].masti |= masca;
    };
    cere(stanga, dreapta);
    cere(dreapta, stanga);
}

void VerificatorSemantic::inregistreazaComparatie(
    const TipValoare& operand,
    const TipValoare& celalalt,
    const bool egalitate) {
    if (!esteTipSablon(operand) ||
        operand.esteTablou ||
        operand.estePointer) {
        return;
    }
    unsigned masca =
        egalitate ? CERINTA_EGALITATE : CERINTA_ORDONABIL;
    if (esteTipSablon(celalalt)) {
        inregistreazaCerinta(operand, masca);
        return;
    }
    const bool simplu = celalalt.tipStructura.empty() &&
                        !celalalt.esteTablou &&
                        !celalalt.estePointer;
    if (simplu && celalalt.tip == TipData::Text) {
        masca = CERINTA_TEXT;
    } else if (simplu && esteNumar(celalalt)) {
        masca = CERINTA_NUMAR;
    } else if (egalitate && simplu &&
               celalalt.tip == TipData::Logic) {
        masca = CERINTA_LOGIC;
    }
    inregistreazaCerinta(operand, masca);
}

void VerificatorSemantic::inregistreazaMembru(
    const TipValoare& operand,
    const std::string& nume,
    const bool metoda) {
    CerintaSablon& cerinta =
        (*cerinteCurente_)[operand.tipStructura];
    std::vector<std::string>& lista =
        metoda ? cerinta.metode : cerinta.campuri;
    if (std::find(lista.begin(), lista.end(), nume) == lista.end()) {
        lista.push_back(nume);
    }
}

void VerificatorSemantic::aplicaCerinte(
    const std::string& eticheta,
    const std::string& parametru,
    const CerintaSablon& cerinta,
    const TipValoare& tip,
    const Pozitie& pozitie) {
    const std::string motiv = motivCerinta(tip, cerinta);
    if (!motiv.empty()) {
        adaugaEroare(
            eticheta + " nu accepta tipul " + numeTip(tip) +
                " pentru parametrul sablon '" + parametru +
                "': " + motiv,
            pozitie);
    }
}

void VerificatorSemantic::valideazaCerinteInAsteptare() {
    for (const auto& cerinta : cerinteFunctiiInAsteptare_) {
        for (const auto& intrare : cerinta.substitutie) {
            const auto cerintaParam =
                cerinta.semnatura->cerinte.find(intrare.first);
            if (cerintaParam != cerinta.semnatura->cerinte.end()) {
                aplicaCerinte(
                    cerinta.eticheta,
                    intrare.first,
                    cerintaParam->second,
                    intrare.second,
                    cerinta.pozitie);
            }
        }
    }
    for (const auto& cerinta : cerinteClaseInAsteptare_) {
        for (std::size_t index = 0;
             index < cerinta.argumente.size();
             ++index) {
            const auto cerintaParam =
                cerinta.info->cerinte.find(
                    cerinta.info->sabloane[index]);
            if (cerintaParam != cerinta.info->cerinte.end()) {
                aplicaCerinte(
                    cerinta.eticheta,
                    cerinta.info->sabloane[index],
                    cerintaParam->second,
                    cerinta.argumente[index],
                    cerinta.pozitie);
            }
        }
    }
}

std::string VerificatorSemantic::motivCerinta(
    const TipValoare& tip,
    const CerintaSablon& cerinta) const {
    const bool simplu = tip.tipStructura.empty() &&
                        !tip.esteTablou &&
                        !tip.estePointer;
    const bool intreg = simplu && tip.tip == TipData::Intreg;
    const bool real = simplu && tip.tip == TipData::Real;
    const bool text = simplu && tip.tip == TipData::Text;
    const bool logic = simplu && tip.tip == TipData::Logic;
    const bool numar = intreg || real;
    const bool numarSauText = numar || text;
    const bool scalar = simplu && tip.tip != TipData::Nimic;
    const bool indexabil = tip.esteTablou || tip.estePointer;
    if ((cerinta.masti & CERINTA_NUMAR) != 0 && !numar) {
        return "necesita numere (intreg sau real)";
    }
    if ((cerinta.masti & CERINTA_INTREG) != 0 && !intreg) {
        return "necesita numere intregi";
    }
    if ((cerinta.masti & CERINTA_TEXT) != 0 && !text) {
        return "necesita text";
    }
    if ((cerinta.masti & CERINTA_NUMAR_SAU_TEXT) != 0 &&
        !numarSauText) {
        return "necesita numere sau text";
    }
    if ((cerinta.masti & CERINTA_ORDONABIL) != 0 &&
        !numarSauText) {
        return "necesita valori ordonabile (numere sau text)";
    }
    if ((cerinta.masti & CERINTA_EGALITATE) != 0 && !scalar) {
        return "necesita valori simple (intreg, real, text sau logic)";
    }
    if ((cerinta.masti & CERINTA_LOGIC) != 0 && !logic) {
        return "necesita valori logic";
    }
    if ((cerinta.masti & CERINTA_INDEXABIL) != 0 && !indexabil) {
        return "necesita un tablou sau un pointer";
    }
    const bool areStructura = !tip.tipStructura.empty();
    const bool structura = areStructura && !tip.esteTablou && !tip.estePointer;
    for (const auto& nume : cerinta.campuri) {
        if (!structura ||
            !cautaCamp(tip.tipStructura, nume).has_value()) {
            return "necesita o structura cu campul '" + nume + "'";
        }
    }
    for (const auto& nume : cerinta.metode) {
        if (!structura ||
            cautaMetoda(tip.tipStructura, nume) == nullptr) {
            return "necesita o structura cu metoda '" + nume + "'";
        }
    }
    return "";
}

void VerificatorSemantic::verificaNumeSabloane(
    const std::vector<std::string>& nume,
    const Pozitie& pozitie) {
    for (std::size_t index = 0; index < nume.size(); ++index) {
        for (std::size_t anterior = 0; anterior < index; ++anterior) {
            if (nume[index] == nume[anterior]) {
                adaugaEroare(
                    "parametrul sablon '" + nume[index] +
                        "' este declarat de doua ori",
                    pozitie);
            }
        }
        if (structuri_.find(nume[index]) != structuri_.end()) {
            adaugaEroare(
                "sablonul '" + nume[index] +
                    "' are acelasi nume ca structura",
                pozitie);
        }
    }
}

void VerificatorSemantic::verificaTipStructura(
    const TipValoare& tip,
    const Pozitie& pozitie) {
    for (const auto& argument : tip.argumenteSablon) {
        verificaTipStructura(argument, pozitie);
    }
    if (tip.tipStructura.empty()) {
        return;
    }
    if (esteNumeSablon(tip.tipStructura)) {
        if (!tip.argumenteSablon.empty()) {
            adaugaEroare(
                "sablonul '" + tip.tipStructura +
                    "' nu poate avea argumente sablon",
                pozitie);
        }
        return;
    }
    const auto structura = structuri_.find(tip.tipStructura);
    if (structura == structuri_.end()) {
        adaugaEroare(
            "structura '" + tip.tipStructura +
                "' nu este declarata" +
                sugestie(tip.tipStructura, numeStructuri()),
            pozitie);
        return;
    }
    if (structura->second.sabloane.size() !=
        tip.argumenteSablon.size()) {
        adaugaEroare(
            "structura '" + tip.tipStructura + "' asteapta " +
                numarArgumente(structura->second.sabloane.size()) +
                " sablon",
            pozitie);
    }
    if (!structura->second.sabloane.empty() &&
        structura->second.sabloane.size() ==
            tip.argumenteSablon.size()) {
        bool simbolic = false;
        for (const auto& argument : tip.argumenteSablon) {
            if (contineNumeSablon(argument, sabloaneCurente_)) {
                simbolic = true;
            }
        }
        if (!simbolic) {
            cerinteClaseInAsteptare_.push_back(
                {"clasa '" + tip.tipStructura + "'",
                 &structura->second,
                 tip.argumenteSablon,
                 pozitie});
        }
    }
}

TipValoare VerificatorSemantic::substituieSabloane(
    const TipValoare& tip,
    const std::unordered_map<std::string, TipValoare>& substitutie) const {
    if (!tip.tipStructura.empty()) {
        const auto inlocuitor = substitutie.find(tip.tipStructura);
        if (inlocuitor != substitutie.end()) {
            TipValoare rezultat = inlocuitor->second;
            if (tip.esteTablou) {
                if (rezultat.esteTablou) {
                    rezultat.dimensiuniTablou += tip.dimensiuniTablou;
                } else {
                    rezultat.esteTablou = true;
                    rezultat.dimensiuniTablou = tip.dimensiuniTablou;
                }
            }
            if (tip.estePointer) {
                rezultat.estePointer = true;
            }
            return rezultat;
        }
    }
    TipValoare rezultat = tip;
    for (auto& argument : rezultat.argumenteSablon) {
        argument = substituieSabloane(argument, substitutie);
    }
    return rezultat;
}

bool VerificatorSemantic::contineNumeSablon(
    const TipValoare& tip,
    const std::vector<std::string>& nume) const {
    if (!tip.tipStructura.empty() &&
        std::find(nume.begin(), nume.end(), tip.tipStructura) !=
            nume.end()) {
        return true;
    }
    for (const auto& argument : tip.argumenteSablon) {
        if (contineNumeSablon(argument, nume)) {
            return true;
        }
    }
    return false;
}

std::unordered_map<std::string, TipValoare>
VerificatorSemantic::substitutieClasa(
    const InfoStructura& info,
    const TipValoare& tip) const {
    std::unordered_map<std::string, TipValoare> substitutie;
    for (std::size_t index = 0;
         index < info.sabloane.size() &&
         index < tip.argumenteSablon.size();
         ++index) {
        substitutie[info.sabloane[index]] = tip.argumenteSablon[index];
    }
    return substitutie;
}

bool VerificatorSemantic::esteNumar(const TipValoare& tip) const {
    return tip.tipStructura.empty() &&
           !tip.esteTablou &&
           !tip.estePointer &&
           (tip.tip == TipData::Intreg || tip.tip == TipData::Real);
}

const SemnaturaFunctie* VerificatorSemantic::cautaMetoda(
    const std::string& clasa,
    const std::string& nume) const {
    std::string curent = clasa;
    while (!curent.empty()) {
        const auto& info = structuri_.at(curent);
        const auto metoda = info.metode.find(nume);
        if (metoda != info.metode.end()) {
            return &metoda->second;
        }
        curent = info.baza;
    }
    return nullptr;
}

std::optional<TipValoare> VerificatorSemantic::cautaCamp(
    const std::string& clasa,
    const std::string& nume) const {
    std::string curent = clasa;
    while (!curent.empty()) {
        const auto& info = structuri_.at(curent);
        const auto camp = info.campuri.find(nume);
        if (camp != info.campuri.end()) {
            return camp->second;
        }
        curent = info.baza;
    }
    return std::nullopt;
}

std::vector<std::pair<std::string, TipValoare>>
VerificatorSemantic::campuriEffective(const std::string& clasa) const {
    std::vector<std::string> lant;
    std::string curent = clasa;
    while (!curent.empty()) {
        lant.push_back(curent);
        curent = structuri_.at(curent).baza;
    }

    std::vector<std::pair<std::string, TipValoare>> rezultat;
    for (auto it = lant.rbegin(); it != lant.rend(); ++it) {
        const auto& info = structuri_.at(*it);
        for (const auto& nume : info.ordineaCampurilor) {
            rezultat.emplace_back(nume, info.campuri.at(nume));
        }
    }
    return rezultat;
}

bool VerificatorSemantic::esteDerivatDin(
    const std::string& derivat,
    const std::string& baza) const {
    std::string curent = derivat;
    while (!curent.empty()) {
        if (curent == baza) {
            return true;
        }
        const auto info = structuri_.find(curent);
        if (info == structuri_.end()) {
            return false;
        }
        curent = info->second.baza;
    }
    return false;
}

std::string VerificatorSemantic::numarArgumente(
    const std::size_t numar) const {
    if (numar == 1) {
        return "1 argument";
    }
    return std::to_string(numar) + " argumente";
}

std::string VerificatorSemantic::sugestie(
    const std::string& nume,
    const std::vector<std::string>& candidati) const {
    const std::size_t prag = nume.size() <= 3 ? 1 : 2;
    std::vector<std::string> ordonati = candidati;
    std::sort(ordonati.begin(), ordonati.end());
    std::string celMaiBun;
    std::size_t distantaMinima = prag + 1;
    for (const auto& candidat : ordonati) {
        const std::size_t distanta =
            distantaEditare(nume, candidat);
        if (distanta <= prag && distanta < distantaMinima) {
            distantaMinima = distanta;
            celMaiBun = candidat;
        }
    }
    if (celMaiBun.empty()) {
        return "";
    }
    return "; poate ai vrut '" + celMaiBun + "'";
}

std::vector<std::string> VerificatorSemantic::numeVariabile() const {
    std::vector<std::string> nume;
    for (const auto& scop : scopuri_) {
        for (const auto& intrare : scop) {
            nume.push_back(intrare.first);
        }
    }
    return nume;
}

std::vector<std::string> VerificatorSemantic::numeFunctii() const {
    std::vector<std::string> nume;
    for (const auto& intrare : functii_) {
        nume.push_back(intrare.first);
    }
    if (clasaCurenta_ != nullptr) {
        const auto metode =
            numeMembri(clasaCurenta_->nume, true);
        nume.insert(nume.end(), metode.begin(), metode.end());
    }
    return nume;
}

std::vector<std::string> VerificatorSemantic::numeStructuri() const {
    std::vector<std::string> nume;
    for (const auto& intrare : structuri_) {
        nume.push_back(intrare.first);
    }
    return nume;
}

std::vector<std::string> VerificatorSemantic::numeMembri(
    const std::string& clasa,
    const bool doarMetode) const {
    std::vector<std::string> nume;
    std::string curent = clasa;
    while (!curent.empty()) {
        const auto& info = structuri_.at(curent);
        if (!doarMetode) {
            for (const auto& intrare : info.campuri) {
                nume.push_back(intrare.first);
            }
        }
        for (const auto& intrare : info.metode) {
            nume.push_back(intrare.first);
        }
        curent = info.baza;
    }
    return nume;
}

bool VerificatorSemantic::declara(
    const std::string& nume,
    const TipValoare& tip) {
    return scopuri_.back().insert({nume, tip}).second; }

std::optional<TipValoare> VerificatorSemantic::tipVariabila(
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
    const TipValoare& asteptat,
    const TipValoare& primit) const {
    if (asteptat.tip == TipData::Necunoscut ||
        primit.tip == TipData::Necunoscut) {
        return true;
    }
    if (esteTipSablon(asteptat) || esteTipSablon(primit)) {
        return true;
    }
    if (asteptat == primit) {
        return true;
    }
    if (!asteptat.tipStructura.empty() &&
        !primit.tipStructura.empty() &&
        !asteptat.esteTablou &&
        !primit.esteTablou &&
        asteptat.estePointer == primit.estePointer &&
        esteDerivatDin(primit.tipStructura, asteptat.tipStructura)) {
        return true;
    }
    return asteptat.tip == TipData::Real &&
           primit.tip == TipData::Intreg &&
           !asteptat.esteTablou &&
           !primit.esteTablou &&
           !asteptat.estePointer &&
           !primit.estePointer &&
           asteptat.tipStructura.empty() &&
           primit.tipStructura.empty();
}

TipValoare VerificatorSemantic::tipPromovat(
    const TipValoare& stanga,
    const TipValoare& dreapta) const {
    if (stanga.tip == TipData::Real ||
        dreapta.tip == TipData::Real) {
        return TipValoare{TipData::Real, false, false, "", {}, 1};
    }
    return TipValoare{TipData::Intreg, false, false, "", {}, 1};
}

std::string VerificatorSemantic::numeTip(
    const TipValoare& tip) const {
    std::string rezultat;
    if (!tip.tipStructura.empty()) {
        rezultat = tip.tipStructura;
    } else {
        switch (tip.tip) {
            case TipData::Text:
                rezultat = "text";
                break;
            case TipData::Logic:
                rezultat = "logic";
                break;
            case TipData::Real:
                rezultat = "real";
                break;
            case TipData::Nimic:
                rezultat = "nimic";
                break;
            case TipData::Necunoscut:
                rezultat = "necunoscut";
                break;
            default:
                rezultat = "intreg";
                break;
        }
    }

    if (tip.esteTablou) {
        for (std::size_t nivel = 0;
             nivel < tip.dimensiuniTablou;
             ++nivel) {
            rezultat += "[]";
        }
    }
    if (tip.estePointer) {
        rezultat += "*";
    }
    return rezultat;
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
