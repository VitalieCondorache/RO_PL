#include "parser.hpp"

#include <cerrno>
#include <cmath>
#include <cstdlib>
#include <limits>
#include <utility>

namespace {

constexpr long long LIMITA_INTREG = 2147483647LL;
constexpr long long LIMITA_MIN_INTREG = 2147483648LL;
constexpr std::size_t LIMITA_ADANCIME = 256;

class GuardAdancime {
public:
    explicit GuardAdancime(std::size_t& adancime)
        : adancime_(adancime) {
        ++adancime_;
    }

    GuardAdancime(const GuardAdancime&) = delete;
    GuardAdancime& operator=(const GuardAdancime&) = delete;

    ~GuardAdancime() {
        --adancime_;
    }

private:
    std::size_t& adancime_;
};

std::optional<long long> parseazaMagnitudineIntreaga(
    const std::string& text,
    const long long limita) {
    long long valoare = 0;
    for (const char caracter : text) {
        const long long cifra = caracter - '0';
        if (valoare > (limita - cifra) / 10) {
            return std::nullopt;
        }
        valoare = valoare * 10 + cifra;
    }
    return valoare;
}

std::optional<double> parseazaNumarZecimal(
    const std::string& text) {
    errno = 0;
    char* sfarsit = nullptr;
    const double valoare = std::strtod(text.c_str(), &sfarsit);
    if (sfarsit == text.c_str() || *sfarsit != '\0' ||
        errno == ERANGE || !std::isfinite(valoare)) {
        return std::nullopt;
    }
    return valoare;
}

} // namespace

Parser::Parser(std::vector<Token> tokenuri)
    : tokenuri_(std::move(tokenuri)) {}

Program Parser::analizeaza() {
    Program program;

    if (!asteapta(TipToken::Incepe,
                  "se astepta cuvantul 'incepe' la inceputul programului")) {
        sincronizeaza();
    }

    while (!este(TipToken::Sfarsit) && !esteSfarsit()) {
        if (este(TipToken::Structura) ||
            este(TipToken::Clasa)) {
            auto structura = parseazaStructura();
            if (structura != nullptr) {
                program.structuri.push_back(std::move(structura));
            }
        } else if (este(TipToken::Functie)) {
            auto functie = parseazaFunctie();
            if (functie != nullptr) {
                program.functii.push_back(std::move(functie));
            }
        } else if (este(TipToken::Sablon)) {
            parseazaDeclaratieSablon(program);
        } else {
            auto instructiune = parseazaInstructiune();
            if (instructiune != nullptr) {
                program.instructiuni.push_back(std::move(instructiune));
            }
        }
    }

    if (!asteapta(TipToken::Sfarsit,
                  "se astepta cuvantul 'sfarsit' la sfarsitul programului")) {
        sincronizeaza();
    }

    return program;
}

const std::vector<EroareSintaxa>& Parser::erori() const {
    return erori_;
}

