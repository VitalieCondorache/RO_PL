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

struct SemnaturaFunctie {
    TipValoare tipReturn;
    std::vector<TipValoare> parametri;
};

struct InfoStructura {
    std::unordered_map<std::string, TipValoare> campuri;
    std::vector<std::string> ordineaCampurilor;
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
    std::vector<EroareSemantica> erori_;
};
