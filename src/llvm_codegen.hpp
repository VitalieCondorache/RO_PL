#pragma once

#include "ast.hpp"

#include <cstddef>
#include <string>
#include <vector>

struct EroareLLVM {
    std::string mesaj;
    std::size_t linie;
    std::size_t coloana;
};

struct RezultatLLVM {
    std::string cod;
    std::vector<EroareLLVM> erori;
};

class GeneratorCodLLVM {
public:
    RezultatLLVM genereaza(const Program& program) const;
};

std::string sursaRuntimeLLVM();
