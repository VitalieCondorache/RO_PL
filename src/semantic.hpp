#pragma once

#include "ast.hpp"

#include <cstddef>
#include <string>
#include <unordered_set>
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
    void adaugaEroare(
        const std::string& mesaj,
        const Pozitie& pozitie);

    std::unordered_set<std::string> variabile_;
    std::vector<EroareSemantica> erori_;
};
