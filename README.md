# rompp - compilator educational pentru limba romana

`rompp` este un compilator scris in C++17 care transforma programe scrise
in limba romana (fisiere `.ro`) in executabile native. Codul sursa este
analizat, verificat semantic, optimizat la nivel de AST si transpus in
C++17 sau, experimental, in LLVM IR textual.

Exemplu minim (`program.ro`):

```text
incepe
    afiseaza("Salut!");
sfarsit
```

Compilare si rulare:

```bash
./build-direct/rompp program.ro
./program.exe
```

Rezultat:

```text
Salut!
```

## Prezentare generala

- **Limbaj educational in limba romana**: sintaxa simpla, cuvinte cheie
  romanesti, fara diacritice.
- **Pipeline complet**: lexer, parser, analiza semantica, optimizator
  AST si generare de cod.
- **Doua backenduri**: C++17 (implicit, stabil) si LLVM IR textual
  (experimental, `--backend=llvm`).
- **Diagnosticare clara**: erori cu fisier, linie, coloana si sugestii
  pentru nume apropiate.
- **Compatibilitate**: executabile locale cu `g++` si executabile
  Windows statice cu MinGW-w64 (`--windows`).
- **Testare**: acoperire de linii 100%, sanitizatoare, test diferential
  si integrare automata in CI.

## Pornire rapida

Cerinte: `g++` cu suport C++17. Construieste compilatorul:

```bash
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp src/optimizer.cpp \
    src/llvm_codegen.cpp -o build-direct/rompp
```

Compileaza si ruleaza un program:

```bash
./build-direct/rompp program.ro
./program.exe
```

Pentru backendul LLVM experimental este necesar `clang++`:

```bash
./build-direct/rompp program.ro --backend=llvm
```

Alternativ, daca este instalat CMake 3.16 sau mai nou:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
# compilatorul este in build/rompp
```

## Cuprins

- [Cum sa folosesti acest README](#cum-sa-folosesti-acest-readme)
- [Ce trebuie sa ai](#ce-trebuie-sa-ai)
- [Primul program, pas cu pas](#pasul-1---deschide-folderul-ro-pl)
- [Cum obtii un fisier .exe](#cum-obtii-un-fisier-exe)
- [Referinta CLI](#referinta-cli)
- [Cum citesti o eroare](#cum-citesti-o-eroare)
- [Reguli de baza](#reguli-de-baza-pe-care-sa-le-tii-minte)
- [Programe de exemplu](#incearca-aceste-programe)
- [Cuvinte cheie](#cuvinte-pe-care-le-poti-folosi)
- [Functionalitati si limitari](#ce-poate-face-rompp)
- [Optimizari](#ce-optimizeaza-rompp)
- [Backendul LLVM experimental](#backendul-llvm-experimental)
- [Arhitectura](#cum-functioneaza-in-spate)
- [Testare](#teste)
- [Structura proiectului](#structura-proiectului)

## Cum sa folosesti acest README

Citeste de sus in jos si incearca fiecare pas.

- Fiecare pas spune exact ce trebuie sa scrii.
- Fiecare program are un rezultat asteptat, scris dupa `Rezultat:`.
- Daca ceva nu merge, nu te ingrijora: mergi la sectiunea
  "Daca nu merge".
- Nu ai nevoie sa stii C++, engleza sau cum functioneaza un compilator.
  Aici inveti totul pas cu pas.

## Ce vei face

Vei face trei lucruri:

```text
1. Scrii codul intr-un fisier .ro.
2. Compilezi codul cu rompp.
3. Rulezi programul facut.
```

Compilarea este ca atunci cand traduci o reteta dintr-o limba in alta:
`rompp` citeste codul tau si face un program pe care calculatorul il
intelege.

## Ce trebuie sa ai

### Obligatorii

- `g++` cu suport C++17;
- folderul `RO-PL`;
- un terminal (de exemplu cel din Visual Studio Code).

### Optionale

- `clang++` - pentru backendul LLVM experimental (`--backend=llvm`);
- MinGW-w64 (`x86_64-w64-mingw32-g++`) - pentru executabile Windows
  (`--windows`);
- Wine - pentru rularea automata a testelor Windows;
- CMake 3.16+ - pentru build si `ctest`.

Pentru ghidul pas cu pas de mai jos ai nevoie doar de `g++`, VS Code si
folderul `RO-PL`. Nu ai nevoie de CMake, extensii, cunostinte de C++ sau
cunostinte despre compilatoare.

## Pasul 1 - deschide folderul RO-PL

1. Deschide Visual Studio Code.
2. Apasa **File**.
3. Apasa **Open Folder**.
4. Alege folderul `RO-PL`.
5. Apasa **Terminal**.
6. Apasa **New Terminal**.

Acum ai un terminal in partea de jos a ferestrei. Acolo vei scrie
comenzile. Comenzile se scriu si apoi se apasa **Enter**.

## Pasul 2 - verifica daca g++ functioneaza

Scrie in terminal:

```bash
g++ --version
```

Apasa **Enter**.

Daca vezi un numar de versiune, este bine.

Daca vezi mesajul:

```text
command not found
```

atunci `g++` nu este instalat. Instaleaza `g++`, inchide VS Code,
deschide din nou VS Code si repeta pasul.

## Pasul 3 - creeaza compilatorul rompp

Compilatorul `rompp` este un program care citeste codul tau si il
transforma in program executabil. Trebuie sa il construiesti o singura
data.

Scrie in terminal:

```bash
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp src/optimizer.cpp \
    src/llvm_codegen.cpp -o build-direct/rompp
