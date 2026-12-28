#pragma once

#include "ast.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

struct EroareSemantica {
    std::string mesaj;
    std::size_t linie;
    std::size_t coloana;
};

enum : unsigned {
    CERINTA_NUMAR = 1u << 0,
    CERINTA_NUMAR_SAU_TEXT = 1u << 1,
    CERINTA_INTREG = 1u << 2,
    CERINTA_ORDONABIL = 1u << 3,
    CERINTA_EGALITATE = 1u << 4,
    CERINTA_LOGIC = 1u << 5,
    CERINTA_INDEXABIL = 1u << 6,
    CERINTA_TEXT = 1u << 7,
};

struct CerintaSablon {
    unsigned masti = 0;
    std::vector<std::string> campuri;
    std::vector<std::string> metode;
};

struct SemnaturaFunctie {
    TipValoare tipReturn;
    std::vector<TipValoare> parametri;
    std::vector<std::string> sabloane;
    std::unordered_map<std::string, CerintaSablon> cerinte;
};

struct InfoStructura {
    std::string baza;
    std::vector<std::string> sabloane;
    std::unordered_map<std::string, TipValoare> campuri;
    std::vector<std::string> ordineaCampurilor;
    std::unordered_map<std::string, SemnaturaFunctie> metode;
    std::unordered_map<std::string, CerintaSablon> cerinte;
};

struct CerintaFunctieInAsteptare {
    std::string eticheta;
    const SemnaturaFunctie* semnatura = nullptr;
    std::unordered_map<std::string, TipValoare> substitutie;
    Pozitie pozitie;
};

struct CerintaClasaInAsteptare {
    std::string eticheta;
    const InfoStructura* info = nullptr;
    std::vector<TipValoare> argumente;
    Pozitie pozitie;
};

class VerificatorSemantic {
public:
    std::vector<EroareSemantica> verifica(const Program& program);

private:
    void verificaInstructiune(const Instructiune& instructiune);
    TipValoare verificaExpresie(
        const Expresie& expresie,
        const Pozitie& pozitie);
    void verificaFunctie(const Functie& functie);
    void verificaMetoda(
        const Structura& structura,
        const Functie& metoda);
    void verificaMosteniri(const Program& program);
    TipValoare verificaMetodaTablou(
        const TipValoare& baza,
        const ExpresieApelMetoda& apel);
    void verificaArgumente(
        const std::string& eticheta,
        const SemnaturaFunctie& semnatura,
        const std::vector<std::unique_ptr<Expresie>>& argumente,
        const Pozitie& pozitie);
    TipValoare verificaApelGeneric(
        const std::string& eticheta,
        const SemnaturaFunctie& semnatura,
        const ExpresieApelFunctie& apel);
    bool esteNumeSablon(const std::string& nume) const;
    bool esteTipSablon(const TipValoare& tip) const;
    void inregistreazaCerinta(
        const TipValoare& operand,
        unsigned masca);
    void inregistreazaOperatieBinara(
        char operatie,
        const TipValoare& stanga,
        const TipValoare& dreapta);
    void inregistreazaComparatie(
        const TipValoare& operand,
        const TipValoare& celalalt,
        bool egalitate);
    void valideazaCerinteInAsteptare();
    void inregistreazaMembru(
        const TipValoare& operand,
        const std::string& nume,
        bool metoda);
    void aplicaCerinte(
        const std::string& eticheta,
        const std::string& parametru,
        const CerintaSablon& cerinta,
        const TipValoare& tip,
        const Pozitie& pozitie);
    std::string motivCerinta(
        const TipValoare& tip,
        const CerintaSablon& cerinta) const;
    void verificaNumeSabloane(
        const std::vector<std::string>& nume,
        const Pozitie& pozitie);
    void verificaTipStructura(
        const TipValoare& tip,
        const Pozitie& pozitie);
    TipValoare substituieSabloane(
        const TipValoare& tip,
        const std::unordered_map<std::string, TipValoare>& substitutie) const;
    void deduceSablon(
        const TipValoare& parametru,
        const TipValoare& argument,
        const std::vector<std::string>& sabloane,
        std::unordered_map<std::string, TipValoare>& substitutie) const;
    bool contineNumeSablon(
        const TipValoare& tip,
        const std::vector<std::string>& nume) const;
    std::unordered_map<std::string, TipValoare> substitutieClasa(
        const InfoStructura& info,
        const TipValoare& tip) const;
    bool esteNumar(const TipValoare& tip) const;
    const SemnaturaFunctie* cautaMetoda(
        const std::string& clasa,
        const std::string& nume) const;
    std::optional<TipValoare> cautaCamp(
        const std::string& clasa,
        const std::string& nume) const;
    std::vector<std::pair<std::string, TipValoare>> campuriEffective(
        const std::string& clasa) const;
    bool esteDerivatDin(
        const std::string& derivat,
        const std::string& baza) const;
    std::string numarArgumente(std::size_t numar) const;
    std::string sugestie(
        const std::string& nume,
        const std::vector<std::string>& candidati) const;
    std::vector<std::string> numeVariabile() const;
    std::vector<std::string> numeFunctii() const;
    std::vector<std::string> numeStructuri() const;
    std::vector<std::string> numeMembri(
        const std::string& clasa,
        bool doarMetode) const;
    bool returneazaPeToateCaile(
        const std::vector<std::unique_ptr<Instructiune>>& instructiuni) const;
    bool returneazaPeToateCaile(const Instructiune& instructiune) const;
    bool esteLValue(const Expresie& expresie) const;
    void verificaInitializareStructura(
        const TipValoare& tip,
        const ExpresieLista& lista,
        const Pozitie& pozitie);
    bool declara(const std::string& nume, const TipValoare& tip);
    std::optional<TipValoare> tipVariabila(
        const std::string& nume) const;
    bool suntCompatibile(
        const TipValoare& asteptat,
        const TipValoare& primit) const;
    TipValoare tipPromovat(
        const TipValoare& stanga,
        const TipValoare& dreapta) const;
    std::string numeTip(const TipValoare& tip) const;
    void intraInBloc();
    void iesiDinBloc();
    void adaugaEroare(
        const std::string& mesaj,
        const Pozitie& pozitie);

    std::vector<std::unordered_map<std::string, TipValoare>> scopuri_;
    std::unordered_map<std::string, SemnaturaFunctie> functii_;
    std::unordered_map<std::string, InfoStructura> structuri_;
    std::optional<TipValoare> tipReturn_;
    const Structura* clasaCurenta_ = nullptr;
    std::vector<std::string> sabloaneCurente_;
    std::unordered_map<std::string, CerintaSablon>* cerinteCurente_ =
        nullptr;
    std::vector<CerintaFunctieInAsteptare>
        cerinteFunctiiInAsteptare_;
    std::vector<CerintaClasaInAsteptare>
        cerinteClaseInAsteptare_;
    std::vector<EroareSemantica> erori_;
};