std::unique_ptr<Instructiune> Parser::parseazaInstructiune(
    const bool permiteReturneaza) {
    if (esteTip()) {
        return parseazaDeclarare();
    }
    if (este(TipToken::Identificator)) {
        if (pozitie_ + 1 < tokenuri_.size() &&
            tokenuri_[pozitie_ + 1].tip ==
                TipToken::ParantezaStanga) {
            const Pozitie pozitie{
                curent().linie, curent().coloana};
            const std::string nume = avanseaza().text;
            return parseazaFinalApel(
                parseazaPostfix(parseazaApelFunctie(nume, pozitie)),
                pozitie);
        }
        if (pozitie_ + 1 < tokenuri_.size() &&
            tokenuri_[pozitie_ + 1].tip == TipToken::MaiMic) {
            const std::size_t start = pozitie_;
            const std::size_t eroriStart = erori_.size();
            const Pozitie pozitie{
                curent().linie, curent().coloana};
            const std::string nume = avanseaza().text;
            auto explicite = incearcaArgumenteSablon();
            if (explicite.has_value() &&
                este(TipToken::ParantezaStanga)) {
                auto argumente = parseazaArgumente();
                auto apel = std::make_unique<ExpresieApelFunctie>(
                    nume, std::move(argumente), pozitie);
                apel->argumenteSablonExplicite =
                    std::move(*explicite);
                return parseazaFinalApel(
                    parseazaPostfix(std::move(apel)), pozitie);
            }
            pozitie_ = start;
            erori_.resize(eroriStart);
        }
        if (arataCaDeclarare()) {
            return parseazaDeclarare();
        }
        return parseazaAtribuire();
    }
    if (este(TipToken::Inmultire)) {
        return parseazaAtribuire();
    }
    if (este(TipToken::Afiseaza)) {
        return parseazaAfisare();
    }
    if (este(TipToken::Citeste)) {
        return parseazaCiteste();
    }
    if (este(TipToken::Daca)) {
        return parseazaDaca(permiteReturneaza);
    }
    if (este(TipToken::Cat)) {
        return parseazaCatTimp(permiteReturneaza);
    }
    if (este(TipToken::Pentru)) {
        return parseazaPentru(permiteReturneaza);
    }
    if (este(TipToken::Returneaza)) {
        if (!permiteReturneaza) {
            adaugaEroare(
                "'returneaza' este permis numai in interiorul unei functii");
            avanseaza();
            sincronizeaza();
            return nullptr;
        }
        return parseazaReturneaza();
    }
    if (este(TipToken::Opreste) || este(TipToken::Continua)) {
        const bool esteOpreste = este(TipToken::Opreste);
        const Pozitie pozitie{
            curent().linie, curent().coloana};
        if (adancimeBucla_ == 0) {
            adaugaEroare(
                std::string("'") +
                    (esteOpreste ? "opreste" : "continua") +
                    "' este permis numai in interiorul unei bucle");
            avanseaza();
            sincronizeaza();
            return nullptr;
        }
        avanseaza();
        if (!asteapta(TipToken::PunctSiVirgula,
                      "lipseste ';' la sfarsitul instructiunii")) {
            sincronizeaza();
        }
        if (esteOpreste) {
            return std::make_unique<Opreste>(pozitie);
        }
        return std::make_unique<Continua>(pozitie);
    }

    adaugaEroare("se astepta o instructiune");
    avanseaza();
    sincronizeaza();
    return nullptr;
}

std::unique_ptr<Instructiune> Parser::parseazaDeclarare() {
    TipValoare tip;
    if (!parseazaTipDeclarare(tip)) {
        adaugaEroare("se astepta tipul variabilei");
        sincronizeaza();
        return nullptr;
    }

    if (!este(TipToken::Identificator)) {
        adaugaEroare("se astepta un nume de variabila");
        sincronizeaza();
        return nullptr;
    }
    const Token& tokenNume = curent();
    const std::string nume = avanseaza().text;
    const Pozitie pozitieNume{
        tokenNume.linie, tokenNume.coloana};

    if (!asteapta(TipToken::Egal,
                  "se astepta '=' dupa numele variabilei")) {
        sincronizeaza();
        return nullptr;
    }

    auto valoare = parseazaExpresie();
    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Declarare>(
        tip, nume, std::move(valoare), pozitieNume);
}

std::unique_ptr<Structura> Parser::parseazaStructura() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!este(TipToken::Identificator)) {
        adaugaEroare("se astepta numele structurii");
        sincronizeaza();
        return nullptr;
    }
    const std::string nume = avanseaza().text;

    std::string baza;
    Pozitie pozitieBaza = pozitie;
    if (este(TipToken::Mosteneste)) {
        avanseaza();
        if (!este(TipToken::Identificator)) {
            adaugaEroare("se astepta numele clasei de baza");
            sincronizeaza();
            return nullptr;
        }
        const Token& tokenBaza = curent();
        baza = avanseaza().text;
        pozitieBaza = Pozitie{tokenBaza.linie, tokenBaza.coloana};
    }

    if (!asteapta(TipToken::AccoladaStanga,
                  "se astepta '{' dupa numele structurii")) {
        sincronizeaza();
        return nullptr;
    }

    std::vector<CampStructura> campuri;
    std::vector<std::unique_ptr<Functie>> metode;
    while (!este(TipToken::AccoladaDreapta) && !esteSfarsit()) {
        if (este(TipToken::Functie)) {
            auto metoda = parseazaFunctie();
            if (metoda != nullptr) {
                metode.push_back(std::move(metoda));
            }
            continue;
        }
        TipValoare tip;
        if (!parseazaTipDeclarare(tip)) {
            adaugaEroare("se astepta tipul campului");
            sincronizeaza();
            break;
        }
        if (!este(TipToken::Identificator)) {
            adaugaEroare("se astepta numele campului");
            sincronizeaza();
            break;
        }
        const Token& tokenCamp = curent();
        campuri.push_back(
            CampStructura{tip, avanseaza().text,
                          Pozitie{tokenCamp.linie, tokenCamp.coloana}});
        if (!asteapta(TipToken::PunctSiVirgula,
                      "lipseste ';' dupa camp")) {
            sincronizeaza();
        }
    }

    if (!asteapta(TipToken::AccoladaDreapta,
                  "se astepta '}' pentru structura")) {
        sincronizeaza();
    }

    return std::make_unique<Structura>(
        nume, baza, pozitieBaza,
        std::move(campuri), std::move(metode), pozitie);
}

