#include "llvm_codegen.hpp"

#include <cstddef>
#include <locale>
#include <optional>
#include <sstream>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

namespace {

enum class TipLLVM {
    Intreg,
    Real,
    Logic,
    Text,
    Nimic,
    IntregPointer,
    RealPointer,
    LogicPointer,
    TextPointer
};

std::string tipText(const TipLLVM tip) {
    if (tip == TipLLVM::Real) {
        return "double";
    }
    if (tip == TipLLVM::Logic) {
        return "i1";
    }
    if (tip == TipLLVM::Text) {
        return "i8*";
    }
    if (tip == TipLLVM::Nimic) {
        return "void";
    }
    if (tip == TipLLVM::IntregPointer) {
        return "i32*";
    }
    if (tip == TipLLVM::RealPointer) {
        return "double*";
    }
    if (tip == TipLLVM::LogicPointer) {
        return "i1*";
    }
    if (tip == TipLLVM::TextPointer) {
        return "i8**";
    }
    return "i32";
}

bool estePointerLLVM(const TipLLVM tip) {
    return tip == TipLLVM::IntregPointer ||
           tip == TipLLVM::RealPointer ||
           tip == TipLLVM::LogicPointer ||
           tip == TipLLVM::TextPointer;
}

TipLLVM tipPointer(const TipLLVM baza) {
    if (baza == TipLLVM::Real) {
        return TipLLVM::RealPointer;
    }
    if (baza == TipLLVM::Logic) {
        return TipLLVM::LogicPointer;
    }
    if (baza == TipLLVM::Text) {
        return TipLLVM::TextPointer;
    }
    return TipLLVM::IntregPointer;
}

TipLLVM tipPointeaza(const TipLLVM tip) {
    if (tip == TipLLVM::RealPointer) {
        return TipLLVM::Real;
    }
    if (tip == TipLLVM::LogicPointer) {
        return TipLLVM::Logic;
    }
    if (tip == TipLLVM::TextPointer) {
        return TipLLVM::Text;
    }
    return TipLLVM::Intreg;
}

std::string decodaTextLLVM(const std::string& sursa) {
    std::string rezultat;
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

std::string escapaTextLLVM(const std::string& text) {
    static const char* const cifre = "0123456789ABCDEF";
    std::string rezultat;
    for (const char caracter : text) {
        const unsigned char valoare = static_cast<unsigned char>(caracter);
        rezultat += '\\';
        rezultat += cifre[(valoare >> 4) & 0x0F];
        rezultat += cifre[valoare & 0x0F];
    }
    rezultat += "\\00";
    return rezultat;
}

std::string formateazaRealLLVM(const double valoare) {
    std::ostringstream flux;
    flux.imbue(std::locale::classic());
    flux.precision(17);
    flux << valoare;
    std::string text = flux.str();
    const std::size_t exponent = text.find_first_of("eE");
    if (exponent != std::string::npos &&
        text.find('.') == std::string::npos) {
        text.insert(exponent, ".0");
    } else if (text.find('.') == std::string::npos) {
        text += ".0";
    }
    return text;
}

struct Valoare {
    std::string nume;
    TipLLVM tip = TipLLVM::Intreg;
};

struct Variabila {
    std::string adresa;
    TipLLVM tip = TipLLVM::Intreg;
};

struct Adresa {
    std::string nume;
    TipLLVM tip = TipLLVM::Intreg;
};

struct Semnatura {
    TipLLVM retur = TipLLVM::Nimic;
    std::vector<TipLLVM> parametri;
};

struct Bucla {
    std::string continua;
    std::string opreste;
};

class GeneratorIntern {
public:
    RezultatLLVM genereaza(const Program& program);

private:
    void eroare(const Pozitie& pozitie, const std::string& mesaj);
    bool tipScalar(const TipValoare& tip, TipLLVM& rezultat) const;
    void pregatesteFunctie();
    bool pregatesteFunctii(const Program& program);
    std::string genereazaFunctie(const Functie& functie);
    std::string genereazaMain(
        const std::vector<std::unique_ptr<Instructiune>>& instructiuni);
    void genereazaInstructiune(const Instructiune& instructiune);
    void genereazaDaca(const Daca& daca);
    void genereazaCatTimp(const CatTimp& catTimp);
    void genereazaPentru(const Pentru& pentru);
    Valoare genereazaExpresie(
        const Expresie& expresie,
        const Pozitie& pozitie);
    Valoare genereazaBinara(
        const ExpresieBinara& binara,
        Valoare stanga,
        Valoare dreapta,
        const Pozitie& pozitie);
    Valoare genereazaComparatie(
        const ExpresieComparatie& comparatie,
        Valoare stanga,
        Valoare dreapta,
        const Pozitie& pozitie);
    Valoare genereazaLogica(
        const ExpresieLogica& logica,
        const Pozitie& pozitie);
    Valoare genereazaConversie(
        const ExpresieConversie& conversie,
        Valoare valoare,
        const Pozitie& pozitie);
    Valoare genereazaTextLiteral(const std::string& valoare);
    std::optional<Adresa> genereazaAdresa(
        const Expresie& expresie,
        const Pozitie& pozitie);
    Valoare genereazaApel(
        const ExpresieApelFunctie& apel,
        const Pozitie& pozitie);
    bool converteste(
        Valoare& valoare,
        TipLLVM tinta,
        const Pozitie& pozitie);
    void emiteAfisare(const Valoare& valoare);
    std::string nouRegistru();
    std::string nouaAdresa();
    std::string nouaEticheta();
    std::string alocaTemporar(TipLLVM tip);
    void emite(const std::string& linie);
    void emiteEticheta(const std::string& eticheta);
    void emiteSalt(const std::string& eticheta);
    void intraInScop();
    void iesiDinScop();
    std::optional<Variabila> cautaVariabila(
        const std::string& nume) const;

    std::vector<EroareLLVM> erori_;
    std::unordered_map<std::string, Semnatura> semnaturi_;
    std::vector<std::unordered_map<std::string, Variabila>> scopuri_;
    std::vector<Bucla> buclu_;
    std::string allocas_;
    std::string instructiuni_;
    std::string globals_;
    std::size_t contorRegistre_ = 0;
    std::size_t contorAdrese_ = 0;
    std::size_t contorEtichete_ = 0;
    std::size_t contorSiruri_ = 0;
    TipLLVM tipReturnCurent_ = TipLLVM::Intreg;
    bool curentTerminat_ = false;
};

void GeneratorIntern::eroare(
    const Pozitie& pozitie,
    const std::string& mesaj) {
    erori_.push_back(
        EroareLLVM{mesaj, pozitie.linie, pozitie.coloana});
}

bool GeneratorIntern::tipScalar(
    const TipValoare& tip,
    TipLLVM& rezultat) const {
    if (!tip.tipStructura.empty() || tip.esteTablou) {
        return false;
    }
    TipLLVM baza;
    if (tip.tip == TipData::Intreg) {
        baza = TipLLVM::Intreg;
    } else if (tip.tip == TipData::Real) {
        baza = TipLLVM::Real;
    } else if (tip.tip == TipData::Logic) {
        baza = TipLLVM::Logic;
    } else if (tip.tip == TipData::Text) {
        baza = TipLLVM::Text;
    } else {
        return false;
    }
    if (tip.estePointer) {
        rezultat = tipPointer(baza);
    } else {
        rezultat = baza;
    }
    return true;
}

void GeneratorIntern::pregatesteFunctie() {
    allocas_.clear();
    instructiuni_.clear();
    scopuri_.clear();
    buclu_.clear();
    contorRegistre_ = 0;
    contorAdrese_ = 0;
    contorEtichete_ = 0;
    curentTerminat_ = false;
    intraInScop();
}

bool GeneratorIntern::pregatesteFunctii(const Program& program) {
    for (const auto& functie : program.functii) {
        if (!functie->sabloane.empty()) {
            eroare(functie->pozitie,
                   "backendul LLVM nu suporta inca sabloane");
            return false;
        }
        Semnatura semnatura;
        if (functie->tipReturn.tip == TipData::Nimic) {
            semnatura.retur = TipLLVM::Nimic;
        } else if (!tipScalar(functie->tipReturn, semnatura.retur)) {
            eroare(functie->pozitie,
                   "backendul LLVM suporta numai tipuri intreg, real, "
                   "logic sau text");
            return false;
        }
        for (const auto& parametru : functie->parametri) {
            TipLLVM tipParametru;
            if (!tipScalar(parametru.tip, tipParametru)) {
                eroare(parametru.pozitie,
                       "backendul LLVM suporta numai tipuri intreg, "
                       "real, logic sau text");
                return false;
            }
            semnatura.parametri.push_back(tipParametru);
        }
        semnaturi_[functie->nume] = std::move(semnatura);
    }
    return true;
}

std::string GeneratorIntern::nouRegistru() {
    return "%r" + std::to_string(contorRegistre_++); }

std::string GeneratorIntern::nouaAdresa() {
    return "%a" + std::to_string(contorAdrese_++); }

std::string GeneratorIntern::nouaEticheta() {
    return "L" + std::to_string(contorEtichete_++); }

std::string GeneratorIntern::alocaTemporar(const TipLLVM tip) {
    const std::string adresa = nouaAdresa();
    allocas_ += "  " + adresa + " = alloca " + tipText(tip) + "\n";
    return adresa;
}

void GeneratorIntern::emite(const std::string& linie) {
    instructiuni_ += "  " + linie + "\n";
}

void GeneratorIntern::emiteEticheta(const std::string& eticheta) {
    instructiuni_ += eticheta + ":\n";
    curentTerminat_ = false;
}

void GeneratorIntern::emiteSalt(const std::string& eticheta) {
    emite("br label %" + eticheta);
    curentTerminat_ = true;
}

void GeneratorIntern::intraInScop() {
    scopuri_.emplace_back();
}

void GeneratorIntern::iesiDinScop() {
    scopuri_.pop_back();
}

std::optional<Variabila> GeneratorIntern::cautaVariabila(
    const std::string& nume) const {
    for (auto iter = scopuri_.rbegin(); iter != scopuri_.rend(); ++iter) {
        const auto gasita = iter->find(nume);
        if (gasita != iter->end()) {
            return gasita->second;
        }
    }
    return std::nullopt;
}

bool GeneratorIntern::converteste(
    Valoare& valoare,
    const TipLLVM tinta,
    const Pozitie& pozitie) {
    if (valoare.tip == tinta) {
        return true;
    }
    if (tinta == TipLLVM::Real && valoare.tip == TipLLVM::Intreg) {
        const std::string registru = nouRegistru();
        emite(registru + " = sitofp i32 " + valoare.nume +
              " to double");
        valoare.nume = registru;
        valoare.tip = TipLLVM::Real;
        return true;
    }
    eroare(pozitie,
           "backendul LLVM nu suporta inca aceasta conversie");
    return false;
}

void GeneratorIntern::emiteAfisare(const Valoare& valoare) {
    std::string argument = valoare.nume;
    if (valoare.tip == TipLLVM::Logic) {
        const std::string registru = nouRegistru();
        emite(registru + " = zext i1 " + valoare.nume + " to i32");
        argument = registru;
    }
    const std::string format =
        valoare.tip == TipLLVM::Real
            ? "@rompp_fmt_real"
            : (valoare.tip == TipLLVM::Text
                   ? "@rompp_fmt_text"
                   : "@rompp_fmt_int");
    const std::string adresaFormat = nouRegistru();
    emite(adresaFormat + " = getelementptr inbounds i8, i8* " +
          format + ", i64 0");
    const std::string registru = nouRegistru();
    const std::string tipArgument =
        valoare.tip == TipLLVM::Real
            ? "double"
            : (valoare.tip == TipLLVM::Text ? "i8*" : "i32");
    emite(registru + " = call i32 (i8*, ...) @printf(i8* " +
          adresaFormat + ", " + tipArgument + " " + argument + ")");
}

Valoare GeneratorIntern::genereazaTextLiteral(
    const std::string& valoare) {
    const std::string bytes = decodaTextLLVM(valoare);
    const std::string nume =
        "@rompp_str_" + std::to_string(contorSiruri_++);
    globals_ += nume + " = private unnamed_addr constant [" +
                std::to_string(bytes.size() + 1) + " x i8] c\"" +
                escapaTextLLVM(bytes) + "\"\n";
    const std::string registru = nouRegistru();
    emite(registru + " = getelementptr inbounds i8, i8* " + nume +
          ", i64 0");
    return Valoare{registru, TipLLVM::Text};
}

RezultatLLVM GeneratorIntern::genereaza(const Program& program) {
    if (!program.structuri.empty()) {
        eroare(program.structuri[0]->pozitie,
               "backendul LLVM nu suporta inca structuri sau clase");
        return RezultatLLVM{"", erori_};
    }
    if (!pregatesteFunctii(program)) {
        return RezultatLLVM{"", erori_};
    }
    globals_.clear();
    contorSiruri_ = 0;
    const std::string antet =
        "source_filename = \"rompp\"\n"
        "@rompp_fmt_int = private unnamed_addr constant "
        "[4 x i8] c\"%d\\0A\\00\"\n"
        "@rompp_fmt_real = private unnamed_addr constant "
        "[4 x i8] c\"%g\\0A\\00\"\n"
        "@rompp_fmt_text = private unnamed_addr constant "
        "[4 x i8] c\"%s\\0A\\00\"\n"
        "@rompp_fmt_citeste_int = private unnamed_addr constant "
        "[3 x i8] c\"%d\\00\"\n"
        "@rompp_fmt_citeste_real = private unnamed_addr constant "
        "[4 x i8] c\"%lf\\00\"\n"
        "declare i32 @printf(i8*, ...)\n"
        "declare i32 @scanf(i8*, ...)\n"
        "declare i8* @rompp_rt_text_concat(i8*, i8*)\n"
        "declare i8* @rompp_rt_text_from_int(i32)\n"
        "declare i8* @rompp_rt_text_from_real(double)\n"
        "declare i8* @rompp_rt_text_from_bool(i32)\n"
        "declare i32 @rompp_rt_text_to_int(i8*)\n"
        "declare double @rompp_rt_text_to_real(i8*)\n"
        "declare i32 @rompp_rt_text_compare(i8*, i8*)\n"
        "declare i8* @rompp_rt_text_read()\n\n";
    std::string corp;
    for (const auto& functie : program.functii) {
        corp += genereazaFunctie(*functie);
        if (!erori_.empty()) {
            return RezultatLLVM{"", erori_};
        }
    }
    corp += genereazaMain(program.instructiuni);
    if (!erori_.empty()) {
        return RezultatLLVM{"", erori_};
    }
    return RezultatLLVM{antet + globals_ + "\n" + corp, {}};
}

std::string GeneratorIntern::genereazaFunctie(
    const Functie& functie) {
    const Semnatura& semnatura = semnaturi_.at(functie.nume);
    pregatesteFunctie();
    tipReturnCurent_ = semnatura.retur;
    std::string antet =
        "define " + tipText(semnatura.retur) + " @rompp_fn_" +
        functie.nume + "(";
    for (std::size_t index = 0;
         index < functie.parametri.size();
         ++index) {
        if (index != 0) {
            antet += ", ";
        }
        antet += tipText(semnatura.parametri[index]) +
                 " %arg" + std::to_string(index);
    }
    antet += ") {\n";
    for (std::size_t index = 0;
         index < functie.parametri.size();
         ++index) {
        const TipLLVM tip = semnatura.parametri[index];
        const std::string adresa = alocaTemporar(tip);
        emite("store " + tipText(tip) + " %arg" +
              std::to_string(index) + ", " + tipText(tip) + "* " +
              adresa);
        scopuri_.back()[functie.parametri[index].nume] =
            Variabila{adresa, tip};
    }
    for (const auto& instructiune : functie.corp) {
        if (!erori_.empty()) {
            break;
        }
        genereazaInstructiune(*instructiune);
    }
    if (!curentTerminat_) {
        if (semnatura.retur == TipLLVM::Nimic) {
            emite("ret void");
        } else {
            emite("unreachable");
        }
    }
    return antet + allocas_ + instructiuni_ + "}\n\n";
}

std::string GeneratorIntern::genereazaMain(
    const std::vector<std::unique_ptr<Instructiune>>& instructiuni) {
    pregatesteFunctie();
    tipReturnCurent_ = TipLLVM::Intreg;
    for (const auto& instructiune : instructiuni) {
        if (!erori_.empty()) {
            break;
        }
        genereazaInstructiune(*instructiune);
    }
    if (!curentTerminat_) {
        emite("ret i32 0");
    }
    return "define i32 @main() {\n" + allocas_ + instructiuni_ + "}\n"; }

void GeneratorIntern::genereazaInstructiune(
    const Instructiune& instructiune) {
    if (const auto* declarare =
            dynamic_cast<const Declarare*>(&instructiune)) {
        TipLLVM tip;
        if (!tipScalar(declarare->tip, tip)) {
            eroare(declarare->pozitie,
                   "backendul LLVM suporta numai variabile intreg, "
                   "real, logic sau text");
            return;
        }
        Valoare valoare =
            genereazaExpresie(*declarare->valoare, declarare->pozitie);
        if (!converteste(valoare, tip, declarare->pozitie)) {
            return;
        }
        const std::string adresa = alocaTemporar(tip);
        emite("store " + tipText(tip) + " " + valoare.nume + ", " +
              tipText(tip) + "* " + adresa);
        scopuri_.back()[declarare->nume] = Variabila{adresa, tip};
        return;
    }
    if (const auto* atribuire =
            dynamic_cast<const Atribuire*>(&instructiune)) {
        const auto adresa = genereazaAdresa(
            *atribuire->destinatie, atribuire->pozitie);
        if (!adresa.has_value()) {
            return;
        }
        Valoare valoare =
            genereazaExpresie(*atribuire->valoare, atribuire->pozitie);
        if (!converteste(valoare, adresa->tip, atribuire->pozitie)) {
            return;
        }
        emite("store " + tipText(adresa->tip) + " " +
              valoare.nume + ", " + tipText(adresa->tip) + "* " +
              adresa->nume);
        return;
    }
    if (const auto* afisare =
            dynamic_cast<const Afisare*>(&instructiune)) {
        const Valoare valoare =
            genereazaExpresie(*afisare->expresie, afisare->pozitie);
        if (valoare.tip == TipLLVM::Nimic) {
            eroare(afisare->pozitie,
                   "nu se poate afisa o functie nimic");
            return;
        }
        if (estePointerLLVM(valoare.tip)) {
            eroare(afisare->pozitie,
                   "backendul LLVM nu suporta inca afisarea pointerilor");
            return;
        }
        emiteAfisare(valoare);
        return;
    }
    if (const auto* apel =
            dynamic_cast<const ApelFunctieInstr*>(&instructiune)) {
        genereazaExpresie(*apel->expresie, apel->pozitie);
        return;
    }
    if (const auto* returneaza =
            dynamic_cast<const Returneaza*>(&instructiune)) {
        Valoare valoare =
            genereazaExpresie(*returneaza->expresie,
                              returneaza->pozitie);
        if (!converteste(valoare, tipReturnCurent_,
                         returneaza->pozitie)) {
            return;
        }
        emite("ret " + tipText(tipReturnCurent_) + " " +
              valoare.nume);
        curentTerminat_ = true;
        return;
    }
    if (const auto* daca = dynamic_cast<const Daca*>(&instructiune)) {
        genereazaDaca(*daca);
        return;
    }
    if (const auto* catTimp =
            dynamic_cast<const CatTimp*>(&instructiune)) {
        genereazaCatTimp(*catTimp);
        return;
    }
    if (const auto* pentru =
            dynamic_cast<const Pentru*>(&instructiune)) {
        genereazaPentru(*pentru);
        return;
    }
    if (const auto* opreste =
            dynamic_cast<const Opreste*>(&instructiune)) {
        if (buclu_.empty()) {
            eroare(opreste->pozitie,
                   "opreste nu este in interiorul unei bucle");
            return;
        }
        emiteSalt(buclu_.back().opreste);
        return;
    }
    if (const auto* continua =
            dynamic_cast<const Continua*>(&instructiune)) {
        if (buclu_.empty()) {
            eroare(continua->pozitie,
                   "continua nu este in interiorul unei bucle");
            return;
        }
        emiteSalt(buclu_.back().continua);
        return;
    }
    if (const auto* citeste =
            dynamic_cast<const Citeste*>(&instructiune)) {
        const auto variabila = cautaVariabila(citeste->nume);
        if (!variabila.has_value()) {
            eroare(citeste->pozitie,
                   "variabila nu este declarata");
            return;
        }
        if (variabila->tip == TipLLVM::Text) {
            const std::string registru = nouRegistru();
            emite(registru + " = call i8* @rompp_rt_text_read()");
            emite("store i8* " + registru + ", " +
                  tipText(variabila->tip) + "* " + variabila->adresa);
            return;
        }
        if (variabila->tip == TipLLVM::Intreg ||
            variabila->tip == TipLLVM::Real) {
            const std::string format =
                variabila->tip == TipLLVM::Intreg
                    ? "@rompp_fmt_citeste_int"
                    : "@rompp_fmt_citeste_real";
            const std::string adresaFormat = nouRegistru();
            emite(adresaFormat +
                  " = getelementptr inbounds i8, i8* " + format +
                  ", i64 0");
            const std::string registru = nouRegistru();
            emite(registru + " = call i32 (i8*, ...) @scanf(i8* " +
                  adresaFormat + ", " + tipText(variabila->tip) +
                  "* " + variabila->adresa + ")");
            return;
        }
        eroare(citeste->pozitie,
               "backendul LLVM suporta citeste numai pentru intreg, "
               "real si text");
        return;
    }
    if (const auto* pentruFiecare =
            dynamic_cast<const PentruFiecare*>(&instructiune)) {
        eroare(pentruFiecare->pozitie,
               "backendul LLVM nu suporta inca bucla pentru fiecare");
        return;
    }
}

void GeneratorIntern::genereazaDaca(const Daca& daca) {
    const Valoare conditie =
        genereazaExpresie(*daca.conditie, daca.pozitie);
    const std::string etAtunci = nouaEticheta();
    const std::string etAltfel = nouaEticheta();
    const std::string etSfarsit = nouaEticheta();
    if (daca.areAltFel) {
        emite("br i1 " + conditie.nume + ", label %" + etAtunci +
              ", label %" + etAltfel);
    } else {
        emite("br i1 " + conditie.nume + ", label %" + etAtunci +
              ", label %" + etSfarsit);
    }
    emiteEticheta(etAtunci);
    intraInScop();
    for (const auto& instructiune : daca.atunci) {
        genereazaInstructiune(*instructiune);
    }
    iesiDinScop();
    if (!curentTerminat_) {
        emiteSalt(etSfarsit);
    }
    if (daca.areAltFel) {
        emiteEticheta(etAltfel);
        intraInScop();
        for (const auto& instructiune : daca.altfel) {
            genereazaInstructiune(*instructiune);
        }
        iesiDinScop();
        if (!curentTerminat_) {
            emiteSalt(etSfarsit);
        }
    }
    emiteEticheta(etSfarsit);
}

void GeneratorIntern::genereazaCatTimp(const CatTimp& catTimp) {
    const std::string etConditie = nouaEticheta();
    const std::string etCorp = nouaEticheta();
    const std::string etSfarsit = nouaEticheta();
    emiteSalt(etConditie);
    emiteEticheta(etConditie);
    const Valoare conditie =
        genereazaExpresie(*catTimp.conditie, catTimp.pozitie);
    emite("br i1 " + conditie.nume + ", label %" + etCorp +
          ", label %" + etSfarsit);
    emiteEticheta(etCorp);
    intraInScop();
    buclu_.push_back(Bucla{etConditie, etSfarsit});
    for (const auto& instructiune : catTimp.corp) {
        genereazaInstructiune(*instructiune);
    }
    buclu_.pop_back();
    iesiDinScop();
    if (!curentTerminat_) {
        emiteSalt(etConditie);
    }
    emiteEticheta(etSfarsit);
}

void GeneratorIntern::genereazaPentru(const Pentru& pentru) {
    intraInScop();
    genereazaInstructiune(*pentru.initializare);
    const std::string etConditie = nouaEticheta();
    const std::string etCorp = nouaEticheta();
    const std::string etPas = nouaEticheta();
    const std::string etSfarsit = nouaEticheta();
    emiteSalt(etConditie);
    emiteEticheta(etConditie);
    const Valoare conditie =
        genereazaExpresie(*pentru.conditie, pentru.pozitie);
    emite("br i1 " + conditie.nume + ", label %" + etCorp +
          ", label %" + etSfarsit);
    emiteEticheta(etCorp);
    intraInScop();
    buclu_.push_back(Bucla{etPas, etSfarsit});
    for (const auto& instructiune : pentru.corp) {
        genereazaInstructiune(*instructiune);
    }
    buclu_.pop_back();
    iesiDinScop();
    if (!curentTerminat_) {
        emiteSalt(etPas);
    }
    emiteEticheta(etPas);
    genereazaInstructiune(*pentru.pas);
    if (!curentTerminat_) {
        emiteSalt(etConditie);
    }
    emiteEticheta(etSfarsit);
    iesiDinScop();
}

Valoare GeneratorIntern::genereazaExpresie(
    const Expresie& expresie,
    const Pozitie& pozitie) {
    if (const auto* numar =
            dynamic_cast<const ExpresieNumar*>(&expresie)) {
        return Valoare{
            std::to_string(numar->valoare), TipLLVM::Intreg};
    }
    if (const auto* real =
            dynamic_cast<const ExpresieNumarReal*>(&expresie)) {
        return Valoare{
            formateazaRealLLVM(real->valoare), TipLLVM::Real};
    }
    if (const auto* text =
            dynamic_cast<const ExpresieText*>(&expresie)) {
        return genereazaTextLiteral(text->valoare);
    }
    if (const auto* logic =
            dynamic_cast<const ExpresieLogic*>(&expresie)) {
        return Valoare{
            logic->valoare ? "true" : "false", TipLLVM::Logic};
    }
    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        const auto gasita = cautaVariabila(variabila->nume);
        if (!gasita.has_value()) {
            eroare(variabila->pozitie,
                   "variabila nu este declarata");
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru + " = load " + tipText(gasita->tip) + ", " +
              tipText(gasita->tip) + "* " + gasita->adresa);
        return Valoare{registru, gasita->tip};
    }
    if (const auto* adresa =
            dynamic_cast<const ExpresieAdresa*>(&expresie)) {
        const auto adresaRezultat =
            genereazaAdresa(*adresa->expresie, pozitie);
        if (!adresaRezultat.has_value()) {
            return Valoare{};
        }
        if (estePointerLLVM(adresaRezultat->tip)) {
            eroare(pozitie,
                   "adresa unui pointer nu este suportata");
            return Valoare{};
        }
        return Valoare{
            adresaRezultat->nume,
            tipPointer(adresaRezultat->tip)};
    }
    if (const auto* dereferentiere =
            dynamic_cast<const ExpresieDereferentiere*>(&expresie)) {
        const Valoare pointer =
            genereazaExpresie(*dereferentiere->expresie, pozitie);
        if (!estePointerLLVM(pointer.tip)) {
            eroare(pozitie,
                   "dereferentierea necesita un pointer");
            return Valoare{};
        }
        const TipLLVM tip = tipPointeaza(pointer.tip);
        const std::string registru = nouRegistru();
        emite(registru + " = load " + tipText(tip) + ", " +
              tipText(pointer.tip) + " " + pointer.nume);
        return Valoare{registru, tip};
    }
    if (const auto* indexare =
            dynamic_cast<const ExpresieIndexare*>(&expresie)) {
        const auto adresaRezultat =
            genereazaAdresa(*indexare, pozitie);
        if (!adresaRezultat.has_value()) {
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru + " = load " + tipText(adresaRezultat->tip) +
              ", " + tipText(adresaRezultat->tip) + "* " +
              adresaRezultat->nume);
        return Valoare{registru, adresaRezultat->tip};
    }
    if (const auto* binara =
            dynamic_cast<const ExpresieBinara*>(&expresie)) {
        Valoare stanga =
            genereazaExpresie(*binara->stanga, pozitie);
        Valoare dreapta =
            genereazaExpresie(*binara->dreapta, pozitie);
        return genereazaBinara(
            *binara, std::move(stanga), std::move(dreapta), pozitie);
    }
    if (const auto* comparatie =
            dynamic_cast<const ExpresieComparatie*>(&expresie)) {
        Valoare stanga =
            genereazaExpresie(*comparatie->stanga, pozitie);
        Valoare dreapta =
            genereazaExpresie(*comparatie->dreapta, pozitie);
        return genereazaComparatie(
            *comparatie, std::move(stanga), std::move(dreapta), pozitie);
    }
    if (const auto* logica =
            dynamic_cast<const ExpresieLogica*>(&expresie)) {
        return genereazaLogica(*logica, pozitie);
    }
    if (const auto* negare =
            dynamic_cast<const ExpresieNegare*>(&expresie)) {
        const Valoare valoare =
            genereazaExpresie(*negare->expresie, pozitie);
        const std::string registru = nouRegistru();
        emite(registru + " = xor i1 " + valoare.nume + ", true");
        return Valoare{registru, TipLLVM::Logic};
    }
    if (const auto* minus =
            dynamic_cast<const ExpresieMinus*>(&expresie)) {
        const Valoare valoare =
            genereazaExpresie(*minus->expresie, pozitie);
        const std::string registru = nouRegistru();
        if (valoare.tip == TipLLVM::Intreg) {
            emite(registru + " = sub i32 0, " + valoare.nume);
            return Valoare{registru, TipLLVM::Intreg};
        }
        if (valoare.tip == TipLLVM::Real) {
            emite(registru + " = fneg double " + valoare.nume);
            return Valoare{registru, TipLLVM::Real};
        }
        eroare(pozitie, "minusul unar necesita o valoare numerica");
        return Valoare{};
    }
    if (const auto* conversie =
            dynamic_cast<const ExpresieConversie*>(&expresie)) {
        Valoare valoare =
            genereazaExpresie(*conversie->valoare, pozitie);
        return genereazaConversie(*conversie, std::move(valoare), pozitie);
    }
    if (const auto* apel =
            dynamic_cast<const ExpresieApelFunctie*>(&expresie)) {
        return genereazaApel(*apel, pozitie);
    }
    eroare(pozitie,
           "backendul LLVM nu suporta inca aceasta expresie");
    return Valoare{};
}

Valoare GeneratorIntern::genereazaConversie(
    const ExpresieConversie& conversie,
    Valoare valoare,
    const Pozitie& pozitie) {
    if (conversie.tinta == TipData::Intreg) {
        if (valoare.tip == TipLLVM::Intreg) {
            return valoare;
        }
        if (valoare.tip == TipLLVM::Logic) {
            const std::string registru = nouRegistru();
            emite(registru + " = zext i1 " + valoare.nume + " to i32");
            return Valoare{registru, TipLLVM::Intreg};
        }
        if (valoare.tip == TipLLVM::Real) {
            const std::string registru = nouRegistru();
            emite(registru + " = fptosi double " + valoare.nume +
                  " to i32");
            return Valoare{registru, TipLLVM::Intreg};
        }
        if (valoare.tip == TipLLVM::Text) {
            const std::string registru = nouRegistru();
            emite(registru + " = call i32 @rompp_rt_text_to_int(i8* " +
                  valoare.nume + ")");
            return Valoare{registru, TipLLVM::Intreg};
        }
        eroare(pozitie, "conversia nu este suportata");
        return Valoare{};
    }
    if (conversie.tinta == TipData::Real) {
        if (valoare.tip == TipLLVM::Real) {
            return valoare;
        }
        if (valoare.tip == TipLLVM::Intreg) {
            const std::string registru = nouRegistru();
            emite(registru + " = sitofp i32 " + valoare.nume +
                  " to double");
            return Valoare{registru, TipLLVM::Real};
        }
        if (valoare.tip == TipLLVM::Logic) {
            const std::string registru = nouRegistru();
            emite(registru + " = select i1 " + valoare.nume +
                  ", double 1.0, double 0.0");
            return Valoare{registru, TipLLVM::Real};
        }
        if (valoare.tip == TipLLVM::Text) {
            const std::string registru = nouRegistru();
            emite(registru +
                  " = call double @rompp_rt_text_to_real(i8* " +
                  valoare.nume + ")");
            return Valoare{registru, TipLLVM::Real};
        }
        eroare(pozitie, "conversia nu este suportata");
        return Valoare{};
    }
    if (conversie.tinta == TipData::Text) {
        if (valoare.tip == TipLLVM::Text) {
            return valoare;
        }
        if (valoare.tip == TipLLVM::Intreg) {
            const std::string registru = nouRegistru();
            emite(registru +
                  " = call i8* @rompp_rt_text_from_int(i32 " +
                  valoare.nume + ")");
            return Valoare{registru, TipLLVM::Text};
        }
        if (valoare.tip == TipLLVM::Logic) {
            const std::string logicInt = nouRegistru();
            emite(logicInt + " = zext i1 " + valoare.nume + " to i32");
            const std::string registru = nouRegistru();
            emite(registru +
                  " = call i8* @rompp_rt_text_from_bool(i32 " +
                  logicInt + ")");
            return Valoare{registru, TipLLVM::Text};
        }
        if (valoare.tip == TipLLVM::Real) {
            const std::string registru = nouRegistru();
            emite(registru +
                  " = call i8* @rompp_rt_text_from_real(double " +
                  valoare.nume + ")");
            return Valoare{registru, TipLLVM::Text};
        }
        eroare(pozitie, "conversia nu este suportata");
        return Valoare{};
    }
    eroare(pozitie, "conversia nu este suportata");
    return Valoare{};
}

Valoare GeneratorIntern::genereazaBinara(
    const ExpresieBinara& binara,
    Valoare stanga,
    Valoare dreapta,
    const Pozitie& pozitie) {
    if (stanga.tip == TipLLVM::Text || dreapta.tip == TipLLVM::Text) {
        if (stanga.tip != TipLLVM::Text ||
            dreapta.tip != TipLLVM::Text ||
            binara.operatie != '+') {
            eroare(pozitie,
                   "operatiile cu text necesita doua texte si '+'");
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru +
              " = call i8* @rompp_rt_text_concat(i8* " +
              stanga.nume + ", i8* " + dreapta.nume + ")");
        return Valoare{registru, TipLLVM::Text};
    }
    if (stanga.tip == TipLLVM::Real || dreapta.tip == TipLLVM::Real) {
        if (!converteste(stanga, TipLLVM::Real, pozitie) ||
            !converteste(dreapta, TipLLVM::Real, pozitie)) {
            return Valoare{};
        }
        std::string operatie;
        if (binara.operatie == '+') {
            operatie = "fadd";
        } else if (binara.operatie == '-') {
            operatie = "fsub";
        } else if (binara.operatie == '*') {
            operatie = "fmul";
        } else if (binara.operatie == '/') {
            operatie = "fdiv";
        } else {
            eroare(pozitie,
                   "operatorul nu este suportat pentru valori reale");
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru + " = " + operatie + " double " + stanga.nume +
              ", " + dreapta.nume);
        return Valoare{registru, TipLLVM::Real};
    }
    if (stanga.tip != TipLLVM::Intreg || dreapta.tip != TipLLVM::Intreg) {
        eroare(pozitie,
               "operatiile numerice necesita valori numerice");
        return Valoare{};
    }
    std::string operatie;
    if (binara.operatie == '+') {
        operatie = "add";
    } else if (binara.operatie == '-') {
        operatie = "sub";
    } else if (binara.operatie == '*') {
        operatie = "mul";
    } else if (binara.operatie == '/') {
        operatie = "sdiv";
    } else if (binara.operatie == '%') {
        operatie = "srem";
    } else {
        eroare(pozitie, "operatorul binar nu este suportat");
        return Valoare{};
    }
    const std::string registru = nouRegistru();
    emite(registru + " = " + operatie + " i32 " + stanga.nume + ", " +
          dreapta.nume);
    return Valoare{registru, TipLLVM::Intreg};
}

Valoare GeneratorIntern::genereazaComparatie(
    const ExpresieComparatie& comparatie,
    Valoare stanga,
    Valoare dreapta,
    const Pozitie& pozitie) {
    if (estePointerLLVM(stanga.tip) || estePointerLLVM(dreapta.tip)) {
        if (!estePointerLLVM(stanga.tip) ||
            !estePointerLLVM(dreapta.tip) ||
            stanga.tip != dreapta.tip) {
            eroare(pozitie,
                   "comparatia pointerilor necesita pointeri de "
                   "acelasi tip");
            return Valoare{};
        }
        std::string operatie;
        if (comparatie.operatie == "==") {
            operatie = "eq";
        } else if (comparatie.operatie == "!=") {
            operatie = "ne";
        } else {
            eroare(pozitie,
                   "comparatia pointerilor suporta numai == si !=");
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru + " = icmp " + operatie + " " +
              tipText(stanga.tip) + " " + stanga.nume + ", " +
              dreapta.nume);
        return Valoare{registru, TipLLVM::Logic};
    }
    if (stanga.tip == TipLLVM::Text || dreapta.tip == TipLLVM::Text) {
        if (stanga.tip != TipLLVM::Text ||
            dreapta.tip != TipLLVM::Text) {
            eroare(pozitie,
                   "comparatia cu text necesita doua texte");
            return Valoare{};
        }
        std::string operatie;
        if (comparatie.operatie == "==") {
            operatie = "eq";
        } else if (comparatie.operatie == "!=") {
            operatie = "ne";
        } else if (comparatie.operatie == "<") {
            operatie = "slt";
        } else if (comparatie.operatie == "<=") {
            operatie = "sle";
        } else if (comparatie.operatie == ">") {
            operatie = "sgt";
        } else if (comparatie.operatie == ">=") {
            operatie = "sge";
        } else {
            eroare(pozitie,
                   "operatorul de comparatie nu este suportat");
            return Valoare{};
        }
        const std::string comparatieInt = nouRegistru();
        emite(comparatieInt +
              " = call i32 @rompp_rt_text_compare(i8* " +
              stanga.nume + ", i8* " + dreapta.nume + ")");
        const std::string registru = nouRegistru();
        emite(registru + " = icmp " + operatie + " i32 " +
              comparatieInt + ", 0");
        return Valoare{registru, TipLLVM::Logic};
    }
    if (stanga.tip == TipLLVM::Logic && dreapta.tip == TipLLVM::Logic) {
        std::string operatie;
        if (comparatie.operatie == "==") {
            operatie = "eq";
        } else if (comparatie.operatie == "!=") {
            operatie = "ne";
        } else {
            eroare(pozitie,
                   "comparatia logic este suportata numai cu == si !=");
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru + " = icmp " + operatie + " i1 " +
              stanga.nume + ", " + dreapta.nume);
        return Valoare{registru, TipLLVM::Logic};
    }
    if (stanga.tip == TipLLVM::Real || dreapta.tip == TipLLVM::Real) {
        if (!converteste(stanga, TipLLVM::Real, pozitie) ||
            !converteste(dreapta, TipLLVM::Real, pozitie)) {
            return Valoare{};
        }
        std::string operatie;
        if (comparatie.operatie == "==") {
            operatie = "oeq";
        } else if (comparatie.operatie == "!=") {
            operatie = "une";
        } else if (comparatie.operatie == "<") {
            operatie = "olt";
        } else if (comparatie.operatie == "<=") {
            operatie = "ole";
        } else if (comparatie.operatie == ">") {
            operatie = "ogt";
        } else if (comparatie.operatie == ">=") {
            operatie = "oge";
        } else {
            eroare(pozitie, "operatorul de comparatie nu este suportat");
            return Valoare{};
        }
        const std::string registru = nouRegistru();
        emite(registru + " = fcmp " + operatie + " double " +
              stanga.nume + ", " + dreapta.nume);
        return Valoare{registru, TipLLVM::Logic};
    }
    if (stanga.tip != TipLLVM::Intreg || dreapta.tip != TipLLVM::Intreg) {
        eroare(pozitie,
               "comparatiile necesita valori numerice sau logice");
        return Valoare{};
    }
    std::string operatie;
    if (comparatie.operatie == "==") {
        operatie = "eq";
    } else if (comparatie.operatie == "!=") {
        operatie = "ne";
    } else if (comparatie.operatie == "<") {
        operatie = "slt";
    } else if (comparatie.operatie == "<=") {
        operatie = "sle";
    } else if (comparatie.operatie == ">") {
        operatie = "sgt";
    } else if (comparatie.operatie == ">=") {
        operatie = "sge";
    } else {
        eroare(pozitie, "operatorul de comparatie nu este suportat");
        return Valoare{};
    }
    const std::string registru = nouRegistru();
    emite(registru + " = icmp " + operatie + " i32 " +
          stanga.nume + ", " + dreapta.nume);
    return Valoare{registru, TipLLVM::Logic};
}

Valoare GeneratorIntern::genereazaLogica(
    const ExpresieLogica& logica,
    const Pozitie& pozitie) {
    const Valoare stanga =
        genereazaExpresie(*logica.stanga, pozitie);
    const std::string adresa = alocaTemporar(TipLLVM::Logic);
    emite("store i1 " + stanga.nume + ", i1* " + adresa);
    const std::string etDreapta = nouaEticheta();
    const std::string etSfarsit = nouaEticheta();
    if (logica.operatie == "si") {
        emite("br i1 " + stanga.nume + ", label %" + etDreapta +
              ", label %" + etSfarsit);
    } else {
        emite("br i1 " + stanga.nume + ", label %" + etSfarsit +
              ", label %" + etDreapta);
    }
    emiteEticheta(etDreapta);
    const Valoare dreapta =
        genereazaExpresie(*logica.dreapta, pozitie);
    emite("store i1 " + dreapta.nume + ", i1* " + adresa);
    emiteSalt(etSfarsit);
    emiteEticheta(etSfarsit);
    const std::string registru = nouRegistru();
    emite(registru + " = load i1, i1* " + adresa);
    return Valoare{registru, TipLLVM::Logic};
}

std::optional<Adresa> GeneratorIntern::genereazaAdresa(
    const Expresie& expresie,
    const Pozitie& pozitie) {
    if (const auto* variabila =
            dynamic_cast<const ExpresieVariabila*>(&expresie)) {
        const auto gasita = cautaVariabila(variabila->nume);
        if (!gasita.has_value()) {
            eroare(variabila->pozitie,
                   "variabila nu este declarata");
            return std::nullopt;
        }
        return Adresa{gasita->adresa, gasita->tip};
    }
    if (const auto* dereferentiere =
            dynamic_cast<const ExpresieDereferentiere*>(&expresie)) {
        const Valoare pointer =
            genereazaExpresie(*dereferentiere->expresie, pozitie);
        if (!estePointerLLVM(pointer.tip)) {
            eroare(pozitie,
                   "dereferentierea necesita un pointer");
            return std::nullopt;
        }
        return Adresa{pointer.nume, tipPointeaza(pointer.tip)};
    }
    if (const auto* indexare =
            dynamic_cast<const ExpresieIndexare*>(&expresie)) {
        const Valoare baza =
            genereazaExpresie(*indexare->baza, pozitie);
        if (!estePointerLLVM(baza.tip)) {
            eroare(pozitie,
                   "indexarea LLVM suporta numai pointeri scalari");
            return std::nullopt;
        }
        const Valoare index =
            genereazaExpresie(*indexare->index, pozitie);
        if (index.tip != TipLLVM::Intreg) {
            eroare(pozitie,
                   "indexul in backendul LLVM trebuie sa fie intreg");
            return std::nullopt;
        }
        const TipLLVM element = tipPointeaza(baza.tip);
        const std::string registru = nouRegistru();
        emite(registru + " = getelementptr " + tipText(element) +
              ", " + tipText(baza.tip) + " " + baza.nume +
              ", i32 " + index.nume);
        return Adresa{registru, element};
    }
    eroare(pozitie, "expresia nu are o adresa suportata");
    return std::nullopt;
}

Valoare GeneratorIntern::genereazaApel(
    const ExpresieApelFunctie& apel,
    const Pozitie& pozitie) {
    const auto gasita = semnaturi_.find(apel.nume);
    if (gasita == semnaturi_.end()) {
        eroare(pozitie, "functia nu este declarata");
        return Valoare{};
    }
    const Semnatura& semnatura = gasita->second;
    if (apel.argumente.size() != semnatura.parametri.size()) {
        eroare(pozitie,
               "numarul de argumente nu este suportat");
        return Valoare{};
    }
    std::string argumente;
    for (std::size_t index = 0;
         index < apel.argumente.size();
         ++index) {
        Valoare argument =
            genereazaExpresie(*apel.argumente[index], pozitie);
        if (!converteste(
                argument, semnatura.parametri[index], pozitie)) {
            return Valoare{};
        }
        if (index != 0) {
            argumente += ", ";
        }
        argumente += tipText(semnatura.parametri[index]) + " " +
                     argument.nume;
    }
    if (semnatura.retur == TipLLVM::Nimic) {
        emite("call void @rompp_fn_" + apel.nume + "(" +
              argumente + ")");
        return Valoare{"", TipLLVM::Nimic};
    }
    const std::string registru = nouRegistru();
    emite(registru + " = call " + tipText(semnatura.retur) +
          " @rompp_fn_" + apel.nume + "(" + argumente + ")");
    return Valoare{registru, semnatura.retur};
}

} // namespace

