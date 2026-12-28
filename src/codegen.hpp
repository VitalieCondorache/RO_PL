#pragma once

#include "ast.hpp"

#include <cstddef>
#include <string>
#include <vector>

struct OrigineLinie {
    std::string fisier;
    std::size_t linie;
};

class GeneratorCod {
public:
    std::string genereaza(
        const Program& program,
        const std::vector<OrigineLinie>& origini = {}) const;

private:
    void genereazaInstructiune(
        const Instructiune& instructiune,
        std::string& cod,
        std::size_t nivelIndentare,
        const std::vector<OrigineLinie>& origini) const;
    void genereazaInstructiuneInHeader(
        const Instructiune& instructiune,
        std::string& cod) const;
    void genereazaExpresie(
        const Expresie& expresie,
        std::string& cod) const;
    void genereazaFunctie(
        const Functie& functie,
        std::string& cod,
        const std::vector<OrigineLinie>& origini) const;
    void genereazaMetoda(
        const Structura& structura,
        const Functie& metoda,
        std::string& cod,
        const std::vector<OrigineLinie>& origini) const;
    void genereazaSemnatura(
        const Functie& functie,
        std::string& cod) const;
    void genereazaParametri(
        const Functie& functie,
        std::string& cod) const;
    void emiteOrigine(
        std::string& cod,
        const Pozitie& pozitie,
        const std::vector<OrigineLinie>& origini) const;
    std::string escapaFisier(const std::string& fisier) const;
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
    void genereazaConversie(
        const ExpresieConversie& conversie,
        std::string& cod) const;
};
