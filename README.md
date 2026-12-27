# rompp

`rompp` este un compilator experimental pentru un limbaj de programare
pentru incepatori, cu instructiuni in limba romana si sintaxa ASCII.

Cu `rompp`, scrii un fisier `.ro`, il compilezi si rulezi un executabil
propriu. Limbajul foloseste cuvinte in romana, dar numai caractere ASCII.

> **Daca este prima oara cand folosesti proiectul:** mergi direct la
> [Pornire rapida in VS Code](#pornire-rapida-in-vs-code). Nu trebuie sa
> intelegi compilatorul pentru a putea rula primul program.

## Rezultatul asteptat

Dupa ce urmezi ghidul de pornire, vei avea:

```text
program.ro        -> codul scris de tine
build-direct/rompp -> compilatorul rompp
program           -> executabilul creat
```

Comanda de baza este:

```bash
./build-direct/rompp program.ro -o program
./program
```

Primul program afiseaza:

```text
7
```

## Inainte de a incepe

Ai nevoie de:

- Visual Studio Code;
- un terminal in VS Code;
- `g++` disponibil in terminal;
- folderul proiectului `RO-PL`.

Nu ai nevoie de:

- CMake pentru primul exemplu;
- extensii VS Code;
- cunostinte despre compilatoare;
- cunostinte despre C++.

Pentru a verifica `g++`, deschide terminalul in VS Code si ruleaza:

```bash
g++ --version
```

Daca apare un mesaj cu versiunea, poti continua.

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

## Pornire rapida in Visual Studio Code

Urmeaza exact pasii de mai jos. Nu sari peste niciun pas.

### 1. Deschide proiectul

1. Deschide Visual Studio Code.
2. Alege **File -> Open Folder**.
3. Selecteaza folderul `RO-PL`.
4. Verifica ca in partea stanga vezi folderul `src`, `tests` si
   `examples`.
5. Alege **Terminal -> New Terminal**.

### 2. Verifica compilatorul

```bash
g++ --version
```

Daca apare versiunea `g++`, poti continua.

Daca apare `command not found`, instaleaza compilatorul C++ pentru sistemul
tau, apoi redeschide terminalul VS Code.

### 3. Construieste compilatorul `rompp`

```bash
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp \
    -o build-direct/rompp
```

Daca nu apare nicio eroare, compilatorul este construit.

Verifica ca exista fisierul:

```text
build-direct/rompp
```

### 4. Creeaza primul program

In VS Code:

1. Alege **File -> New File**.
2. Scrie exact codul de mai jos.
3. Salveaza fisierul ca `program.ro` in folderul principal `RO-PL`.

```text
incepe
    intreg x = 5;
    afiseaza(x + 2);
sfarsit
```

### 5. Compileaza programul

```bash
./build-direct/rompp program.ro -o program
```

Pentru a intelege comanda:

- `./build-direct/rompp` = compilatorul construit;
- `program.ro` = fisierul cu codul tau;
- `-o program` = numele executabilului creat.

Daca nu apare nicio eroare, executabilul `program` a fost creat.

### 6. Ruleaza programul

```bash
./program
```

Rezultat:

```text
7
```

### 7. Verifica rezultatul

In terminal trebuie sa vezi:

```text
7
```

Daca vezi alt rezultat:

1. verifica ca `program.ro` contine exact codul din pasul 4;
2. recompileaza cu comanda din pasul 5;
3. ruleaza din nou `./program`.

## Cand apare o eroare

Eroarea va indica fisierul, linia si coloana:

```text
program.ro:3:5: eroare: ...
```

Citeste mai intai mesajul, apoi verifica linia indicata.

### Probleme frecvente

#### Lipseste `;`

```text
afiseaza(1)
```

Corect:

```text
afiseaza(1);
```

#### Lipseste `)` sau `}`

Verifica ca fiecare paranteza deschisa are una inchisa.

#### Variabila nu este declarata

Inainte de a o folosi, declara variabila:

```text
intreg x = 5;
afiseaza(x);
```

#### Tipul nu este potrivit

Nu poti pune text intr-o variabila `intreg`:

```text
intreg x = "Ana";
```

Folosește tipul corect:

```text
text x = "Ana";
```

## Flux complet de lucru in VS Code

Pentru fiecare modificare:

1. deschide `program.ro`;
2. modifica codul;
3. salveaza fisierul cu **Ctrl+S** sau **Cmd+S**;
4. ruleaza:

```bash
./build-direct/rompp program.ro -o program
```

5. ruleaza:

```bash
./program
```

Nu trebuie sa stergi executabilul vechi. Comanda de compilare il inlocuieste.

### Comenzi scurte pentru ziua de zi

```bash
# reconstruire rompp
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp \
    -o build-direct/rompp

# compilare program
./build-direct/rompp program.ro -o program

# rulare program
./program
```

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
- `text` — declararea unui sir de caractere
- `logic` — declararea unei valori adevarat/fals
- `real` — declararea unui numar cu virgula
- `afiseaza(...)` — afisarea unei expresii
- operatorii `+`, `-`, `*`, `/`
- `daca (...) { ... }` — executarea unei ramuri cand conditia este adevarata
- `altfel { ... }` — executarea ramurii alternative
- `cat timp (...) { ... }` — repetarea instructiunilor cat timp conditia este adevarata
- `functie nume(intreg x) { ... }` — declararea unei functii cu parametri intregi
- `functie real nume(real x) { ... }` — declararea unei functii cu tip de returnare
- `returneaza expresie;` — returnarea rezultatului din functie
- `nume(...)` — apelul unei functii in cadrul unei expresii
- `si`, `sau`, `nu` — operatori logici
- `intreg[]` — tablouri de valori
- `structura Nume { ... }` — definirea unei structuri
- `clasa Nume { ... }` — definirea unei clase simple
- `intreg*` — variabila pointer
- `&variabila` — adresa unei variabile
- `*pointer` — valoarea indicata de pointer
- `importa "fisier.ro";` — importarea unor functii din alt fisier
- `# comentariu` sau `// comentariu` — comentarii
- literalul `"text"` — sir de caractere
- literalul `adevarat` sau `fals` — valoare logica
- numarul `12.50` — valoare reala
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

Exemplu cu tipuri de date:

```text
incepe
    text nume = "Ana";
    logic activ = adevarat;
    real pret = 12.50;
    intreg nr = 2;
    real total = pret + nr;

    functie text salut(text nume) {
        returneaza "Salut " + nume;
    }

    daca (activ == adevarat) {
        afiseaza(salut(nume));
    }

    afiseaza(total);
sfarsit
```

Rezultat:

```text
Salut Ana
14.5
```

Exemplu avansat:

```text
# comentariu
incepe
    clasa Persoana {
        text nume;
        intreg varsta;
    }

    intreg[] valori = [1, 2, 3];
    Persoana p = {"Ana", 20};
    intreg x = 3;
    intreg* ptr = &x;
    logic activ = adevarat;

    daca ((activ si nu fals) sau fals) {
        afiseaza(valori[1]);
    }

    afiseaza(p.nume);
    afiseaza(*ptr);

    functie nimic salut() {
        afiseaza("Buna");
    }
    salut();

    functie intreg fact(intreg n) {
        daca (n <= 1) {
            returneaza 1;
        }
        returneaza n * fact(n - 1);
    }

    afiseaza(fact(5));
sfarsit
```

Rezultat:

```text
2
Ana
3
Buna
120
```

Exemplu cu import:

```text
incepe
    importa "functii.ro";
    afiseaza(dublu(3));
sfarsit
```

Fisierul `functii.ro` poate contine functii de nivel superior:

```text
functie dublu(intreg x) {
    returneaza x * 2;
}
```

## Teste

Testele acopera toate componentele compilatorului:

- lexerul, inclusiv toate operatorii si erorile lexicale;
- parserul, inclusiv erorile de sintaxa si recuperarea dupa erori;
- verificarea semantica, inclusiv scopurile variabilelor;
- generatorul de cod C++, inclusiv ramurile `daca`/`altfel`;
- bucla `cat timp`;
- functii simple cu parametri intregi;
- tipurile `text`, `logic` si `real`;
- functii cu tipuri de returnare diferite;
- operatorii logici `si`, `sau` si `nu`;
- tablouri;
- structuri si clase simple;
- pointeri;
- comentarii;
- importuri si mai multe fisiere;
- recursivitate;
- functii fara rezultat;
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
- variabile text
- variabile logic
- variabile real
- expresii aritmetice
- expresii de comparatie
- instructiuni `daca`/`altfel`
- bucla `cat timp`
- functii simple cu parametri intregi
- functii cu parametri si rezultate de tip text, logic sau real
- tablouri, structuri, clase si pointeri
- operatori logici
- importuri si fisiere multiple
- recursivitate
- functii fara rezultat
- atribuire
- afisarea unei expresii

Nu sunt implementate inca sabloane, metode de clasa, mostenire, alocare
dinamica avansata sau alte tipuri suplimentare.

## Evolutie

Urmarile viitoare sunt:

1. inlocuirea backendului C++ cu LLVM IR;
2. adaugarea metodelor de clasa;
3. adaugarea mostenirii;
4. adaugarea tablourilor dinamice;
5. imbunatatirea mesajelor de eroare.

## Contributii

Vezi [CONTRIBUTING.md](CONTRIBUTING.md).

## Licenta

Proiectul este disponibil sub licenta MIT. Vezi [LICENSE](LICENSE).
