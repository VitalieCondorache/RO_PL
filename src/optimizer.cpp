#include "optimizer.hpp"

#include <cmath>
#include <limits>
#include <locale>
#include <sstream>
#include <string>
#include <utility>

namespace {

int comparaIntreg(const long long stanga, const long long dreapta) {
    if (stanga < dreapta) {
        return -1;
    }
    if (stanga > dreapta) {
        return 1;
    }
    return 0;
}

int comparaReal(const double stanga, const double dreapta) {
    if (stanga < dreapta) {
        return -1;
    }
    if (stanga > dreapta) {
        return 1;
    }
    return 0;
}

bool aplicaComparatie(
    const std::string& operatie,
    const int comparatie) {
    if (operatie == "==") {
        return comparatie == 0;
    }
    if (operatie == "!=") {
        return comparatie != 0;
    }
    if (operatie == "<") {
        return comparatie < 0;
    }
    if (operatie == "<=") {
        return comparatie <= 0;
    }
    if (operatie == ">") {
        return comparatie > 0;
    }
    return comparatie >= 0;
}

int comparaText(
    const std::string& stanga,
    const std::string& dreapta) {
    if (stanga < dreapta) {
        return -1;
    }
    if (stanga > dreapta) {
        return 1;
    }
    return 0;
}

std::string decodaText(const std::string& sursa) {
    std::string rezultat;
    rezultat.reserve(sursa.size());
    for (std::size_t index = 0; index < sursa.size(); ++index) {
        if (sursa[index] == '\\' && index + 1 < sursa.size()) {
            ++index;
            const char escape = sursa[index];
            if (escape == 'n') {
                rezultat += '\n';
            } else if (escape == 't') {
                rezultat += '\t';
            } else {
                rezultat += escape;
            }
        } else {
            rezultat += sursa[index];
        }
    }
    return rezultat;
}

std::string formateazaReal(const double valoare) {
    std::ostringstream flux;
    flux.imbue(std::locale::classic());
    flux.precision(17);
    flux << valoare;
    std::string text = flux.str();
    if (text.find('.') == std::string::npos &&
        text.find('e') == std::string::npos &&
        text.find('E') == std::string::npos) {
        text += ".0";
    }
    return text;
}

enum class FelNumar {
    Niciunul,
    Intreg,
    Real
};

FelNumar felNumar(
    const Expresie& expresie,
    long long& intreg,
    double& real) {
    if (const auto* numar =
            dynamic_cast<const ExpresieNumar*>(&expresie)) {
        intreg = numar->valoare;
        return FelNumar::Intreg;
    }
    if (const auto* numarReal =
            dynamic_cast<const ExpresieNumarReal*>(&expresie)) {
        real = numarReal->valoare;
        return FelNumar::Real;
    }
    return FelNumar::Niciunul;
}

void pliazaBinara(
    ExpresieBinara& binara,
    std::unique_ptr<Expresie>& expresie) {
    const char operatie = binara.operatie;
    if (operatie == '+') {
        const auto* stangaText =
            dynamic_cast<const ExpresieText*>(binara.stanga.get());
        const auto* dreaptaText =
            dynamic_cast<const ExpresieText*>(binara.dreapta.get());
        if (stangaText != nullptr && dreaptaText != nullptr) {
            std::string rezultat =
                stangaText->valoare + dreaptaText->valoare;
            expresie = std::make_unique<ExpresieText>(
                std::move(rezultat));
            return;
        }
    }
    long long stangaIntreg = 0;
    long long dreaptaIntreg = 0;
    double stangaReal = 0.0;
    double dreaptaReal = 0.0;
    const FelNumar felStanga =
        felNumar(*binara.stanga, stangaIntreg, stangaReal);
    const FelNumar felDreapta =
        felNumar(*binara.dreapta, dreaptaIntreg, dreaptaReal);
    if (felStanga == FelNumar::Niciunul ||
        felDreapta == FelNumar::Niciunul) {
        return;
    }
    if (felStanga == FelNumar::Intreg &&
        felDreapta == FelNumar::Intreg) {
        long long rezultat = 0;
        if (operatie == '+') {
            rezultat = stangaIntreg + dreaptaIntreg;
        } else if (operatie == '-') {
            rezultat = stangaIntreg - dreaptaIntreg;
        } else if (operatie == '*') {
            rezultat = stangaIntreg * dreaptaIntreg;
        } else if (operatie == '/' || operatie == '%') {
            if (dreaptaIntreg == 0) {
                return;
            }
            rezultat = operatie == '/'
                           ? stangaIntreg / dreaptaIntreg
                           : stangaIntreg % dreaptaIntreg;
        } else {
            return;
        }
        if (rezultat < std::numeric_limits<int>::min() ||
            rezultat > std::numeric_limits<int>::max()) {
            return;
        }
        expresie = std::make_unique<ExpresieNumar>(
            static_cast<int>(rezultat));
        return;
    }
    const double stanga =
        felStanga == FelNumar::Real
            ? stangaReal
            : static_cast<double>(stangaIntreg);
    const double dreapta =
        felDreapta == FelNumar::Real
            ? dreaptaReal
            : static_cast<double>(dreaptaIntreg);
    if (operatie == '/' && dreapta == 0.0) {
        return;
    }
    double rezultat = 0.0;
    if (operatie == '+') {
        rezultat = stanga + dreapta;
    } else if (operatie == '-') {
        rezultat = stanga - dreapta;
    } else if (operatie == '*') {
        rezultat = stanga * dreapta;
    } else if (operatie == '/') {
        rezultat = stanga / dreapta;
    } else {
        return;
    }
    if (!std::isfinite(rezultat)) {
        return;
    }
    expresie = std::make_unique<ExpresieNumarReal>(
        rezultat, formateazaReal(rezultat));
}

void pliazaComparatie(
    ExpresieComparatie& comparatie,
    std::unique_ptr<Expresie>& expresie) {
    long long stangaIntreg = 0;
    long long dreaptaIntreg = 0;
    double stangaReal = 0.0;
    double dreaptaReal = 0.0;
    const FelNumar felStanga =
        felNumar(*comparatie.stanga, stangaIntreg, stangaReal);
    const FelNumar felDreapta =
        felNumar(*comparatie.dreapta, dreaptaIntreg, dreaptaReal);
    if (felStanga != FelNumar::Niciunul &&
        felDreapta != FelNumar::Niciunul) {
        bool rezultat = false;
        if (felStanga == FelNumar::Intreg &&
            felDreapta == FelNumar::Intreg) {
            rezultat = aplicaComparatie(
                comparatie.operatie,
                comparaIntreg(stangaIntreg, dreaptaIntreg));
        } else {
            const double stanga =
                felStanga == FelNumar::Real
                    ? stangaReal
                    : static_cast<double>(stangaIntreg);
            const double dreapta =
                felDreapta == FelNumar::Real
                    ? dreaptaReal
                    : static_cast<double>(dreaptaIntreg);
            rezultat = aplicaComparatie(
                comparatie.operatie,
                comparaReal(stanga, dreapta));
        }
        expresie = std::make_unique<ExpresieLogic>(rezultat);
        return;
    }
    const auto* stangaText =
        dynamic_cast<const ExpresieText*>(comparatie.stanga.get());
    const auto* dreaptaText =
        dynamic_cast<const ExpresieText*>(comparatie.dreapta.get());
    if (stangaText != nullptr && dreaptaText != nullptr) {
        const bool rezultat = aplicaComparatie(
            comparatie.operatie,
            comparaText(
                decodaText(stangaText->valoare),
                decodaText(dreaptaText->valoare)));
        expresie = std::make_unique<ExpresieLogic>(rezultat);
        return;
    }
    const auto* stangaLogic =
        dynamic_cast<const ExpresieLogic*>(comparatie.stanga.get());
    const auto* dreaptaLogic =
        dynamic_cast<const ExpresieLogic*>(comparatie.dreapta.get());
    if (stangaLogic != nullptr &&
        dreaptaLogic != nullptr &&
        (comparatie.operatie == "==" ||
         comparatie.operatie == "!=")) {
        const bool rezultat =
            comparatie.operatie == "=="
                ? stangaLogic->valoare == dreaptaLogic->valoare
                : stangaLogic->valoare != dreaptaLogic->valoare;
        expresie = std::make_unique<ExpresieLogic>(rezultat);
    }
}

} // namespace

