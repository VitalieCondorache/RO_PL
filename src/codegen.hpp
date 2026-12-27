#pragma once

#include "ast.hpp"

#include <cstddef>
#include <string>

class GeneratorCod {
public:
    std::string genereaza(const Program& program) const;

private:
    void genereazaInstructiune(
        const Instructiune& instructiune,
        std::string& cod,
        std::size_t nivelIndentare) const;
    void genereazaExpresie(
        const Expresie& expresie,
        std::string& cod) const;
    void genereazaFunctie(
        const Functie& functie,
        std::string& cod) const;
    void genereazaSemnatura(
        const Functie& functie,
        std::string& cod) const;
    std::string numeTipCpp(TipData tip) const;
    std::string numeTipDeclarare(
        TipData tip,
        bool esteTablou,
        bool estePointer,
        const std::string& tipStructura) const;
    void genereazaConditie(
        const Expresie& expresie,
        std::string& cod) const;
};
