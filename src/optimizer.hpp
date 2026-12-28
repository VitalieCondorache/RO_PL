#pragma once

#include "ast.hpp"

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

struct ConstantaLocala {
    TipData tip = TipData::Intreg;
    int intreg = 0;
    double real = 0.0;
    std::string text;
    std::string textReal;
    bool logic = false;
};

class OptimizatorAST {
public:
    void optimizeaza(Program& program) const;

private:
    using HartaConstante =
        std::unordered_map<std::string, ConstantaLocala>;

    void optimizeazaLista(
        std::vector<std::unique_ptr<Instructiune>>& instructiuni) const;
    void optimizeazaInstructiune(Instructiune& instructiune) const;
    void optimizeazaExpresie(
        std::unique_ptr<Expresie>& expresie,
        const HartaConstante* constante = nullptr) const;
    bool propagaInInstructiune(
        Instructiune& instructiune,
        const HartaConstante& constante) const;
    void actualizeazaConstante(
        Instructiune& instructiune,
        bool expresieRiscanta,
        HartaConstante& constante) const;
    bool esteTerminator(const Instructiune& instructiune) const;
    bool contineDeclarari(
        const std::vector<std::unique_ptr<Instructiune>>& instructiuni) const;
};
