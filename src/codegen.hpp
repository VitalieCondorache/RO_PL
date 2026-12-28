#pragma once

#include "ast.hpp"

#include <cstddef>
#include <string>
#include <vector>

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
    void genereazaMetoda(
        const Structura& structura,
        const Functie& metoda,
        std::string& cod) const;
    void genereazaSemnatura(
        const Functie& functie,
        std::string& cod) const;
    void genereazaParametri(
        const Functie& functie,
        std::string& cod) const;
    std::string numeTipCpp(TipData tip) const;
    std::string numeTipDeclarare(const TipValoare& tip) const;
    std::string antetSablon(
        const std::vector<std::string>& nume) const;
    std::string numeClasa(const Structura& structura) const;
    std::vector<const Structura*> ordoneazaStructuri(
        const Program& program) const;
    bool depindeDe(
        const Structura& structura,
        const std::string& nume) const;
    bool tipFolosesteStructura(
        const TipValoare& tip,
        const std::string& nume) const;
    void genereazaConditie(
        const Expresie& expresie,
        std::string& cod) const;
    void genereazaMetodaTablou(
        const ExpresieApelMetoda& apel,
        std::string& cod) const;
};
