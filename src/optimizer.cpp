#include "optimizer.hpp"

#include <cctype>
#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <locale>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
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

std::string formateazaTextReal(const double valoare) {
    std::ostringstream flux;
    flux.imbue(std::locale::classic());
    flux << valoare;
    return flux.str();
}

std::optional<int> parseazaIntregText(const std::string& text) {
    std::size_t index = 0;
    while (index < text.size() &&
           std::isspace(
               static_cast<unsigned char>(text[index])) != 0) {
        ++index;
    }
    bool negativ = false;
    if (index < text.size() &&
        (text[index] == '+' || text[index] == '-')) {
        negativ = text[index] == '-';
        ++index;
    }
    const std::size_t inceputCifre = index;
    long long valoare = 0;
    while (index < text.size() &&
           text[index] >= '0' && text[index] <= '9') {
        const int cifra = text[index] - '0';
        const long long limita =
            negativ ? 2147483648LL : 2147483647LL;
        if (valoare > (limita - cifra) / 10) {
            return std::nullopt;
        }
        valoare = valoare * 10 + cifra;
        ++index;
    }
    if (index == inceputCifre) {
        return std::nullopt;
    }
    if (negativ) {
        return static_cast<int>(-valoare);
    }
    return static_cast<int>(valoare);
}

std::optional<double> parseazaRealText(const std::string& text) {
    errno = 0;
    char* sfarsit = nullptr;
    const double valoare = std::strtod(text.c_str(), &sfarsit);
    if (sfarsit == text.c_str() || errno == ERANGE ||
        !std::isfinite(valoare)) {
        return std::nullopt;
    }
    return valoare;
}