void Parser::parseazaDeclaratieSablon(Program& program) {
    avanseaza();
    std::vector<std::string> parametri;
    while (true) {
        if (!este(TipToken::Identificator)) {
            adaugaEroare("se astepta numele parametrului sablon");
            sincronizeaza();
            return;
        }
        parametri.push_back(avanseaza().text);
        if (!este(TipToken::Virgula)) {
            break;
        }
        avanseaza();
    }

    if (este(TipToken::Functie)) {
        auto functie = parseazaFunctie();
        if (functie != nullptr) {
            functie->sabloane = std::move(parametri);
            program.functii.push_back(std::move(functie));
        }
        return;
    }

    if (este(TipToken::Structura) || este(TipToken::Clasa)) {
        auto structura = parseazaStructura();
        if (structura != nullptr) {
            structura->sabloane = std::move(parametri);
            program.structuri.push_back(std::move(structura));
        }
        return;
    }

    adaugaEroare("dupa 'sablon' se astepta 'functie' sau 'clasa'");
    sincronizeaza();
}

std::unique_ptr<Instructiune> Parser::parseazaAtribuire() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    std::unique_ptr<Expresie> destinatie;

    if (este(TipToken::Identificator)) {
        const Token& token = curent();
        const std::string nume = avanseaza().text;
        destinatie = parseazaPostfix(
            std::make_unique<ExpresieVariabila>(
                nume,
                Pozitie{token.linie, token.coloana}));
    } else {
        destinatie = parseazaFactor();
    }

    if (este(TipToken::PunctSiVirgula) &&
        dynamic_cast<ExpresieApelMetoda*>(destinatie.get()) != nullptr) {
        avanseaza();
        return std::make_unique<ApelFunctieInstr>(
            std::move(destinatie), pozitie);
    }

    if (!asteapta(TipToken::Egal,
                  "se astepta '=' dupa numele variabilei")) {
        sincronizeaza();
        return nullptr;
    }

    auto valoare = parseazaExpresie();
    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Atribuire>(
        std::move(destinatie), std::move(valoare), pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaAfisare() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'afiseaza'")) {
        sincronizeaza();
        return nullptr;
    }

    auto expresie = parseazaExpresie();

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa expresie")) {
        sincronizeaza();
        return nullptr;
    }

    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Afisare>(std::move(expresie), pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaCiteste() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!este(TipToken::Identificator)) {
        adaugaEroare("se astepta numele variabilei");
        sincronizeaza();
        return nullptr;
    }
    const std::string nume = avanseaza().text;

    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Citeste>(nume, pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaDaca(
    const bool permiteReturneaza) {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'daca'")) {
        sincronizeaza();
        return nullptr;
    }

    auto conditie = parseazaExpresie();

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa conditie")) {
        sincronizeaza();
        return nullptr;
    }

    auto atunci = parseazaBloc(permiteReturneaza);
    bool areAltFel = false;
    std::vector<std::unique_ptr<Instructiune>> altfel;

    if (este(TipToken::AltFel)) {
        areAltFel = true;
        avanseaza();
        if (este(TipToken::Daca)) {
            auto imbricat = parseazaDaca(permiteReturneaza);
            if (imbricat != nullptr) {
                altfel.push_back(std::move(imbricat));
            }
        } else {
            altfel = parseazaBloc(permiteReturneaza);
        }
    }

    return std::make_unique<Daca>(
        std::move(conditie),
        std::move(atunci),
        std::move(altfel),
        areAltFel,
        pozitie);
}

std::vector<std::unique_ptr<Instructiune>> Parser::parseazaBloc(
    const bool permiteReturneaza) {
    std::vector<std::unique_ptr<Instructiune>> instructiuni;

    if (adancimeBloc_ >= LIMITA_ADANCIME) {
        adaugaEroare("codul este prea adanc imbricat");
        while (!esteSfarsit()) {
            avanseaza();
        }
        return instructiuni;
    }
    GuardAdancime guard(adancimeBloc_);

    if (!asteapta(TipToken::AccoladaStanga,
                  "se astepta '{' pentru inceputul blocului")) {
        sincronizeaza();
        return instructiuni;
    }

    while (!este(TipToken::AccoladaDreapta) && !esteSfarsit()) {
        auto instructiune =
            parseazaInstructiune(permiteReturneaza);
        if (instructiune != nullptr) {
            instructiuni.push_back(std::move(instructiune));
        }
    }

    if (!asteapta(TipToken::AccoladaDreapta,
                  "se astepta '}' pentru sfarsitul blocului")) {
        sincronizeaza();
    }

    return instructiuni;
}

