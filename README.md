# rompp

`rompp` este un compilator experimental pentru un limbaj de programare
pentru incepatori, cu instructiuni in limba romana si sintaxa ASCII.

Primul POC transforma codul sursa in cod C++, il compileaza cu `g++` si
creeaza un executabil nativ.

Limbajul este conceput pentru incepatori: sintaxa este simpla, cuvintele
cheie sunt in romana, iar toate acestea sunt scrise exclusiv cu caractere
ASCII.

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
    daca (x > 0) {
        afiseaza(x);
    } altfel {
        afiseaza(0);
    }
sfarsit
```

Componentele disponibile:

- `incepe` si `sfarsit` — inceputul si sfarsitul programului
- `intreg` — declararea unei variabile intregi
- `afiseaza(...)` — afisarea unei expresii
- operatorii `+`, `-`, `*`, `/`
- `daca (...) { ... }` — executarea unei ramuri cand conditia este adevarata
- `altfel { ... }` — executarea ramurii alternative
- `cat timp (...) { ... }` — repetarea instructiunilor cat timp conditia este adevarata
- `functie nume(intreg x) { ... }` — declararea unei functii cu parametri intregi
- `returneaza expresie;` — returnarea rezultatului din functie
- `nume(...)` — apelul unei functii in cadrul unei expresii
- comparatiile `==`, `!=`, `<`, `<=`, `>`, `>=`
- parantezele pentru gruparea expresiilor
- atribuire cu `=`

Limbajul folosește numai caractere ASCII. Cuvintele-cheie si
identificatorii nu contin diacritice.

Exemplu cu bucla `cat timp`:

```text
incepe
    intreg x = 0;
    cat timp (x < 3) {
        afiseaza(x);
        x = x + 1;
    }
sfarsit
```

Rezultat:

```text
0
1
2
```

Exemplu cu functie:

```text
incepe
    functie aduna(intreg x, intreg y) {
        returneaza x + y;
    }

    afiseaza(aduna(2, 3));
sfarsit
```

Rezultat:

```text
5
```

## Teste

Testele acopera toate componentele compilatorului:

- lexerul, inclusiv toate operatorii si erorile lexicale;
- parserul, inclusiv erorile de sintaxa si recuperarea dupa erori;
- verificarea semantica, inclusiv scopurile variabilelor;
- generatorul de cod C++, inclusiv ramurile `daca`/`altfel`;
- bucla `cat timp`;
- functii simple cu parametri intregi;
- driver-ul compilatorului;
- integrarea completa cu `g++`;
- ramura `altfel` si toate comparatiile.

Cu CMake:

```bash
ctest --test-dir build --output-on-failure
```

Pentru verificarea acoperirii de linii:

```bash
sh tests/coverage_test.sh
```

Scriptul confirma 100% acoperire pentru `lexer.cpp`, `parser.cpp`,
`semantic.cpp`, `codegen.cpp` si `main.cpp`.

Pentru testarea cu sanitizatoare:

```bash
g++ -std=c++17 -O1 -g \
    -fsanitize=address,undefined -fno-omit-frame-pointer \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp \
    -o build-direct/rompp_san
```

Testele de driver acopera argumentele incorecte, fisierele lipsa,
erorile lexicale, sintactice si semantice, apelul `g++` si cai cu
apostrof.

## Structura proiectului

```text
RO-PL/
|-- CMakeLists.txt
|-- README.md
|-- examples/
|   |-- salut.ro
|   |-- daca.ro
|   |-- cat_timp.ro
|   `-- functie.ro
|-- src/
|   |-- main.cpp
|   |-- lexer.cpp
|   |-- parser.cpp
|   |-- semantic.cpp
|   |-- codegen.cpp
|   `-- ...
`-- tests/
    |-- lexer_test.cpp
    |-- parser_test.cpp
    |-- semantic_test.cpp
    |-- codegen_test.cpp
    |-- driver_test.sh
    `-- coverage_test.sh
```

## Limitari actuale

POC-ul suporta numai:

- variabile intregi
- expresii aritmetice
- expresii de comparatie
- instructiuni `daca`/`altfel`
- bucla `cat timp`
- functii simple cu parametri intregi
- atribuire
- afisarea unei expresii

Nu sunt implementate inca clase, pointeri, sabloane sau tipuri suplimentare.

## Evolutie

Urmarile viitoare sunt:

1. inlocuirea backendului C++ cu LLVM IR;
2. adaugarea tipurilor `text`, `logic` si `real`;
3. imbunatatirea mesajelor de eroare.

## Contributii

Vezi [CONTRIBUTING.md](CONTRIBUTING.md).

## Licenta

Proiectul este disponibil sub licenta MIT. Vezi [LICENSE](LICENSE).