```

Apasa **Enter**.

Nu trebuie sa intelegi ce face fiecare cuvant din comanda. Doar
copiaz-o exact si ruleaz-o. Comanda include toate fisierele sursa ale
compilatorului, inclusiv backendul LLVM experimental.

Daca nu vezi nicio eroare, ai reusit. Acum exista fisierul:

```text
build-direct/rompp
```

Acesta este compilatorul tau.

## Pasul 4 - scrie primul program

In VS Code:

1. Apasa **File**.
2. Apasa **New File**.
3. Scrie exact acest cod:

```text
incepe
    intreg x = 5;
    afiseaza(x + 2);
sfarsit
```

4. Apasa **File**.
5. Apasa **Save**.
6. Scrie numele fisierului:

```text
program.ro
```

7. Salveaza fisierul in folderul `RO-PL`.

Ce face programul, linie cu linie:

- `incepe` spune unde incepe programul;
- `intreg x = 5;` face o casuta numita `x` si pune in ea numarul `5`;
- `afiseaza(x + 2);` calculeaza `5 + 2` si arata rezultatul pe ecran;
- `sfarsit` spune unde se termina programul.

Patru reguli importante:

- scrie `incepe` la inceputul programului;
- scrie `sfarsit` la sfarsitul programului;
- pune `;` la sfarsitul fiecarei instructiuni;
- nu folosi diacritice: scrie numai litere mici, fara semne (de exemplu
  `intreg`).

## Pasul 5 - compileaza programul

Scrie in terminal:

```bash
./build-direct/rompp program.ro
```

Apasa **Enter**.

Ce inseamna comanda:

```text
./build-direct/rompp  -> foloseste compilatorul rompp
program.ro            -> citeste acest fisier cu cod
```

Daca nu vezi nicio eroare, ai reusit. `rompp` face automat un fisier
executabil cu acelasi nume ca fisierul tau, dar cu `.exe` in loc de
`.ro`.

De exemplu:

- `program.ro` devine `program.exe`;
- `myprogram.ro` devine `myprogram.exe`;
- orice alt nume ales de tine devine acelasi nume cu `.exe` la final.

Fisierul `.exe` apare langa fisierul tau cu cod. In folderul `RO-PL`
apare acum fisierul `program.exe`.

Detalii despre obtinerea unui fisier `.exe` gasesti si in sectiunea
"Cum obtii un fisier .exe".

Daca vrei sa ii dai tu alt nume programului, poti scrie si:

```bash
./build-direct/rompp program.ro -o alt_nume
```

Atunci fisierul se va numi `alt_nume`.

## Pasul 6 - ruleaza programul

Scrie in terminal:

```bash
./program.exe
```

Apasa **Enter**.

Pe macOS si Linux punem `./` in fata numelui ca sa spunem calculatorului
sa ruleze programul din folderul curent.

Trebuie sa vezi:

```text
7
```

Felicitari! Ai facut primul tau program.

## Cum modifici programul si il rulezi din nou

1. Deschide fisierul `program.ro`.
2. Schimba codul.
3. Salveaza cu **Ctrl+S** sau **Cmd+S**.
4. Compileaza din nou:

```bash
./build-direct/rompp program.ro
```

5. Ruleaza din nou:

```bash
./program.exe
```

Nu trebuie sa stergi programul vechi. Comanda de compilare il
inlocuieste cu programul nou.

Important: dupa fiecare modificare, salveaza fisierul si compileaza din
nou. Daca doar salvezi si rulezi vechiul program, vezi rezultatul vechi.

## Cum obtii un fisier .exe

Un fisier `.exe` este programul executabil. Pe el il rulezi pe calculator.

`rompp` il face automat din fisierul tau `.ro`. Nu trebuie sa scrii tu
extensia `.exe`.

### Pasii, pe scurt

1. Scrie programul intr-un fisier `.ro`. Numele poate fi orice, de
   exemplu `myprogram.ro` sau `jocul_meu.ro`.
2. Deschide terminalul in folderul `RO-PL`.
3. Scrie comanda:

```bash
./build-direct/rompp myprogram.ro
```

4. In acelasi folder apare fisierul `myprogram.exe`.
5. Ruleaza-l:

```bash
./myprogram.exe
```

### Ce nume va avea fisierul .exe

`rompp` pastreaza numele fisierului tau si schimba `.ro` cu `.exe`:

```text
myprogram.ro   -> myprogram.exe
salut.ro       -> salut.exe
jocul_meu.ro   -> jocul_meu.exe
```

Daca fisierul `.ro` este intr-un subfolder, fisierul `.exe` apare in
acelasi subfolder:

```text
examples/clase.ro -> examples/clase.exe
```

### Daca vrei alt nume pentru .exe

Poti scrie si cu `-o`:

```bash
./build-direct/rompp myprogram.ro -o programul_meu.exe
```

Atunci fisierul se va numi exact `programul_meu.exe`.

### Vrei un .exe care ruleaza pe Windows

Fisierul `.exe` facut cu comanda obisnuita ruleaza pe calculatorul pe
care rulezi `rompp` si `g++` (de exemplu pe macOS sau Linux).

Ca sa faci un `.exe` pentru Windows, foloseste optiunea `--windows`.
Atunci `rompp` foloseste compilatorul MinGW-w64
(`x86_64-w64-mingw32-g++`).

Instaleaza MinGW-w64 o singura data, daca nu il ai deja:

- pe macOS: `brew install mingw-w64`;
- pe Ubuntu/Linux: `sudo apt install mingw-w64`.

Apoi scrie:

```bash
./build-direct/rompp myprogram.ro --windows
```

Rezulta fisierul `myprogram.exe`, care poate fi copiat pe Windows si
rulat acolo.

Poti alege si alt nume:

```bash
./build-direct/rompp myprogram.ro --windows -o jocul_meu.exe
```

Daca MinGW-w64 nu este instalat, `rompp` iti spune clar ce lipseste si
nu face fisierul `.exe`.

### Pe ce calculator ruleaza fisierul .exe

- Fara `--windows`, fisierul `.exe` este facut pentru calculatorul pe
  care rulezi `rompp` si `g++`. Pe macOS si Linux il rulezi cu
  `./myprogram.exe`.
- Cu `--windows`, fisierul `.exe` este facut pentru Windows si il rulezi
  pe Windows.
- Extensia `.exe` este doar numele fisierului. Important este sa alegi
  varianta potrivita pentru calculatorul pe care vrei sa rulezi
  programul.

## Referinta CLI

Toate optiunile se scriu dupa fisierul sursa:

| Comanda | Rezultat |
| --- | --- |
| `./build-direct/rompp program.ro` | Creeaza `program.exe` langa sursa |
| `./build-direct/rompp program.ro -o alt_nume` | Creeaza executabilul `alt_nume` |
| `./build-direct/rompp program.ro --backend=cpp` | Foloseste backendul C++17 (implicit) |
| `./build-direct/rompp program.ro --backend=llvm` | Genereaza LLVM IR si compileaza cu `clang++` |
| `./build-direct/rompp program.ro --windows` | Creeaza un executabil Windows static cu MinGW-w64 |

Note:

- `--backend=llvm` nu poate fi combinat cu `--windows`;
- fisierele temporare (`.rompp.cpp`, `.rompp.ll`, `.rompp_runtime.cpp`)
  sunt sterse automat dupa compilare;
- orice eroare de lexare, sintaxa, semantica sau generare opreste
  compilarea cu codul de iesire `1`;
- `rompp` foloseste `g++` din `PATH` pentru backendul C++ si `clang++`
  din `PATH` pentru backendul LLVM.

## Cum citesti o eroare

Cand ceva nu este scris corect, `rompp` nu face programul si iti spune
unde este problema.

O eroare arata asa:

```text
program.ro:3:14: eroare: variabila 'totl' nu este declarata; poate ai vrut 'total'
    afiseaza(totl);
             ^