void OptimizatorAST::optimizeaza(Program& program) const {
    for (const auto& structura : program.structuri) {
        for (const auto& metoda : structura->metode) {
            optimizeazaLista(metoda->corp);
        }
    }
    for (const auto& functie : program.functii) {
        optimizeazaLista(functie->corp);
    }
    optimizeazaLista(program.instructiuni);
}

bool OptimizatorAST::esteTerminator(
    const Instructiune& instructiune) const {
    return dynamic_cast<const Returneaza*>(&instructiune) != nullptr ||
           dynamic_cast<const Opreste*>(&instructiune) != nullptr ||
           dynamic_cast<const Continua*>(&instructiune) != nullptr;
}

bool OptimizatorAST::contineDeclarari(
    const std::vector<std::unique_ptr<Instructiune>>& instructiuni) const {
    for (const auto& instructiune : instructiuni) {
        if (dynamic_cast<const Declarare*>(instructiune.get()) != nullptr) {
            return true;
        }
    }
    return false;
}

void OptimizatorAST::optimizeazaLista(
    std::vector<std::unique_ptr<Instructiune>>& instructiuni) const {
    std::vector<std::unique_ptr<Instructiune>> rezultat;
    rezultat.reserve(instructiuni.size());
    bool terminat = false;
    for (auto& instructiune : instructiuni) {
        if (terminat) {
            break;
        }
        optimizeazaInstructiune(*instructiune);
        if (auto* daca = dynamic_cast<Daca*>(instructiune.get())) {
            const auto* conditie =
                dynamic_cast<const ExpresieLogic*>(daca->conditie.get());
            if (conditie != nullptr) {
                auto& ramura =
                    conditie->valoare ? daca->atunci : daca->altfel;
                if (ramura.empty()) {
                    continue;
                }
                if (!contineDeclarari(ramura)) {
                    for (auto& sub : ramura) {
                        rezultat.push_back(std::move(sub));
                    }
                    if (esteTerminator(*rezultat.back())) {
                        terminat = true;
                    }
                    continue;
                }
                if (conditie->valoare) {
                    daca->altfel.clear();
                    daca->areAltFel = false;
                } else {
                    daca->atunci.clear();
                }
            }
        }
        if (auto* catTimp = dynamic_cast<CatTimp*>(instructiune.get())) {
            const auto* conditie =
                dynamic_cast<const ExpresieLogic*>(catTimp->conditie.get());
            if (conditie != nullptr && !conditie->valoare) {
                continue;
            }
        }
        if (esteTerminator(*instructiune)) {
            terminat = true;
        }
        rezultat.push_back(std::move(instructiune));
    }
    instructiuni = std::move(rezultat);
}

