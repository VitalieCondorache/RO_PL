#pragma once

#include "ast.hpp"

#include <cstddef>
#include <optional>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include <utility>
#include <vector>

struct EroareSemantica {
    std::string mesaj;
    std::size_t linie;
    std::size_t coloana;
};

struct SemnaturaFunctie {
    TipData tipReturn;
    std::vector<TipData> parametri;
};

class VerificatorSemantic {
public:
    std::vector<EroareSemantica> verifica(const Program& program);

private:
    void verificaInstructiune(const Instructiune& instructiune);
    TipData verificaExpresie(
        const Expresie& expresie,
        const Pozitie& pozitie);
    void verificaFunctie(const Functie& functie);
    bool declara(const std::string& nume, TipData tip);
    std::optional<TipData> tipVariabila(
        const std::string& nume) const;
    bool suntCompatibile(TipData asteptat, TipData primit) const;
    TipData tipPromovat(TipData stanga, TipData dreapta) const;
    std::string numeTip(TipData tip) const;
    void intraInBloc();
    void iesiDinBloc();
    void adaugaEroare(
        const std::string& mesaj,
        const Pozitie& pozitie);

    std::vector<std::unordered_map<std::string, TipData>> scopuri_;
    std::unordered_map<std::string, SemnaturaFunctie> functii_;
    std::optional<TipData> tipReturn_;
    std::vector<EroareSemantica> erori_;
};