std::unique_ptr<Functie> Parser::parseazaFunctie() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    TipValoare tipReturn;
    if (este(TipToken::Nimic)) {
        tipReturn.tip = TipData::Nimic;
        avanseaza();
    } else if (esteTip() ||
               (este(TipToken::Identificator) &&
                pozitie_ + 1 < tokenuri_.size() &&
                tokenuri_[pozitie_ + 1].tip !=
                    TipToken::ParantezaStanga)) {
        parseazaTipDeclarare(tipReturn);
    }

    if (!este(TipToken::Identificator)) {
        adaugaEroare("se astepta numele functiei");
        sincronizeaza();
        return nullptr;
    }
    const std::string nume = avanseaza().text;

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa numele functiei")) {
        sincronizeaza();
        return nullptr;
    }

    std::vector<Parametru> parametri;
    if (!este(TipToken::ParantezaDreapta)) {
        while (true) {
            TipValoare tipParametru;
            if (!parseazaTipDeclarare(tipParametru)) {
                adaugaEroare("se astepta tipul parametrului");
                sincronizeaza();
                break;
            }
            if (!este(TipToken::Identificator)) {
                adaugaEroare("se astepta numele parametrului");
                sincronizeaza();
                break;
            }
            const Token& tokenParametru = curent();
            parametri.emplace_back(
                tipParametru,
                avanseaza().text,
                Pozitie{tokenParametru.linie, tokenParametru.coloana});

            if (!este(TipToken::Virgula)) {
                break;
            }
            avanseaza();
        }
    }

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa parametri")) {
        sincronizeaza();
        return nullptr;
    }

    auto corp = parseazaBloc(true);
    return std::make_unique<Functie>(
        nume,
        tipReturn,
        std::move(parametri),
        std::move(corp),
        pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaReturneaza() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();
    auto expresie = parseazaExpresie();

    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul instructiunii")) {
        sincronizeaza();
    }

    return std::make_unique<Returneaza>(
        std::move(expresie), pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaCatTimp(
    const bool permiteReturneaza) {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (!asteapta(TipToken::Timp,
                  "se astepta cuvantul 'timp' dupa 'cat'")) {
        sincronizeaza();
        return nullptr;
    }

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'cat timp'")) {
        sincronizeaza();
        return nullptr;
    }

    auto conditie = parseazaExpresie();

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa conditie")) {
        sincronizeaza();
        return nullptr;
    }

    ++adancimeBucla_;
    auto corp = parseazaBloc(permiteReturneaza);
    --adancimeBucla_;
    return std::make_unique<CatTimp>(
        std::move(conditie), std::move(corp), pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaPentru(
    const bool permiteReturneaza) {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    avanseaza();

    if (este(TipToken::Fiecare)) {
        avanseaza();
        if (!este(TipToken::Identificator)) {
            adaugaEroare(
                "se astepta numele variabilei din bucla pentru fiecare");
            sincronizeaza();
            return nullptr;
        }
        const std::string nume = avanseaza().text;
        if (!asteapta(TipToken::In,
                      "se astepta cuvantul 'in' dupa numele variabilei")) {
            sincronizeaza();
            return nullptr;
        }
        auto colectie = parseazaExpresie();
        ++adancimeBucla_;
        auto corp = parseazaBloc(permiteReturneaza);
        --adancimeBucla_;
        return std::make_unique<PentruFiecare>(
            nume, std::move(colectie), std::move(corp), pozitie);
    }

    if (!asteapta(TipToken::ParantezaStanga,
                  "se astepta '(' dupa 'pentru'")) {
        sincronizeaza();
        return nullptr;
    }

    std::unique_ptr<Instructiune> initializare;
    if (arataCaDeclarare()) {
        initializare = parseazaDeclarare();
    } else {
        initializare = parseazaAtribuire();
    }
    if (initializare == nullptr) {
        return nullptr;
    }

    auto conditie = parseazaExpresie();
    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' dupa conditia buclei pentru")) {
        sincronizeaza();
        return nullptr;
    }

    const Pozitie pozitiePas{
        curent().linie, curent().coloana};
    std::unique_ptr<Expresie> destinatie;
    if (este(TipToken::Identificator)) {
        const Token& token = curent();
        const std::string nume = avanseaza().text;
        destinatie = parseazaPostfix(
            std::make_unique<ExpresieVariabila>(
                nume,
                Pozitie{token.linie, token.coloana}));
    } else {
        destinatie = parseazaFactor();
    }
    if (!asteapta(TipToken::Egal,
                  "se astepta '=' in pasul buclei pentru")) {
        sincronizeaza();
        return nullptr;
    }
    auto valoarePas = parseazaExpresie();
    auto pas = std::make_unique<Atribuire>(
        std::move(destinatie), std::move(valoarePas), pozitiePas);
    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa pasul buclei")) {
        sincronizeaza();
        return nullptr;
    }

    ++adancimeBucla_;
    auto corp = parseazaBloc(permiteReturneaza);
    --adancimeBucla_;
    return std::make_unique<Pentru>(
        std::move(initializare),
        std::move(conditie),
        std::move(pas),
        std::move(corp),
        pozitie);
}