```

Cum se citeste:

- `program.ro` este fisierul cu problema;
- `3` este linia din fisier;
- `14` este coloana de pe linie;
- `eroare:` urmeaza explicatia problemei;
- linia de cod de dedesubt arata codul tau;
- semnul `^` arata exact locul gresit;
- uneori primesti si o sugestie: `poate ai vrut 'total'`.

Ce sa faci:

1. Deschide fisierul si cauta linia spusa.
2. Uita-te la locul aratat de `^`.
3. Citeste mesajul si corecteaza.
4. Salveaza fisierul.
5. Compileaza din nou.

Erorile nu sunt greseli grave. Sunt indicii care te ajuta sa repari
programul.

## Daca nu merge

Nu te speria. Citeste mesajul si incearca din nou.

### Am uitat sa salvez fisierul

Dupa ce schimbi codul in VS Code, apasa **Ctrl+S** (sau **Cmd+S**).
Altfel, compilatorul citeste fisierul vechi.

### Am uitat sa compilez din nou

Dupa ce schimbi `program.ro`, ruleaza din nou comanda:

```bash
./build-direct/rompp program.ro
```

Apoi ruleaza:

```bash
./program.exe
```

### Nu gasesc fisierul .exe

Fisierul `.exe` apare in acelasi folder cu fisierul `.ro`, si are acelasi
nume, dar cu `.exe` la final.

De exemplu, daca ai scris codul in `myprogram.ro` si ai rulat:

```bash
./build-direct/rompp myprogram.ro
```

atunci fisierul `myprogram.exe` apare langa `myprogram.ro`.

Verifica sa scrii corect numele fisierului si sa fii in folderul `RO-PL`
cand rulezi comanda.

### Eroarea spune ca lipseste `;`

Fiecare instructiune se termina cu `;`.

Gresit:

```text
afiseaza(1)
```

Corect:

```text
afiseaza(1);
```

### Eroarea spune ca lipseste `)`

Parantezele trebuie sa fie perechi: fiecare `(` are nevoie de un `)`.

Gresit:

```text
afiseaza(1;
```

Corect:

```text
afiseaza(1);
```

### Eroarea spune ca lipseste `}` sau `sfarsit`

Verifica doua lucruri:

- ai scris `sfarsit` la sfarsitul programului?
- pentru fiecare `{` ai scris si `}`?

Exemplu corect:

```text
daca (x > 0) {
    afiseaza("Pozitiv");
}
```

### Eroarea spune ca variabila nu este declarata

Calculatorul trebuie sa stie ce fel de valoare are o variabila. Mai intai
o declari, apoi o folosesti.

Gresit:

```text
afiseaza(x);
```

Corect:

```text
intreg x = 5;
afiseaza(x);
```

### Eroarea spune ca tipul nu este bun

Fiecare valoare are un tip. Foloseste tipul potrivit:

```text
intreg -> numar intreg, de exemplu 5
text   -> cuvinte, de exemplu "Ana"
logic  -> adevarat sau fals
real   -> numar cu zecimale, de exemplu 3.5
```

Gresit:

```text
intreg x = "Ana";
```

Corect:

```text
text x = "Ana";
```

### Eroarea spune ca numarul este prea mare

Numerele intregi pot fi de la `-2147483648` pana la `2147483647`.

Daca ai scris un numar mai mare, scrie unul mai mic sau foloseste tipul
`real` pentru numere cu zecimale.

### Eroarea spune ca un nume este rezervat

Unele nume sunt folosite de C++ (limbajul in care `rompp` traduce codul).
Alege alt nume pentru variabila, functia, campul sau clasa ta.

Gresit:

```text
intreg int = 5;
```

Corect:

```text
intreg numar = 5;
```

### Am scris cu diacritice sau cu litera mare

Limbajul foloseste numai litere mici, fara diacritice.

Daca ai scris un cuvant cu litera mare (de exemplu la inceput) sau cu
semne peste litere (diacritice), schimba-l in litera mica, fara semne.

Corect:

```text
incepe
    afiseaza(5);
