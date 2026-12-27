#pragma once

#include "ast.hpp"

#include <cstddef>
#include <string>
#include <unordered_set>
#include <unordered_map>
#include <vector>

struct EroareSemantica {
    std::string mesaj;
    std::size_t linie;
    std::size_t coloana;
};

class VerificatorSemantic {
public:
    std::vector<EroareSemantica> verifica(const Program& program);

private:
    void verificaInstructiune(const Instructiune& instructiune);
    void verificaExpresie(const Expresie& expresie);
    void verificaFunctie(const Functie& functie);
    bool declara(const std::string& nume);
    bool esteDeclarata(const std::string& nume) const;
    void intraInBloc();
    void iesiDinBloc();
    void adaugaEroare(
        const std::string& mesaj,
        const Pozitie& pozitie);

    std::vector<std::unordered_set<std::string>> scopuri_;
    std::unordered_map<std::string, std::size_t> functii_;
    std::vector<EroareSemantica> erori_;
};
