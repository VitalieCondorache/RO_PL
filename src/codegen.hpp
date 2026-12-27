#pragma once

#include "ast.hpp"

#include <string>

class GeneratorCod {
public:
    std::string genereaza(const Program& program) const;

private:
    void genereazaInstructiune(
        const Instructiune& instructiune,
        std::string& cod) const;
    void genereazaExpresie(
        const Expresie& expresie,
        std::string& cod) const;
};