sfarsit
```

### Am uitat ghilimelele la text

Cuvintele se scriu intre ghilimele duble.

Gresit:

```text
afiseaza(Ana);
```

Corect:

```text
afiseaza("Ana");
```

## Reguli de baza pe care sa le tii minte

1. Programul incepe cu `incepe` si se termina cu `sfarsit`.
2. Fiecare instructiune simpla se termina cu `;`.
3. Dupa `daca`, `altfel`, `cat timp`, `pentru`, `pentru fiecare` si
   `functie` se folosesc acolade `{` si `}`.
4. O variabila se creeaza scriind tipul, numele si valoarea:
   `intreg x = 5;`.
5. Semnul `=` pune o valoare intr-o variabila.
   Semnul `==` verifica daca doua valori sunt egale.
6. Textele se scriu intre ghilimele duble: `"Salut"`.
7. Numerele se scriu fara ghilimele: `5` sau `3.5`.
8. Nu folosi diacritice.
9. Indentarea (spatiile de la inceputul liniei) te ajuta pe tine sa
   citesti mai usor codul. Calculatorul nu este deranjat de spatii.
10. Comentariile nu se executa. Se scriu cu `#` sau cu `//`.
11. Pentru un numar negativ sau pentru a schimba semnul, scrie `-` in
    fata numarului, variabilei sau parantezei (de exemplu `-5`, `-x`,
    `-(x + 1)`).
12. Nu folosi ca nume cuvinte rezervate din C++ (de exemplu `int`,
    `class`, `return`, `std` sau `main`). Alege nume in romana.

Exemplu cu comentariu:

```text
incepe
    # Acest text este doar pentru tine.
    afiseaza(5);
sfarsit
```

## Incearca aceste programe

Scrie fiecare program intr-un fisier `.ro`, compileaza-l si ruleaza-l.
Compara ce vezi pe ecran cu `Rezultat:`.

### Program 1 - afiseaza un numar

`afiseaza` arata o valoare pe ecran. Este ca un difuzor: spune
calculatorului sa afiseze ceva.

```text
incepe
    afiseaza(42);
sfarsit
```

Rezultat:

```text
42
```

Ce ai invatat: `afiseaza(42);` arata numarul `42`.

### Program 2 - aduna doua numere

Un program ruleaza liniile de sus in jos. Aici cream doua variabile si
le adunam.

```text
incepe
    intreg x = 5;
    intreg y = 3;
    afiseaza(x + y);
sfarsit
```

Rezultat:

```text
8
```

Ce ai invatat: `+` aduna numerele, iar `x + y` poate sta direct in
`afiseaza(...)`.

### Program 3 - afiseaza cuvinte

Cuvintele se numesc `text` si se scriu intre ghilimele duble.

```text
incepe
    text nume = "Ana";
    afiseaza(nume);
sfarsit
```

Rezultat:

```text
Ana
```

Ce ai invatat: o variabila de tip `text` pastreaza cuvinte.

### Program 4 - ia o decizie

`daca` verifica o conditie. Daca este adevarata, ruleaza instructiunile
din `{ }`. Daca nu este adevarata, ruleaza instructiunile de dupa
`altfel`.

```text
incepe
    intreg x = 5;

    daca (x > 0) {
        afiseaza("Pozitiv");
    } altfel {
        afiseaza("Nu este pozitiv");
    }
sfarsit
```

Rezultat:

```text
Pozitiv
```

Ce ai invatat: `>` inseamna "mai mare decat", iar `daca`/`altfel` alege
o singura ramura.

### Program 5 - repeta

`cat timp` repeta instructiunile din `{ }` atata timp cat conditia este
adevarata.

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

Ce ai invatat: `x = x + 1;` mareste valoarea lui `x` cu `1`, iar bucla
se opreste cand `x` ajunge la `3`.

### Program 6 - functie

O functie face un lucru si poate intoarce un rezultat cu `returneaza`.
O functie se cheama scriind numele ei si argumentele intre paranteze.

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

Ce ai invatat: `aduna(2, 3)` cheama functia, iar `returneaza` da
rezultatul inapoi.

In folderul `examples/` ai si programe gata facute pentru lucrurile noi:
`clase.ro`, `mostenire.ro`, `tablouri.ro` si `sabloane.ro`.

### Program 7 - clasa cu metode

O clasa este ca o cutie cu date si actiuni. Datele se numesc campuri, iar
actiunile se numesc metode.