std::unique_ptr<Instructiune> Parser::parseazaFinalApel(
    std::unique_ptr<Expresie> expresie,
    Pozitie pozitie) {
    if (dynamic_cast<ExpresieApelFunctie*>(expresie.get()) ==
            nullptr &&
        dynamic_cast<ExpresieApelMetoda*>(expresie.get()) ==
            nullptr) {
        adaugaEroare("se astepta o instructiune");
        sincronizeaza();
        return nullptr;
    }
    if (!asteapta(TipToken::PunctSiVirgula,
                  "lipseste ';' la sfarsitul apelului")) {
        sincronizeaza();
        return nullptr;
    }
    return std::make_unique<ApelFunctieInstr>(
        std::move(expresie), pozitie);
}

std::optional<std::vector<TipValoare>>
Parser::incearcaArgumenteSablon() {
    const std::size_t start = pozitie_;
    const std::size_t eroriStart = erori_.size();
    avanseaza();
    std::vector<TipValoare> argumente;
    while (true) {
        TipValoare argument;
        if (!parseazaTipDeclarare(argument)) {
            erori_.resize(eroriStart);
            pozitie_ = start;
            return std::nullopt;
        }
        argumente.push_back(std::move(argument));
        if (!este(TipToken::Virgula)) {
            break;
        }
        avanseaza();
    }
    if (!este(TipToken::MaiMare)) {
        erori_.resize(eroriStart);
        pozitie_ = start;
        return std::nullopt;
    }
    avanseaza();
    if (!este(TipToken::ParantezaStanga)) {
        erori_.resize(eroriStart);
        pozitie_ = start;
        return std::nullopt;
    }
    return argumente;
}

std::unique_ptr<Expresie> Parser::parseazaExpresie() {
    if (adancimeExpresie_ >= LIMITA_ADANCIME) {
        adaugaEroare("expresiile sunt prea adanc imbricate");
        sincronizeaza();
        return std::make_unique<ExpresieNecunoscuta>();
    }
    GuardAdancime guard(adancimeExpresie_);
    return parseazaLogica();
}

