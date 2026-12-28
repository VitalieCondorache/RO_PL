#pragma once

#include "ast.hpp"

#include <memory>
#include <vector>

class OptimizatorAST {
public:
    void optimizeaza(Program& program) const;

private:
    void optimizeazaLista(
        std::vector<std::unique_ptr<Instructiune>>& instructiuni) const;
    void optimizeazaInstructiune(Instructiune& instructiune) const;
    void optimizeazaExpresie(std::unique_ptr<Expresie>& expresie) const;
    bool esteTerminator(const Instructiune& instructiune) const;
    bool contineDeclarari(
        const std::vector<std::unique_ptr<Instructiune>>& instructiuni) const;
};