O metoda se scrie cu `functie` in interiorul clasei. In metoda poti
folosi direct numele campurilor. O metoda se cheama cu
`obiect.metoda()`.

```text
incepe
    clasa Persoana {
        text nume;
        intreg varsta;

        functie nimic salut() {
            afiseaza("Salut " + nume);
        }

        functie intreg aniPanaLa(intreg an) {
            returneaza an - varsta;
        }
    }

    Persoana p = {"Ana", 20};
    p.salut();
    afiseaza(p.aniPanaLa(2026));
sfarsit
```

Rezultat:

```text
Salut Ana
2006
```

Ce ai invatat: `Persoana p = {"Ana", 20};` creeaza un obiect cu doua
valori, iar `p.salut()` si `p.aniPanaLa(2026)` cheama metodele lui.

### Program 8 - mostenire

O clasa poate mosteni o alta clasa cu `mosteneste`. Clasa copil primeste
campurile si metodele parintelui si poate adauga altele noi.

```text
incepe
    clasa Persoana {
        text nume;

        functie nimic salut() {
            afiseaza("Salut " + nume);
        }
    }

    clasa Student mosteneste Persoana {
        text scoala;

        functie text descrie() {
            returneaza nume + " - " + scoala;
        }
    }

    Student s = {"Ana", "Liceu"};
    s.salut();
    afiseaza(s.descrie());
sfarsit
```

Rezultat:

```text
Salut Ana
Ana - Liceu
```

Ce ai invatat: `Student` are automat `nume` si metoda `salut()` de la
`Persoana`, plus campul nou `scoala`.

### Program 9 - tablou dinamic

Un tablou dinamic pastreaza mai multe valori si poate creste sau scade.

```text
incepe
    intreg[] numere = [];

    numere.adauga(3);
    numere.adauga(7);
    numere.insereaza(0, 1);
    afiseaza(numere.lungime());
    afiseaza(numere.ultimul());
    numere.sterge();
    numere.goleste();
    afiseaza(numere.lungime());
sfarsit
```

Rezultat:

```text
3
7
0
```

Ce poti face cu un tablou:

```text
adauga(valoare)            -> pune valoarea la sfarsit
lungime()                  -> spune cate elemente sunt
sterge()                   -> scoate ultimul element
insereaza(index, valoare)  -> pune valoarea la o pozitie
goleste()                  -> scoate toate elementele
ultimul()                  -> spune ultimul element
```

Pozitiile incep de la `0`. De exemplu, `numere[0]` este primul element.

Ai grija: nu chema `sterge()` sau `ultimul()` cand tabloul este gol.

### Program 10 - sablon

Un sablon este o functie sau o clasa care merge cu orice tip.

Scrie `sablon T` inainte de `functie` sau de `clasa`. Litera `T` este
numele tipului care va fi ales mai tarziu.

Cand folosesti o clasa sablon, scrie tipul intre `<` si `>`, de exemplu
`Cutie<intreg>`.

Poti scrie tipul intre `<` si `>` si cand apelezi o functie sablon, de
exemplu `identitate<intreg>(5)`.

Daca o operatie nu se potriveste cu tipul cerut, `rompp` te anunta
inainte de compilare. De exemplu, o functie care foloseste `*` cere
numere, iar una care scrie `x.nume` cere o structura cu campul `nume`.

```text
incepe
    sablon T
    functie T identitate(T x) {
        returneaza x;
    }

    sablon T
    clasa Cutie {
        T valoare;
    }

    afiseaza(identitate(42));
    afiseaza(identitate<intreg>(5));
    Cutie<text> c = {"Salut"};
    afiseaza(c.valoare);
sfarsit
```

Rezultat:

```text
42
5
Salut
```

Ce ai invatat: acelasi sablon `identitate` merge cu numere si cu texte,
iar `Cutie<text>` este o cutie care tine un text.

### Program 11 - bucla pentru

Bucla `pentru` are trei parti: pornirea, conditia si pasul. Este buna
cand stii de la inceput de cate ori vrei sa repeti.

- `continua` sare la pasul urmator;
- `opreste` iese din bucla;
- semnul `%` este restul impartirii.

```text
incepe
    intreg suma = 0;

    pentru (intreg i = 1; i <= 10; i = i + 1) {
        daca (i % 2 == 0) {
            continua;
        }
        daca (i > 7) {
            opreste;
        }
        suma = suma + i;
    }

    afiseaza(suma);
sfarsit
```

Rezultat:

```text
16
```

Ce ai invatat: bucla ia numerele de la `1` la `10`, sare peste cele
pare, se opreste dupa `7` si aduna numerele ramase: `1 + 3 + 5 + 7`.

### Program 12 - altfel daca

Poti lega mai multe verificari cu `altfel daca`. Calculatorul verifica
conditiile in ordine si intra doar in prima ramura adevarata.

```text
incepe
    intreg puncte = 4;

    daca (puncte >= 9) {
        afiseaza("excelent");
    } altfel daca (puncte >= 5) {
        afiseaza("bine");
    } altfel {
        afiseaza("inca putin");
    }
sfarsit
```

Rezultat:

```text
inca putin
```

Ce ai invatat: `>=` inseamna "mai mare sau egal", iar ramura `altfel`
se executa doar daca niciuna dintre conditiile de dinainte nu a fost
adevarata.

### Program 13 - citeste de la tastatura

