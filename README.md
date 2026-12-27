# rompp

`rompp` este un compilator experimental pentru un limbaj de programare
pentru incepatori, cu instructiuni in limba romana si sintaxa ASCII.

Primul POC transforma codul sursa in cod C++, il compileaza cu `g++` si
creeaza un executabil nativ.

## Cum functioneaza

```text
fisier .ro
  -> lexer
  -> parser
  -> AST
  -> verificare semantica
  -> cod C++
  -> g++
  -> executabil
```

## Exemplu

Fisierul `examples/salut.ro`:

```text
incepe
    intreg x = 5;
    afiseaza(x + 2);
sfarsit
```

Compilare:

```bash
./build-direct/rompp examples/salut.ro -o salut
```

Rulare:

```bash
./salut
```

Rezultat:

```text
7
```

## Cerinte

- un compilator C++17, de exemplu `g++`
- CMake 3.16 sau o versiune mai noua pentru build-ul recomandat
- `g++` disponibil in `PATH` pentru compilarea programelor `.ro`

## Construirea proiectului

### Cu CMake

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

Executabilul va fi creat in `build/rompp`.

### Fara CMake

```bash
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp \
    -o build-direct/rompp
```

## Utilizare

```bash
rompp fisier.ro -o executabil
```

Exemplu:

```bash
./build-direct/rompp examples/salut.ro -o salut
./salut
```

## Sintaxa POC

```text
incepe
    intreg x = 5;
    x = x + 2;
    afiseaza((x + 3) * 4);
sfarsit
```

Componentele disponibile:

- `incepe` si `sfarsit` — inceputul si sfarsitul programului
- `intreg` — declararea unei variabile intregi
- `afiseaza(...)` — afisarea unei expresii
- operatorii `+`, `-`, `*`, `/`
- parantezele pentru gruparea expresiilor
- atribuire cu `=`

Limbajul folosește numai caractere ASCII. Cuvintele-cheie si
identificatorii nu contin diacritice.

## Teste

Testele acopera:

- lexerul
- parserul
- verificarea semantica
- generatorul de cod C++
- integrarea completa

Cu CMake:

```bash
ctest --test-dir build --output-on-failure
```

## Structura proiectului

```text
RO-PL/
|-- CMakeLists.txt
|-- README.md
|-- PLAN.md
|-- examples/
|   `-- salut.ro
|-- src/
|   |-- main.cpp
|   |-- lexer.cpp
|   |-- parser.cpp
|   |-- semantic.cpp
|   |-- codegen.cpp
|   `-- ...
`-- tests/
    `-- ...
```

## Limitari actuale

POC-ul suporta numai:

- variabile intregi
- expresii aritmetice
- atribuire
- afisarea unei expresii

Nu sunt implementate inca functii, instructiuni conditionale, bucle,
clase, pointeri, sabloane sau tipuri suplimentare.

## Evolutie

Planul complet este in [PLAN.md](PLAN.md).

Urmarile viitoare sunt:

1. inlocuirea backendului C++ cu LLVM IR;
2. adaugarea instructiunilor `daca`/`altfel`;
3. adaugarea buclei `cat timp`;
4. adaugarea functiilor;
5. adaugarea tipurilor `text`, `logic` si `real`;
6. imbunatatirea mesajelor de eroare.

## Contributii

Vezi [CONTRIBUTING.md](CONTRIBUTING.md).

## Licenta

Proiectul este disponibil sub licenta MIT. Vezi [LICENSE](LICENSE).
