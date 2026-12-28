# Contributii

Multumesc pentru interesul acordat proiectului `rompp`.

## Inainte de modificari

- citeste [PLAN.md](PLAN.md);
- citeste [.github/copilot-instructions.md](.github/copilot-instructions.md)
  pentru regulile stricte ale proiectului;
- pastreaza sintaxa limbajului fara diacritice;
- evita conceptele avansate in POC-ul initial;
- adauga teste pentru orice comportament nou.

## Configurarea proiectului

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## Reguli

- foloseste C++17;
- pastreaza codul simplu si usor de citit;
- afiseaza erori cu fisierul, linia si coloana;
- nu introduce dependente externe inainte de a fi necesare;
- nu incluse in commit fisierele generate sau executabile.

## Verificare

Inainte de a trimite o modificare:

```bash
cmake --build build
ctest --test-dir build --output-on-failure
sh tests/coverage_test.sh
```

Daca CMake nu este disponibil, compileaza si ruleaza testele direct cu
compilatorul C++17 configurat in proiect.