Poti citi valori de la tastatura cu `citeste`. Scrie numele variabilei
dupa `citeste`, iar programul asteapta sa scrii o valoare si sa apesi
**Enter**.

```text
incepe
    text nume = "";
    intreg varsta = 0;

    citeste nume;
    citeste varsta;

    afiseaza("Salut " + nume);
    afiseaza(varsta + 1);
sfarsit
```

Daca scrii la tastatura `Ana` si apoi `20`:

Rezultat:

```text
Salut Ana
21
```

Ce ai invatat: `citeste nume;` pune in variabila `nume` ce scrii tu la
tastatura.

### Program 14 - schimba tipul

Poti schimba tipul unei valori cu `text(...)`, `intreg(...)` sau
`real(...)`.

```text
incepe
    intreg numar = intreg(3.9);
    text mesaj = "Numar: " + text(numar);
    real jumatate = real(numar) / 2;

    afiseaza(mesaj);
    afiseaza(jumatate);
    afiseaza(intreg("12") + 1);
sfarsit
```

Rezultat:

```text
Numar: 3
1.5
13
```

Ce ai invatat: `intreg(3.9)` taie partea zecimala si da `3`, iar
`text(numar)` transforma numarul in cuvinte pentru a putea fi lipit de
alt text.

### Program 15 - tablou cu doua dimensiuni

Un tablou poate avea mai multe dimensiuni. Scrie cate un `[]` pentru
fiecare dimensiune, de exemplu `intreg[][]`.

La un element ajungi cu `matrice[i][j]`.

```text
incepe
    intreg[][] matrice = [[1, 2], [3, 4]];

    afiseaza(matrice[0][1]);
    matrice[0][1] = 9;
    afiseaza(matrice[1][0]);
    afiseaza(matrice.lungime());
sfarsit
```

Rezultat:

```text
2
3
2
```

Ce ai invatat: `matrice[0][1]` este randul `0`, coloana `1`, adica
valoarea `2`. `matrice.lungime()` spune cate randuri are matricea.

### Program 16 - numere negative

Poti scrie numere negative cu semnul `-` in fata. Poti folosi `-` si
inaintea unei variabile sau a unei paranteze.

```text
incepe
    functie intreg opus(intreg n) {
        returneaza -n;
    }

    intreg x = -5;
    intreg y = 3;
    afiseaza(opus(x));
    afiseaza(x + y);
    afiseaza(-x);
    afiseaza(-(x + y));
    real r = -2.5;
    afiseaza(r);
sfarsit
```

Rezultat:

```text
5
-2
5
2
-2.5
```

Ce ai invatat: `-` schimba semnul unui numar. `opus(-5)` da `5`, iar
`-(x + y)` schimba semnul rezultatului din paranteza.

### Program 17 - pentru fiecare

Bucla `pentru fiecare` trece prin toate elementele unui tablou, unul
cate unul. Nu ai nevoie de un index.

```text
incepe
    intreg[] note = [8, 9, 10];
    intreg total = 0;

    pentru fiecare nota in note {
        afiseaza(nota);
        total = total + nota;
    }

    afiseaza(total);
sfarsit
```

Rezultat:

```text
8
9
10
27
```

Ce ai invatat: `pentru fiecare nota in note` pune pe rand fiecare
element din `note` in variabila `nota`. Variabila este o copie: daca o
modifici in bucla, tabloul ramane neschimbat. Poti folosi `pentru
fiecare` si pe tablouri cu mai multe dimensiuni sau pe tablouri de
texte. Poti amesteca numere intregi si numere cu zecimale in acelasi
tablou, de exemplu `[1, 2.5]`; tabloul devine automat de tip `real`.

## Exemple gata facute

In folderul `examples/` ai mai multe programe complete. Le poti compila
si rula la fel ca pe programele tale.

De exemplu:

```bash
./build-direct/rompp examples/clase.ro
./examples/clase.exe
```

Aici `examples/clase.ro` devine `examples/clase.exe`.

Fisiere utile din `examples/`:

```text
salut.ro              primul program
daca.ro               decizii
cat_timp.ro           bucla cat timp
functie.ro            functii
tipuri.ro             tipuri de date
clase.ro              clase cu metode
mostenire.ro          mostenire
tablouri.ro           tablouri dinamice
sabloane.ro           sabloane
sabloane_avansate.ro  sabloane cu tip explicit si verificari
pentru.ro            bucla pentru
pentru_fiecare.ro    bucla pentru fiecare element
citeste.ro            citire de la tastatura
matrice.ro            tablouri cu doua dimensiuni
avansat.ro            combinatii de instructiuni
importuri.ro          importarea altui fisier
```

## Cuvinte pe care le poti folosi

Acestea sunt cuvintele rezervate ale limbajului. Nu le folosi ca nume
pentru variabile sau functii.

```text
incepe
sfarsit
intreg
text
logic
real
nimic
afiseaza
citeste
daca
altfel
cat timp
pentru
fiecare
in
functie
returneaza
opreste
continua
adevarat
fals
si
sau
nu
structura
clasa
mosteneste
sablon
importa
```

Cateva cuvinte importante, pe scurt:

- `incepe` / `sfarsit` - unde incepe si unde se termina programul;
- `intreg` / `text` / `logic` / `real` - tipurile de valori;
- `afiseaza` - arata o valoare pe ecran;
- `citeste` - ia o valoare de la tastatura;
- `daca` / `altfel` - alege intre variante;
- `cat timp` / `pentru` / `pentru fiecare` - repeta instructiuni;
- `functie` / `returneaza` - creeaza o functie si da rezultatul ei;
- `opreste` / `continua` - controleaza o bucla;
- `adevarat` / `fals` - valorile de tip `logic`;
- `si` / `sau` / `nu` - operatii logice;
- `structura` / `clasa` / `mosteneste` - creeaza tipuri de date noi;
- `sablon` - creeaza functii sau clase care merg cu mai multe tipuri;
- `importa` - foloseste cod din alt fisier.

## Ce poate face rompp

`rompp` poate:

- pune numere in variabile, inclusiv numere negative (de exemplu `-5`);
- schimba semnul unui numar cu minus unar (de exemplu `-x` sau `-(a + b)`);
- pune cuvinte in variabile;
- pune adevarat sau fals in variabile;
- face calcule cu `+`, `-`, `*`, `/` si `%`;
- compara numere si texte;
- face decizii cu `daca`, `altfel` si `altfel daca`;
- repeta instructiuni cu `cat timp` si `pentru`;
- repeta instructiuni pentru fiecare element al unui tablou cu
  `pentru fiecare ... in ...`;
- sari peste pasi cu `continua` si opri bucla cu `opreste`;
- crea functii;
- citi date de la tastatura cu `citeste`;
- schimba tipul valorilor cu `text(...)`, `intreg(...)` si `real(...)`;
- crea tablouri simple si tablouri dinamice (`adauga`, `lungime`,
  `sterge`, `insereaza`, `goleste`, `ultimul`);
- crea tablouri cu mai multe dimensiuni;
- crea structuri;
- crea clase cu campuri si metode;
- crea clase care mostenesc alte clase;
- crea sabloane pentru functii si clase;
- chema sabloane scrivand tipul intre `<` si `>`, de exemplu
  `identitate<intreg>(5)`;
- verifica cerintele tipurilor din sabloane inainte de compilare (de
  exemplu `x * 2` cere numere);
- plia calculele cu valori constante (de exemplu `2 + 3 * 4` devine `14`)
  si scoate codul care nu se mai executa;
- simplifica expresii simple (de exemplu `x + 0` devine `x`, `x * 1`
  devine `x`, `nu nu x` devine `x`) si foloseste valorile constante
  pastrate in variabile pentru a plia mai mult cod;
- face automat un fisier executabil `.exe` cu numele fisierului tau (de
  exemplu `myprogram.ro` devine `myprogram.exe`);
- face fisiere `.exe` pentru Windows cu optiunea `--windows` (daca este
  instalat MinGW-w64);
- folosi backendul LLVM experimental cu `--backend=llvm` pentru programe
  simple cu numere, logica, texte, functii, bucle si pointeri, inclusiv
  indexarea pointerilor (necesita `clang++`);
- folosi pointeri si indexarea pointerilor (`p[i]`);
- importa alte fisiere;
- folosi comentarii;
- folosi recursivitate.

## Ce nu poate face rompp

`rompp` nu poate inca:

- mostenire multipla (o clasa are un singur parinte);
- conversii de tip pe valori sablon, de exemplu `intreg(x)` cand `x`
  este de tip `T`;
- verificarea cerintelor sablon prin functii generice intermediare (o
  functie `sablon` care apeleaza alta functie `sablon` cu `T`);
- optimizari complexe: de exemplu `x * 0` nu devine `0`, iar
  propagarea constantelor nu trece peste bucle, apeluri de functii sau
  ramuri care pot schimba variabilele;
- sa verifice datele citite de la tastatura sau textul convertit cu
  `intreg(...)` / `real(...)`: daca introduci un text care nu este
  numar, programul generat se poate opri cu eroare;
- sa foloseasca drept nume cuvinte rezervate din C++ (de exemplu `int`,
  `class`, `return`, `std` sau `main`);
- backendul LLVM experimental nu suporta inca tablouri, structuri,
  clase, sabloane, pointeri catre tablouri sau structuri, adresa unui
  pointer, afisarea pointerilor sau `pentru fiecare`.

## Ce optimizeaza rompp

Optimizarea nu schimba rezultatul programului tau. Doar face codul
generat mai scurt si mai rapid.

`rompp` poate:

- sa calculeze expresiile constante: `2 + 3 * 4` devine `14`, iar
  `"Sa" + "lut"` devine `"Salut"`;
- sa calculeze conversiile cu valori constante: `intreg(3.9)` devine
  `3`, `text(42)` devine `"42"`, iar `real(5)` devine `5.0`;
- sa simplifice expresii simple: `x + 0` devine `x`, `x * 1` devine `x`,
  `x - 0` devine `x`, `x / 1` devine `x`, `nu nu x` devine `x`, iar
  `x + ""` devine `x`;
- sa foloseasca valorile constante ale variabilelor in acelasi bloc:
  `intreg x = 5; afiseaza(x + 2);` poate deveni `afiseaza(7);`;
- sa scoata ramurile care nu se mai executa:
  `daca (adevarat) { ... }` sau `cat timp (fals) { ... }`;
- sa scoata codul scris dupa `returneaza`, `opreste` sau `continua`.

Ce nu face:

- nu schimba `x * 0` in `0`;
- nu schimba `x + 0.0` (pentru a pastra tipul `real`);
- nu trece cu constantele peste bucle, apeluri de functii sau ramuri
  care pot schimba variabilele;
- nu pliaza conversiile care ar putea schimba comportamentul la rulare
  (de exemplu `intreg("abc")`, `intreg("2147483648")` sau
  `real("1e999")`).