RezultatLLVM GeneratorCodLLVM::genereaza(
    const Program& program) const {
    GeneratorIntern generator;
    return generator.genereaza(program);
}

std::string sursaRuntimeLLVM() {
    return R"ROMPP_RUNTIME(
#include <iostream>
#include <locale>
#include <memory>
#include <sstream>
#include <string>
#include <vector>

namespace {

std::vector<std::unique_ptr<std::string>>& stocare() {
    static std::vector<std::unique_ptr<std::string>> valori;
    return valori;
}

const char* copiaza(const std::string& text) {
    stocare().push_back(std::make_unique<std::string>(text));
    return stocare().back()->c_str();
}

} // namespace

extern "C" {

const char* rompp_rt_text_concat(const char* stanga, const char* dreapta) {
    std::string rezultat = stanga;
    rezultat += dreapta;
    return copiaza(rezultat);
}

const char* rompp_rt_text_from_int(int valoare) {
    return copiaza(std::to_string(valoare));
}

const char* rompp_rt_text_from_real(double valoare) {
    std::ostringstream flux;
    flux.imbue(std::locale::classic());
    flux << valoare;
    return copiaza(flux.str());
}

const char* rompp_rt_text_from_bool(int valoare) {
    return copiaza(valoare != 0 ? "adevarat" : "fals");
}

int rompp_rt_text_to_int(const char* text) {
    return std::stoi(text);
}

double rompp_rt_text_to_real(const char* text) {
    return std::stod(text);
}

int rompp_rt_text_compare(const char* stanga, const char* dreapta) {
    return std::string(stanga).compare(dreapta);
}

const char* rompp_rt_text_read() {
    std::string linie;
    std::getline(std::cin >> std::ws, linie);
    return copiaza(linie);
}

} // extern "C"

)ROMPP_RUNTIME";
}