void OptimizatorAST::optimizeazaInstructiune(
    Instructiune& instructiune) const {
    if (auto* declarare = dynamic_cast<Declarare*>(&instructiune)) {
        optimizeazaExpresie(declarare->valoare);
        return;
    }
    if (auto* atribuire = dynamic_cast<Atribuire*>(&instructiune)) {
        optimizeazaExpresie(atribuire->destinatie);
        optimizeazaExpresie(atribuire->valoare);
        return;
    }
    if (auto* afisare = dynamic_cast<Afisare*>(&instructiune)) {
        optimizeazaExpresie(afisare->expresie);
        return;
    }
    if (auto* apel =
            dynamic_cast<ApelFunctieInstr*>(&instructiune)) {
        optimizeazaExpresie(apel->expresie);
        return;
    }
    if (auto* returneaza =
            dynamic_cast<Returneaza*>(&instructiune)) {
        optimizeazaExpresie(returneaza->expresie);
        return;
    }
    if (auto* daca = dynamic_cast<Daca*>(&instructiune)) {
        optimizeazaExpresie(daca->conditie);
        optimizeazaLista(daca->atunci);
        optimizeazaLista(daca->altfel);
        return;
    }
    if (auto* catTimp = dynamic_cast<CatTimp*>(&instructiune)) {
        optimizeazaExpresie(catTimp->conditie);
        optimizeazaLista(catTimp->corp);
        return;
    }
    if (auto* pentru = dynamic_cast<Pentru*>(&instructiune)) {
        optimizeazaInstructiune(*pentru->initializare);
        optimizeazaExpresie(pentru->conditie);
        optimizeazaInstructiune(*pentru->pas);
        optimizeazaLista(pentru->corp);
        return;
    }
}