## Backendul LLVM experimental

Backendul implicit este C++17. Pentru programele care folosesc subsetul
suportat, `rompp` poate genera LLVM IR textual:

```bash
./build-direct/rompp program.ro --backend=llvm
```

Cerinte:

- `clang++` disponibil in `PATH`;
- `--backend=llvm` nu poate fi combinat cu `--windows`;
- fisierele temporare `<exe>.rompp.ll` si `<exe>.rompp_runtime.cpp` sunt
  sterse automat dupa compilare.

Suportat in prezent:

- tipuri: `intreg`, `real`, `logic` si `text`;
- functii cu parametri/return scalar sau `nimic`;
- instructiuni: declarari, atribuiri, `afiseaza`, `citeste` pentru
  `intreg`/`real`/`text`, `daca`/`altfel`, `cat timp`, `pentru`,
  `opreste`, `continua`;
- expresii numerice si logice, comparatii, apeluri de functii;
- conversii intre `intreg`, `real`, `logic` si `text`;
- operatii cu text: literale cu escapes, concatenare cu `+`, comparatii,
  afisare;
- pointeri catre valori simple, inclusiv `text`: `&x`, `*p`, `*p = ...`,
  `p == &x`, indexare `p[i]` si `p[i] = ...`.

Nu sunt inca suportate in backendul LLVM:

- tablouri, structuri, clase si sabloane;
- pointeri catre tablouri sau structuri, adresa unui pointer, afisarea
  pointerilor;
- `pentru fiecare`.

Pentru aceste constructii foloseste backendul C++ implicit, fara
`--backend=llvm`. Backendul LLVM foloseste un mic runtime C++17 standard
pentru operatiile cu text, generat automat in fisierul temporar
`<exe>.rompp_runtime.cpp`. Codul LLVM nu are inca mapare a liniilor `.ro`
pentru depanare.

## Cum functioneaza in spate

Nu trebuie sa intelegi aceasta parte pentru a folosi `rompp`.

```text
fisier .ro
  -> lexer (cuvintele)
  -> parser (arborele de sintaxa)
  -> analiza semantica (tipuri, scopuri, nume)
  -> optimizator AST
  -> backend C++17 (implicit)
       -> g++ -> executabil
  sau
  -> backend LLVM IR (--backend=llvm)
       -> clang++ + runtime text temporar -> executabil
```

Codul C++ generat pastreaza numarul liniei din fisierul `.ro`, iar
executabilul are simboluri de depanare. Asa, daca programul are o
problema, poti vedea mai usor linia din codul tau. Backendul LLVM
experimental nu are inca aceasta mapare pentru depanare.

## Teste

Daca vrei sa verifici ca totul functioneaza in folderul proiectului,
ruleaza:

```bash
sh tests/coverage_test.sh
```

Trebuie sa vezi la final:

```text
Acoperirea de linii este 100% pentru tot codul sursa.
```

Daca ai MinGW-w64 instalat, poti verifica si compilarea pentru Windows:

```bash
sh tests/windows_cross_test.sh ./build-direct/rompp
```

Daca ai instalat si Wine, testul ruleaza automat executabilul Windows
si verifica rezultatul lui. Trebuie sa vezi la final:

```text
Testul Windows cross-compile a trecut.
```

Pentru verificari cu sanitizatoare:

```bash
sh tests/sanitizers_test.sh
```

Trebuie sa vezi la final:

```text
Sanitizatoarele au trecut pentru toate testele.
```

Testul diferential compara versiunea optimizata cu versiunea fara
optimizator si backendul C++ cu backendul LLVM pe programe generate
determinist:

```bash
sh tests/differential_fuzz_test.sh
```

Trebuie sa vezi la final:

```text
intreg: OK
conversii: OK
real: OK
flux: OK
llvm: OK
Testul diferential optimizat vs fara optimizator a trecut.
```

Pentru un test complet al compilatorului (build strict GCC si Clang,
coverage, sanitizatoare, toate exemplele, toate cele 17 programe din
README si scenariile pentru `.exe` si `--windows`), ruleaza:

```bash
sh tests/full_test.sh
```

Trebuie sa vezi la final:

```text
Toate testele complete au trecut.
```

## Structura proiectului

```text
RO-PL/
|-- README.md
|-- PLAN.md
|-- CONTRIBUTING.md
|-- LICENSE
|-- CMakeLists.txt
|-- src/
|   |-- main.cpp
|   |-- lexer.hpp / lexer.cpp
|   |-- parser.hpp / parser.cpp
|   |-- semantic.hpp / semantic.cpp
|   |-- optimizer.hpp / optimizer.cpp
|   |-- codegen.hpp / codegen.cpp
|   `-- llvm_codegen.hpp / llvm_codegen.cpp
|-- tests/
|   |-- teste unitare C++
|   |-- driver_test.sh, integration_test.sh, input_integration_test.sh
|   |-- differential_fuzz_test.sh, windows_cross_test.sh
|   `-- coverage_test.sh, sanitizers_test.sh, full_test.sh
|-- examples/
|   `-- programe .ro gata de compilat
`-- .github/
    |-- copilot-instructions.md
    `-- workflows/ci.yml
```

## Contributii

Vezi [CONTRIBUTING.md](CONTRIBUTING.md). Inainte de a trimite modificari,
ruleaza `sh tests/full_test.sh` si pastreaza fisierele `.ro` si
documentatia in ASCII, fara diacritice.

## Licenta

Vezi [LICENSE](LICENSE).