std::unique_ptr<Expresie> Parser::parseazaLogica() {
    auto stanga = parseazaNegare();

    while (este(TipToken::Si) || este(TipToken::Sau)) {
        const std::string operatie = avanseaza().text;
        auto dreapta = parseazaNegare();
        stanga = std::make_unique<ExpresieLogica>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaNegare() {
    if (este(TipToken::Nu)) {
        avanseaza();
        return std::make_unique<ExpresieNegare>(
            parseazaNegare());
    }

    return parseazaComparatie();
}

std::unique_ptr<Expresie> Parser::parseazaComparatie() {
    auto stanga = parseazaAritmetica();

    if (este(TipToken::EgalEgal) ||
        este(TipToken::Diferit) ||
        este(TipToken::MaiMic) ||
        este(TipToken::MaiMicSauEgal) ||
        este(TipToken::MaiMare) ||
        este(TipToken::MaiMareSauEgal)) {
        const std::string operatie = avanseaza().text;
        auto dreapta = parseazaAritmetica();
        return std::make_unique<ExpresieComparatie>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaAritmetica() {
    auto stanga = parseazaTermen();

    while (este(TipToken::Plus) || este(TipToken::Minus)) {
        const char operatie = avanseaza().text[0];
        auto dreapta = parseazaTermen();
        stanga = std::make_unique<ExpresieBinara>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaTermen() {
    auto stanga = parseazaFactor();

    while (este(TipToken::Inmultire) ||
           este(TipToken::Impartire) ||
           este(TipToken::Modulo)) {
        const char operatie = avanseaza().text[0];
        auto dreapta = parseazaFactor();
        stanga = std::make_unique<ExpresieBinara>(
            operatie, std::move(stanga), std::move(dreapta));
    }

    return stanga;
}

std::unique_ptr<Expresie> Parser::parseazaFactor() {
    if (adancimeExpresie_ >= LIMITA_ADANCIME) {
        adaugaEroare("expresiile sunt prea adanc imbricate");
        return std::make_unique<ExpresieNecunoscuta>();
    }
    GuardAdancime guard(adancimeExpresie_);

    if ((este(TipToken::Intreg) ||
         este(TipToken::Text) ||
         este(TipToken::Real)) &&
        pozitie_ + 1 < tokenuri_.size() &&
        tokenuri_[pozitie_ + 1].tip == TipToken::ParantezaStanga) {
        return parseazaConversie();
    }

    if (este(TipToken::Numar)) {
        const auto valoare =
            parseazaMagnitudineIntreaga(curent().text, LIMITA_INTREG);
        if (!valoare.has_value()) {
            adaugaEroare("numarul intreg este prea mare");
            avanseaza();
            return parseazaPostfix(
                std::make_unique<ExpresieNecunoscuta>());
        }
        avanseaza();
        return parseazaPostfix(
            std::make_unique<ExpresieNumar>(
                static_cast<int>(*valoare)));
    }

    if (este(TipToken::NumarReal)) {
        const std::string text = curent().text;
        const auto valoare = parseazaNumarZecimal(text);
        if (!valoare.has_value()) {
            adaugaEroare("numarul real este prea mare");
            avanseaza();
            return parseazaPostfix(
                std::make_unique<ExpresieNecunoscuta>());
        }
        avanseaza();
        return parseazaPostfix(
            std::make_unique<ExpresieNumarReal>(*valoare, text));
    }

    if (este(TipToken::TextLiteral)) {
        return parseazaPostfix(
            std::make_unique<ExpresieText>(avanseaza().text));
    }

    if (este(TipToken::Adevarat) || este(TipToken::Fals)) {
        const bool valoare = este(TipToken::Adevarat);
        avanseaza();
        return parseazaPostfix(
            std::make_unique<ExpresieLogic>(valoare));
    }

    if (este(TipToken::Identificator)) {
        const Token& token = curent();
        const Pozitie pozitie{token.linie, token.coloana};
        const std::string nume = avanseaza().text;
        if (este(TipToken::ParantezaStanga)) {
            return parseazaPostfix(
                parseazaApelFunctie(nume, pozitie));
        }
        if (este(TipToken::MaiMic)) {
            auto explicite = incearcaArgumenteSablon();
            if (explicite.has_value() &&
                este(TipToken::ParantezaStanga)) {
                auto argumente = parseazaArgumente();
                auto apel = std::make_unique<ExpresieApelFunctie>(
                    nume, std::move(argumente), pozitie);
                apel->argumenteSablonExplicite =
                    std::move(*explicite);
                return parseazaPostfix(std::move(apel));
            }
        }
        return parseazaPostfix(
            std::make_unique<ExpresieVariabila>(nume, pozitie));
    }

    if (este(TipToken::ParantezaStanga)) {
        avanseaza();
        auto expresie = parseazaExpresie();
        if (!asteapta(TipToken::ParantezaDreapta,
                      "se astepta ')' dupa expresie")) {
            sincronizeaza();
        }
        return parseazaPostfix(std::move(expresie));
    }

    if (este(TipToken::Minus)) {
        avanseaza();
        if (este(TipToken::Numar)) {
            const auto valoare = parseazaMagnitudineIntreaga(
                curent().text, LIMITA_MIN_INTREG);
            if (!valoare.has_value()) {
                adaugaEroare("numarul intreg este prea mare");
                avanseaza();
                return parseazaPostfix(
                    std::make_unique<ExpresieNecunoscuta>());
            }
            avanseaza();
            if (*valoare == LIMITA_MIN_INTREG) {
                return parseazaPostfix(
                    std::make_unique<ExpresieNumar>(
                        std::numeric_limits<int>::min()));
            }
            return parseazaPostfix(std::make_unique<ExpresieMinus>(
                std::make_unique<ExpresieNumar>(
                    static_cast<int>(*valoare))));
        }
        return parseazaPostfix(
            std::make_unique<ExpresieMinus>(parseazaFactor()));
    }

    if (este(TipToken::ParantezaPatrataStanga)) {
        return parseazaLista(TipToken::ParantezaPatrataDreapta);
    }

    if (este(TipToken::AccoladaStanga)) {
        return parseazaLista(TipToken::AccoladaDreapta);
    }

    if (este(TipToken::Ampersand)) {
        avanseaza();
        return parseazaPostfix(
            std::make_unique<ExpresieAdresa>(
                parseazaFactor()));
    }

    if (este(TipToken::Inmultire)) {
        avanseaza();
        return parseazaPostfix(
            std::make_unique<ExpresieDereferentiere>(
                parseazaFactor()));
    }

    adaugaEroare("se astepta un numar, o variabila sau '('");
    sincronizeaza();
    return std::make_unique<ExpresieNecunoscuta>();
}

std::unique_ptr<Expresie> Parser::parseazaPostfix(
    std::unique_ptr<Expresie> expresie) {
    while (este(TipToken::ParantezaPatrataStanga) ||
           este(TipToken::Punct)) {
        if (este(TipToken::ParantezaPatrataStanga)) {
            avanseaza();
            auto index = parseazaExpresie();
            if (!asteapta(TipToken::ParantezaPatrataDreapta,
                          "se astepta ']' dupa index")) {
                sincronizeaza();
            }
            expresie = std::make_unique<ExpresieIndexare>(
                std::move(expresie), std::move(index));
        } else {
            avanseaza();
            if (!este(TipToken::Identificator)) {
                adaugaEroare("se astepta numele membrului");
                sincronizeaza();
                break;
            }
            const Token& tokenMembru = curent();
            const std::string numeMembru = avanseaza().text;
            if (este(TipToken::ParantezaStanga)) {
                auto argumente = parseazaArgumente();
                expresie = std::make_unique<ExpresieApelMetoda>(
                    std::move(expresie),
                    numeMembru,
                    std::move(argumente),
                    Pozitie{tokenMembru.linie, tokenMembru.coloana});
            } else {
                expresie = std::make_unique<ExpresieMembru>(
                    std::move(expresie), numeMembru);
            }
        }
    }
    return expresie; }

std::unique_ptr<Expresie> Parser::parseazaConversie() {
    const Pozitie pozitie{
        curent().linie, curent().coloana};
    const TipData tinta = parseazaTip();
    avanseaza();
    auto valoare = parseazaExpresie();
    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa valoarea conversiei")) {
        sincronizeaza();
    }
    return parseazaPostfix(std::make_unique<ExpresieConversie>(
        tinta, std::move(valoare), pozitie));
}

std::unique_ptr<Expresie> Parser::parseazaLista(
    const TipToken sfarsit) {
    avanseaza();
    std::vector<std::unique_ptr<Expresie>> elemente;

    if (!este(sfarsit)) {
        while (true) {
            elemente.push_back(parseazaExpresie());
            if (!este(TipToken::Virgula)) {
                break;
            }
            avanseaza();
        }
    }

    if (!asteapta(sfarsit, "se astepta sfarsitul listei")) {
        sincronizeaza();
    }
    return std::make_unique<ExpresieLista>(std::move(elemente));
}

std::unique_ptr<ExpresieApelFunctie> Parser::parseazaApelFunctie(
    std::string nume,
    const Pozitie pozitie) {
    auto argumente = parseazaArgumente();
    return std::make_unique<ExpresieApelFunctie>(
        std::move(nume), std::move(argumente), pozitie);
}

std::vector<std::unique_ptr<Expresie>> Parser::parseazaArgumente() {
    avanseaza();
    std::vector<std::unique_ptr<Expresie>> argumente;

    if (!este(TipToken::ParantezaDreapta)) {
        while (true) {
            argumente.push_back(parseazaExpresie());
            if (!este(TipToken::Virgula)) {
                break;
            }
            avanseaza();
        }
    }

    if (!asteapta(TipToken::ParantezaDreapta,
                  "se astepta ')' dupa argumente")) {
        sincronizeaza();
    }

    return argumente;
}

bool Parser::asteapta(TipToken tip, const std::string& mesaj) {
    if (este(tip)) {
        avanseaza();
        return true;
    }

    adaugaEroare(mesaj);
    return false;
}

bool Parser::este(TipToken tip) const {
    return curent().tip == tip;
}

TipData Parser::parseazaTip() {
    const TipToken tip = curent().tip;
    avanseaza();

    switch (tip) {
        case TipToken::Text:
            return TipData::Text;
        case TipToken::Logic:
            return TipData::Logic;
        case TipToken::Real:
            return TipData::Real;
        default:
            return TipData::Intreg;
    }

}

bool Parser::parseazaTipDeclarare(TipValoare& tip) {
    if (esteTip()) {
        tip.tip = parseazaTip();
    } else if (este(TipToken::Identificator)) {
        tip.tipStructura = avanseaza().text;
        if (este(TipToken::MaiMic)) {
            avanseaza();
            while (true) {
                TipValoare argument;
                if (!parseazaTipDeclarare(argument)) {
                    adaugaEroare("se astepta un tip sablon");
                    return false;
                }
                tip.argumenteSablon.push_back(std::move(argument));
                if (!este(TipToken::Virgula)) {
                    break;
                }
                avanseaza();
            }
            if (!asteapta(TipToken::MaiMare,
                          "se astepta '>' dupa argumentele sablon")) {
                return false;
            }
        }
    } else {
        return false;
    }

    std::size_t nivelTablou = 0;
    while (este(TipToken::ParantezaPatrataStanga)) {
        avanseaza();
        if (!asteapta(TipToken::ParantezaPatrataDreapta,
                      "se astepta ']' dupa '['")) {
            return false;
        }
        ++nivelTablou;
    }
    if (nivelTablou > 0) {
        tip.esteTablou = true;
        tip.dimensiuniTablou = nivelTablou;
    }

    if (este(TipToken::Inmultire)) {
        avanseaza();
        tip.estePointer = true;
    }

    return true;
}

bool Parser::esteTip() const {
    return este(TipToken::Intreg) ||
           este(TipToken::Text) ||
           este(TipToken::Logic) ||
           este(TipToken::Real);
}

bool Parser::arataCaDeclarare() const {
    if (esteTip()) {
        return true;
    }
    if (!este(TipToken::Identificator) ||
        pozitie_ + 1 >= tokenuri_.size()) {
        return false;
    }
    const TipToken urmator = tokenuri_[pozitie_ + 1].tip;
    if (urmator == TipToken::Identificator ||
        urmator == TipToken::Inmultire ||
        urmator == TipToken::MaiMic) {
        return true;
    }
    return urmator == TipToken::ParantezaPatrataStanga &&
           pozitie_ + 2 < tokenuri_.size() &&
           tokenuri_[pozitie_ + 2].tip ==
               TipToken::ParantezaPatrataDreapta;
}

bool Parser::esteSfarsit() const {
    return este(TipToken::SfarsitFisier);
}

const Token& Parser::curent() const {
    return tokenuri_[pozitie_];
}

const Token& Parser::avanseaza() {
    if (esteSfarsit()) {
        return curent();
    }

    ++pozitie_;
    return tokenuri_[pozitie_ - 1];
}

void Parser::adaugaEroare(const std::string& mesaj) {
    erori_.push_back(
        EroareSintaxa{mesaj, curent().linie, curent().coloana});
}

void Parser::sincronizeaza() {
    while (!esteSfarsit()) {
        if (curent().tip == TipToken::PunctSiVirgula) {
            avanseaza();
            return;
        }
        if (curent().tip == TipToken::Intreg ||
            curent().tip == TipToken::Text ||
            curent().tip == TipToken::Logic ||
            curent().tip == TipToken::Real ||
            curent().tip == TipToken::Identificator ||
            curent().tip == TipToken::Afiseaza ||
            curent().tip == TipToken::Citeste ||
            curent().tip == TipToken::Daca ||
            curent().tip == TipToken::Cat ||
            curent().tip == TipToken::Pentru ||
            curent().tip == TipToken::Fiecare ||
            curent().tip == TipToken::In ||
            curent().tip == TipToken::Functie ||
            curent().tip == TipToken::Structura ||
            curent().tip == TipToken::Clasa ||
            curent().tip == TipToken::Mosteneste ||
            curent().tip == TipToken::Sablon ||
            curent().tip == TipToken::Nimic ||
            curent().tip == TipToken::Returneaza ||
            curent().tip == TipToken::Opreste ||
            curent().tip == TipToken::Continua ||
            curent().tip == TipToken::AltFel ||
            curent().tip == TipToken::AccoladaDreapta ||
            curent().tip == TipToken::Sfarsit) {
            return;
        }
        avanseaza();
    }
}