void OptimizatorAST::optimizeazaExpresie(
    std::unique_ptr<Expresie>& expresie) const {
    if (auto* binara =
            dynamic_cast<ExpresieBinara*>(expresie.get())) {
        optimizeazaExpresie(binara->stanga);
        optimizeazaExpresie(binara->dreapta);
        pliazaBinara(*binara, expresie);
        return;
    }
    if (auto* comparatie =
            dynamic_cast<ExpresieComparatie*>(expresie.get())) {
        optimizeazaExpresie(comparatie->stanga);
        optimizeazaExpresie(comparatie->dreapta);
        pliazaComparatie(*comparatie, expresie);
        return;
    }
    if (auto* logica =
            dynamic_cast<ExpresieLogica*>(expresie.get())) {
        optimizeazaExpresie(logica->stanga);
        optimizeazaExpresie(logica->dreapta);
        const auto* stanga =
            dynamic_cast<const ExpresieLogic*>(logica->stanga.get());
        const auto* dreapta =
            dynamic_cast<const ExpresieLogic*>(logica->dreapta.get());
        if (stanga != nullptr && dreapta != nullptr) {
            const bool rezultat =
                logica->operatie == "si"
                    ? stanga->valoare && dreapta->valoare
                    : stanga->valoare || dreapta->valoare;
            expresie = std::make_unique<ExpresieLogic>(rezultat);
        }
        return;
    }
    if (auto* negare =
            dynamic_cast<ExpresieNegare*>(expresie.get())) {
        optimizeazaExpresie(negare->expresie);
        if (const auto* valoare =
                dynamic_cast<const ExpresieLogic*>(
                    negare->expresie.get())) {
            const bool rezultat = !valoare->valoare;
            expresie = std::make_unique<ExpresieLogic>(rezultat);
        }
        return;
    }
    if (auto* conversie =
            dynamic_cast<ExpresieConversie*>(expresie.get())) {
        optimizeazaExpresie(conversie->valoare);
        return;
    }
    if (auto* lista =
            dynamic_cast<ExpresieLista*>(expresie.get())) {
        for (auto& element : lista->elemente) {
            optimizeazaExpresie(element);
        }
        return;
    }
    if (auto* indexare =
            dynamic_cast<ExpresieIndexare*>(expresie.get())) {
        optimizeazaExpresie(indexare->baza);
        optimizeazaExpresie(indexare->index);
        return;
    }
    if (auto* membru =
            dynamic_cast<ExpresieMembru*>(expresie.get())) {
        optimizeazaExpresie(membru->baza);
        return;
    }
    if (auto* adresa =
            dynamic_cast<ExpresieAdresa*>(expresie.get())) {
        optimizeazaExpresie(adresa->expresie);
        return;
    }
    if (auto* dereferentiere =
            dynamic_cast<ExpresieDereferentiere*>(expresie.get())) {
        optimizeazaExpresie(dereferentiere->expresie);
        return;
    }
    if (auto* apel =
            dynamic_cast<ExpresieApelFunctie*>(expresie.get())) {
        for (auto& argument : apel->argumente) {
            optimizeazaExpresie(argument);
        }
        return;
    }
    if (auto* apelMetoda =
            dynamic_cast<ExpresieApelMetoda*>(expresie.get())) {
        optimizeazaExpresie(apelMetoda->baza);
        for (auto& argument : apelMetoda->argumente) {
            optimizeazaExpresie(argument);
        }
        return;
    }
}