std::optional<int> convertesteRealLaIntreg(const double valoare) {
    const double trunchiat = std::trunc(valoare);
    if (!std::isfinite(trunchiat) ||
        trunchiat < static_cast<double>(std::numeric_limits<int>::min()) ||
        trunchiat > static_cast<double>(std::numeric_limits<int>::max())) {
        return std::nullopt;
    }
    return static_cast<int>(trunchiat);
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

bool esteZeroIntreg(const Expresie& expresie) {
    const auto* numar = dynamic_cast<const ExpresieNumar*>(&expresie);
    return numar != nullptr && numar->valoare == 0;
}

bool esteUnuIntreg(const Expresie& expresie) {
    const auto* numar = dynamic_cast<const ExpresieNumar*>(&expresie);
    return numar != nullptr && numar->valoare == 1;
}

bool esteTextGol(const Expresie& expresie) {
    const auto* text = dynamic_cast<const ExpresieText*>(&expresie);
    return text != nullptr && text->valoare.empty();
}

std::optional<ConstantaLocala> extrageConstanta(
    const Expresie& expresie) {
    ConstantaLocala constanta;
    if (const auto* numar =
            dynamic_cast<const ExpresieNumar*>(&expresie)) {
        constanta.tip = TipData::Intreg;
        constanta.intreg = numar->valoare;
        return constanta;
    }
    if (const auto* numarReal =
            dynamic_cast<const ExpresieNumarReal*>(&expresie)) {
        constanta.tip = TipData::Real;
        constanta.real = numarReal->valoare;
        constanta.textReal = numarReal->text;
        return constanta;
    }
    if (const auto* text =
            dynamic_cast<const ExpresieText*>(&expresie)) {
        constanta.tip = TipData::Text;
        constanta.text = text->valoare;
        return constanta;
    }
    if (const auto* logic =
            dynamic_cast<const ExpresieLogic*>(&expresie)) {
        constanta.tip = TipData::Logic;
        constanta.logic = logic->valoare;
        return constanta;
    }
    return std::nullopt;
}

std::unique_ptr<Expresie> creeazaExpresie(
    const ConstantaLocala& constanta) {
    if (constanta.tip == TipData::Intreg) {
        return std::make_unique<ExpresieNumar>(constanta.intreg);
    }
    if (constanta.tip == TipData::Real) {
        return std::make_unique<ExpresieNumarReal>(
            constanta.real, constanta.textReal);
    }
    if (constanta.tip == TipData::Text) {
        return std::make_unique<ExpresieText>(constanta.text);
    }
    return std::make_unique<ExpresieLogic>(constanta.logic);
}

bool esteExpresiePuraPropagare(const Expresie& expresie) {
    if (dynamic_cast<const ExpresieApelFunctie*>(&expresie) != nullptr ||
        dynamic_cast<const ExpresieApelMetoda*>(&expresie) != nullptr ||
        dynamic_cast<const ExpresieAdresa*>(&expresie) != nullptr) {
        return false;
    }
    if (const auto* binara =
            dynamic_cast<const ExpresieBinara*>(&expresie)) {
        return esteExpresiePuraPropagare(*binara->stanga) &&
               esteExpresiePuraPropagare(*binara->dreapta);
    }
    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        return esteExpresiePuraPropagare(*comparatie->stanga) &&
               esteExpresiePuraPropagare(*comparatie->dreapta);
    }
    if (const auto* logica =
            dynamic_cast<const ExpresieLogica*>(&expresie)) {
        return esteExpresiePuraPropagare(*logica->stanga) &&
               esteExpresiePuraPropagare(*logica->dreapta);
    }
    if (const auto* negare =
            dynamic_cast<const ExpresieNegare*>(&expresie)) {
        return esteExpresiePuraPropagare(*negare->expresie);
    }
    if (const auto* minus =
            dynamic_cast<const ExpresieMinus*>(&expresie)) {
        return esteExpresiePuraPropagare(*minus->expresie);
    }
    if (const auto* conversie =
            dynamic_cast<const ExpresieConversie*>(&expresie)) {
        return esteExpresiePuraPropagare(*conversie->valoare);
    }
    if (const auto* lista =
            dynamic_cast<const ExpresieLista*>(&expresie)) {
        bool pura = true;
        for (const auto& element : lista->elemente) {
            pura = pura && esteExpresiePuraPropagare(*element);
        }
        return pura;
    }
    if (const auto* indexare =
            dynamic_cast<const ExpresieIndexare*>(&expresie)) {
        return esteExpresiePuraPropagare(*indexare->baza) &&
               esteExpresiePuraPropagare(*indexare->index);
    }
    if (const auto* membru =
            dynamic_cast<const ExpresieMembru*>(&expresie)) {
        return esteExpresiePuraPropagare(*membru->baza);
    }
    if (const auto* dereferentiere =
            dynamic_cast<const ExpresieDereferentiere*>(&expresie)) {
        return esteExpresiePuraPropagare(*dereferentiere->expresie);
    }
    return true;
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
        if (operatie == '+' &&
            (esteZeroIntreg(*binara.dreapta) ||
             esteTextGol(*binara.dreapta))) {
            expresie = std::move(binara.stanga);
            return;
        }
        if (operatie == '+' &&
            (esteZeroIntreg(*binara.stanga) ||
             esteTextGol(*binara.stanga))) {
            expresie = std::move(binara.dreapta);
            return;
        }
        if ((operatie == '-' && esteZeroIntreg(*binara.dreapta)) ||
            (operatie == '*' && esteUnuIntreg(*binara.dreapta)) ||
            (operatie == '/' && esteUnuIntreg(*binara.dreapta))) {
            expresie = std::move(binara.stanga);
            return;
        }
        if (operatie == '*' && esteUnuIntreg(*binara.stanga)) {
            expresie = std::move(binara.dreapta);
            return;
        }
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

void pliazaConversie(
    ExpresieConversie& conversie,
    std::unique_ptr<Expresie>& expresie) {
    std::unique_ptr<Expresie> rezultat;
    if (conversie.tinta == conversie.sursaTip) {
        const bool esteConstanta =
            dynamic_cast<const ExpresieNumar*>(
                conversie.valoare.get()) != nullptr ||
            dynamic_cast<const ExpresieNumarReal*>(
                conversie.valoare.get()) != nullptr ||
            dynamic_cast<const ExpresieText*>(
                conversie.valoare.get()) != nullptr;
        if (esteConstanta) {
            rezultat = std::move(conversie.valoare);
        }
    } else if (const auto* numar =
                   dynamic_cast<const ExpresieNumar*>(
                       conversie.valoare.get())) {
        if (conversie.tinta == TipData::Text) {
            rezultat = std::make_unique<ExpresieText>(
                std::to_string(numar->valoare));
        } else if (conversie.tinta == TipData::Real) {
            rezultat = std::make_unique<ExpresieNumarReal>(
                static_cast<double>(numar->valoare),
                formateazaReal(static_cast<double>(numar->valoare)));
        }
    } else if (const auto* real =
                   dynamic_cast<const ExpresieNumarReal*>(
                       conversie.valoare.get())) {
        if (conversie.tinta == TipData::Text) {
            rezultat = std::make_unique<ExpresieText>(
                formateazaTextReal(real->valoare));
        } else if (conversie.tinta == TipData::Intreg) {
            const auto intreg = convertesteRealLaIntreg(real->valoare);
            if (intreg.has_value()) {
                rezultat = std::make_unique<ExpresieNumar>(*intreg);
            }
        }
    } else if (const auto* text =
                   dynamic_cast<const ExpresieText*>(
                       conversie.valoare.get())) {
        if (conversie.tinta == TipData::Intreg) {
            const auto intreg =
                parseazaIntregText(decodaText(text->valoare));
            if (intreg.has_value()) {
                rezultat = std::make_unique<ExpresieNumar>(*intreg);
            }
        } else if (conversie.tinta == TipData::Real) {
            const auto valoareReal =
                parseazaRealText(decodaText(text->valoare));
            if (valoareReal.has_value()) {
                rezultat = std::make_unique<ExpresieNumarReal>(
                    *valoareReal, formateazaReal(*valoareReal));
            }
        }
    } else if (const auto* logic =
                   dynamic_cast<const ExpresieLogic*>(
                       conversie.valoare.get())) {
        if (conversie.tinta == TipData::Intreg) {
            rezultat = std::make_unique<ExpresieNumar>(
                logic->valoare ? 1 : 0);
        } else if (conversie.tinta == TipData::Real) {
            const double valoare = logic->valoare ? 1.0 : 0.0;
            rezultat = std::make_unique<ExpresieNumarReal>(
                valoare, formateazaReal(valoare));
        } else if (conversie.tinta == TipData::Text) {
            rezultat = std::make_unique<ExpresieText>(
                logic->valoare ? "adevarat" : "fals");
        }
    }
    if (rezultat != nullptr) {
        expresie = std::move(rezultat);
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
    HartaConstante constante;
    bool terminat = false;
    for (auto& instructiune : instructiuni) {
        if (terminat) {
            break;
        }
        const bool expresieRiscanta =
            propagaInInstructiune(*instructiune, constante);
        optimizeazaInstructiune(*instructiune);
        actualizeazaConstante(
            *instructiune, expresieRiscanta, constante);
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

bool OptimizatorAST::propagaInInstructiune(
    Instructiune& instructiune,
    const HartaConstante& constante) const {
    if (auto* declarare = dynamic_cast<Declarare*>(&instructiune)) {
        if (!esteExpresiePuraPropagare(*declarare->valoare)) {
            return true;
        }
        optimizeazaExpresie(declarare->valoare, &constante);
        return false;
    }
    if (auto* atribuire = dynamic_cast<Atribuire*>(&instructiune)) {
        if (dynamic_cast<ExpresieVariabila*>(
                atribuire->destinatie.get()) == nullptr) {
            return false;
        }
        if (!esteExpresiePuraPropagare(*atribuire->valoare)) {
            return true;
        }
        optimizeazaExpresie(atribuire->valoare, &constante);
        return false;
    }
    if (auto* afisare = dynamic_cast<Afisare*>(&instructiune)) {
        if (!esteExpresiePuraPropagare(*afisare->expresie)) {
            return true;
        }
        optimizeazaExpresie(afisare->expresie, &constante);
        return false;
    }
    if (auto* returneaza = dynamic_cast<Returneaza*>(&instructiune)) {
        if (!esteExpresiePuraPropagare(*returneaza->expresie)) {
            return true;
        }
        optimizeazaExpresie(returneaza->expresie, &constante);
        return false;
    }
    if (auto* daca = dynamic_cast<Daca*>(&instructiune)) {
        if (esteExpresiePuraPropagare(*daca->conditie)) {
            optimizeazaExpresie(daca->conditie, &constante);
        }
        return true;
    }
    if (dynamic_cast<ApelFunctieInstr*>(&instructiune) != nullptr) {
        return true;
    }
    if (dynamic_cast<CatTimp*>(&instructiune) != nullptr) {
        return true;
    }
    if (dynamic_cast<Pentru*>(&instructiune) != nullptr) {
        return true;
    }
    if (dynamic_cast<PentruFiecare*>(&instructiune) != nullptr) {
        return true;
    }
    return false;
}

void OptimizatorAST::actualizeazaConstante(
    Instructiune& instructiune,
    const bool expresieRiscanta,
    HartaConstante& constante) const {
    if (expresieRiscanta) {
        constante.clear();
        return;
    }
    if (auto* declarare = dynamic_cast<Declarare*>(&instructiune)) {
        if (declarare->tip.tipStructura.empty() &&
            !declarare->tip.esteTablou &&
            !declarare->tip.estePointer) {
            const auto constanta =
                extrageConstanta(*declarare->valoare);
            if (constanta.has_value() &&
                constanta->tip == declarare->tip.tip) {
                constante[declarare->nume] = *constanta;
                return;
            }
        }
        constante.erase(declarare->nume);
        return;
    }
    if (auto* atribuire = dynamic_cast<Atribuire*>(&instructiune)) {
        auto* destinatie = dynamic_cast<ExpresieVariabila*>(
            atribuire->destinatie.get());
        if (destinatie == nullptr) {
            constante.clear();
            return;
        }
        const auto gasit = constante.find(destinatie->nume);
        if (gasit == constante.end()) {
            return;
        }
        const auto constanta =
            extrageConstanta(*atribuire->valoare);
        if (constanta.has_value() &&
            constanta->tip == gasit->second.tip) {
            gasit->second = *constanta;
        } else {
            constante.erase(gasit);
        }
        return;
    }
    if (const auto* citeste =
            dynamic_cast<const Citeste*>(&instructiune)) {
        constante.erase(citeste->nume);
    }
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
    if (auto* pentruFiecare =
            dynamic_cast<PentruFiecare*>(&instructiune)) {
        optimizeazaExpresie(pentruFiecare->colectie);
        optimizeazaLista(pentruFiecare->corp);
        return;
    }
}

void OptimizatorAST::optimizeazaExpresie(
    std::unique_ptr<Expresie>& expresie,
    const HartaConstante* constante) const {
    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(expresie.get())) {
        if (constante != nullptr) {
            const auto gasit = constante->find(variabila->nume);
            if (gasit != constante->end()) {
                expresie = creeazaExpresie(gasit->second);
            }
        }
        return;
    }
    if (auto* binara =
            dynamic_cast<ExpresieBinara*>(expresie.get())) {
        optimizeazaExpresie(binara->stanga, constante);
        optimizeazaExpresie(binara->dreapta, constante);
        pliazaBinara(*binara, expresie);
        return;
    }
    if (auto* comparatie =
            dynamic_cast<ExpresieComparatie*>(expresie.get())) {
        optimizeazaExpresie(comparatie->stanga, constante);
        optimizeazaExpresie(comparatie->dreapta, constante);
        pliazaComparatie(*comparatie, expresie);
        return;
    }
    if (auto* logica =
            dynamic_cast<ExpresieLogica*>(expresie.get())) {
        optimizeazaExpresie(logica->stanga, constante);
        optimizeazaExpresie(logica->dreapta, constante);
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
        optimizeazaExpresie(negare->expresie, constante);
        if (const auto* valoare =
                dynamic_cast<const ExpresieLogic*>(
                    negare->expresie.get())) {
            const bool rezultat = !valoare->valoare;
            expresie = std::make_unique<ExpresieLogic>(rezultat);
            return;
        }
        if (auto* interioara =
                dynamic_cast<ExpresieNegare*>(
                    negare->expresie.get())) {
            auto interior = std::move(interioara->expresie);
            expresie = std::move(interior);
            return;
        }
        return;
    }
    if (auto* minus =
            dynamic_cast<ExpresieMinus*>(expresie.get())) {
        optimizeazaExpresie(minus->expresie, constante);
        if (const auto* numar =
                dynamic_cast<const ExpresieNumar*>(
                    minus->expresie.get())) {
            if (numar->valoare == std::numeric_limits<int>::min()) {
                return;
            }
            const int rezultat = -numar->valoare;
            expresie = std::make_unique<ExpresieNumar>(rezultat);
            return;
        }
        if (const auto* numarReal =
                dynamic_cast<const ExpresieNumarReal*>(
                    minus->expresie.get())) {
            const double rezultat = -numarReal->valoare;
            expresie = std::make_unique<ExpresieNumarReal>(
                rezultat, formateazaReal(rezultat));
            return;
        }
        if (auto* interioara =
                dynamic_cast<ExpresieMinus*>(
                    minus->expresie.get())) {
            auto interior = std::move(interioara->expresie);
            expresie = std::move(interior);
            return;
        }
        return;
    }
    if (auto* conversie =
            dynamic_cast<ExpresieConversie*>(expresie.get())) {
        optimizeazaExpresie(conversie->valoare, constante);
        pliazaConversie(*conversie, expresie);
        return;
    }
    if (auto* lista =
            dynamic_cast<ExpresieLista*>(expresie.get())) {
        for (auto& element : lista->elemente) {
            optimizeazaExpresie(element, constante);
        }
        return;
    }
    if (auto* indexare =
            dynamic_cast<ExpresieIndexare*>(expresie.get())) {
        optimizeazaExpresie(indexare->baza, constante);
        optimizeazaExpresie(indexare->index, constante);
        return;
    }
    if (auto* membru =
            dynamic_cast<ExpresieMembru*>(expresie.get())) {
        optimizeazaExpresie(membru->baza, constante);
        return;
    }
    if (auto* adresa =
            dynamic_cast<ExpresieAdresa*>(expresie.get())) {
        optimizeazaExpresie(adresa->expresie, constante);
        return;
    }
    if (auto* dereferentiere =
            dynamic_cast<ExpresieDereferentiere*>(expresie.get())) {
        optimizeazaExpresie(dereferentiere->expresie, constante);
        return;
    }
    if (auto* apel =
            dynamic_cast<ExpresieApelFunctie*>(expresie.get())) {
        for (auto& argument : apel->argumente) {
            optimizeazaExpresie(argument, constante);
        }
        return;
    }
    if (auto* apelMetoda =
            dynamic_cast<ExpresieApelMetoda*>(expresie.get())) {
        optimizeazaExpresie(apelMetoda->baza, constante);
        for (auto& argument : apelMetoda->argumente) {
            optimizeazaExpresie(argument, constante);
        }
        return;
    }
}
