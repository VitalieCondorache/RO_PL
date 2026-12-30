# Planul compilatorului `rompp`

## Obiectiv

Construirea unui limbaj de programare pentru incepatori, cu instructiuni
in limba romana, scrise exclusiv cu caractere ASCII.

Primul POC va transforma:

```text
text sursa .ro
  -> tokenuri
  -> AST
  -> cod C++
  -> executabil nativ
```

Pentru prima versiune, backend-ul va genera cod C++ si va folosi `g++`.
LLVM va fi introdus numai dupa ce pipeline-ul complet functioneaza.

## Stare actuala

Compilatorul implementeaza toate etapele POC si extensiile majore:

- clase cu campuri si metode, mostenire simpla;
- tablouri dinamice si sabloane pentru functii si clase, cu apel
  explicit si verificarea cerintelor tipurilor;
- diagnostic cu linia sursa, indicator `^` si sugestii;
- simboluri de depanare (`#line` catre fisierele `.ro`, compilare cu `-g`);
- control de flux extins (`pentru`, `altfel daca`, `%`, `opreste`,
  `continua`);
- citire de la tastatura (`citeste`) si conversii de tip;
- optimizari AST (pliere constanta, identitati algebrice, dubla negatie,
  propagare constante locale si eliminare cod mort);
- verificare completa cu coverage 100% si sanitizatoare in CI.

Urmatorii pasi sunt marcati in sectiunea "Evolutii dupa POC".

## Principii pentru limbajul de invatare

- Sintaxa este simpla, consecventa si usor de citit.
- Cuvintele-cheie sunt in romana, dar folosesc numai caractere ASCII.
- Identificatorii folosesc numai litere ASCII, cifre si `_`.
- Fiecare concept nou este introdus in pasi mici.
- Erorile explica ce este gresit si cum poate fi reparat.
- Exemplele sunt scurte si arata intotdeauna rezultatul asteptat.
- Prima versiune nu introduce concepte avansate.

## Limbajul pentru primul POC

```text
incepe
    intreg x = 5;
    afiseaza(x + 2);
sfarsit
```

Rezultat:

```text
7
```

Functiile initiale:

- programul incepe cu `incepe` si se termina cu `sfarsit`
- declaratii de variabile intregi
- atribuire
- operatii `+`, `-`, `*`, `/`
- paranteze
- afisarea unei expresii
- o singura functie implicita, echivalentul lui `main`

Nu se implementeaza inca:

- functii definite de utilizator
- instructiuni `daca`/`altfel`
- bucle
- clase si obiecte
- pointeri
- sabloane
- importuri
- alocare dinamica
- tipuri diferite de `intreg`

## Cuvinte-cheie ASCII

Pentru POC:

```text
incepe
sfarsit
intreg
afiseaza
```

Pentru etapele urmatoare:

```text
daca
altfel
cat timp
functie
text
logic
real
adevarat
fals
```

Nu se folosesc diacritice in cuvintele-cheie, in identificatori sau in
exemplele limbajului.

## Structura proiectului

```text
RO-PL/
|-- PLAN.md
|-- CMakeLists.txt
|-- src/
|   |-- main.cpp
|   |-- lexer.hpp
|   |-- lexer.cpp
|   |-- parser.hpp
|   |-- parser.cpp
|   |-- ast.hpp
|   |-- semantic.hpp
|   |-- semantic.cpp
|   |-- codegen.hpp
|   `-- codegen.cpp
|-- tests/
|   |-- valid/
|   `-- invalid/
`-- examples/
    `-- salut.ro
```

## Pasi de implementare

### Pasul 1 - proiectul si build-ul

- [x] Crearea fisierului de plan
- [x] Crearea fisierului CMakeLists.txt
- [x] Verificarea configurarii proiectului cu CMake (ruleaza in CI)
- [x] Verificarea construirii directe cu g++
- [x] Crearea unui executabil minimal `rompp`

### Pasul 2 - tokenuri si lexer

- [x] Definirea `TipToken`
- [x] Definirea structurii `Token`
- [x] Recunoasterea cuvintelor-cheie ASCII
- [x] Recunoasterea identificatorilor si numerelor
- [x] Recunoasterea operatorilor si separatorilor
- [x] Pastrarea liniei si coloanei
- [x] Raportarea caracterelor necunoscute
- [x] Teste pentru lexer

### Pasul 3 - AST si parser

- [x] Definirea nodurilor AST
- [x] Analizarea programului
- [x] Analizarea declaratiilor
- [x] Analizarea atribuirilor
- [x] Analizarea expresiilor si precedenta
- [x] Analizarea instructiunii `afiseaza`
- [x] Raportarea erorilor de sintaxa cu pozitia
- [x] Teste pentru parser

### Pasul 4 - verificari semantice

- [x] Verificarea variabilelor nedeclarate
- [x] Verificarea redeclararii
- [x] Verificarea tipului intreg pentru expresii
- [x] Teste semantice valide si invalide

### Pasul 5 - generarea codului C++

- [x] Generarea include-urilor necesare
- [x] Generarea functiei `main`
- [x] Generarea declaratiilor si atribuirilor
- [x] Generarea expresiilor cu paranteze corecte
- [x] Generarea instructiunii de afisare
- [x] Teste pentru codul C++ generat

### Pasul 6 - driver-ul compilatorului

- [x] Citirea argumentelor din linia de comanda
- [x] Citirea fisierului sursa
- [x] Rularea lexerului, parserului si verificarilor
- [x] Scrierea unui fisier temporar `.cpp`
- [x] Apelarea `g++`
- [x] Generarea executabilului cu `-o`
- [x] Curatirea fisierelor temporare
- [x] Mesaje de eroare cu numele fisierului, linia si coloana

### Pasul 7 - demonstratia completa

- [x] Crearea exemplului `examples/salut.ro`
- [x] Compilarea exemplului cu `rompp`
- [x] Rularea executabilului
- [x] Verificarea rezultatului
- [x] Adaugarea testelor de integrare

### Pasul 8 - extinderi pentru invatare

- [x] Adaugarea instructiunii `daca`
- [x] Adaugarea ramurii `altfel`
- [x] Adaugarea buclei `cat timp`
- [x] Adaugarea tipului `text`
- [x] Adaugarea tipului `logic`
- [x] Adaugarea tipului `real`
- [x] Adaugarea functiilor simple
- [x] Adaugarea unor exemple explicate pas cu pas

### Pasul 9 - clase, mostenire, tablouri dinamice si sabloane

- [x] metode in clase (`functie` in clasa, apel `obiect.metoda()`)
- [x] mostenire simpla cu `mosteneste`
- [x] tablouri dinamice (`adauga`, `lungime`, `sterge`, `insereaza`,
  `goleste`, `ultimul`)
- [x] sabloane pentru functii si clase (`sablon T`, `Nume<intreg>`)

### Pasul 10 - experienta pentru incepatori

- [x] diagnostic cu linia sursa, indicator `^` si sugestii
  `poate ai vrut`
- [x] simboluri de depanare (`#line` catre fisierele `.ro`, compilare cu
  `-g`)
- [x] bucla `pentru`, lanturi `altfel daca`, operatorul `%`
- [x] instructiunile `opreste` si `continua`
- [x] citirea de la tastatura cu `citeste`
- [x] conversii de tip `text(...)`, `intreg(...)`, `real(...)`
- [x] apel explicit de sabloane (`identitate<intreg>(5)`) si
  verificarea cerintelor tipurilor din sabloane inainte de compilare
- [x] optimizari AST simple (pliere constanta, ramuri constante si
  eliminare cod mort)
- [x] optimizari AST avansate (identitati algebrice, dubla negatie,
  propagare constante locale)
- [x] plierea conversiilor constante in optimizator (`intreg(3.9)`,
  `text(42)`, `real(5)`)
- [x] liste numerice mixte (`[1, 2.5]`) promovate la `real`
- [x] numere negative si minus unar (`-5`, `-x`, `-(a + b)`)
- [x] audit de robustete: numere mari fara exceptii, limita de
  imbricare, BOM UTF-8, nume rezervate C++
- [x] comanda simpla `rompp myprogram.ro` care creeaza automat
  `myprogram.exe`
- [x] suport pentru fisiere `.exe` Windows cu `--windows` si MinGW-w64
- [x] test complet end-to-end (`tests/full_test.sh`)
- [x] CI: test complet + verificare reala `.exe` Windows cu MinGW-w64
- [x] job de sanitizatoare in CI
- [x] test diferential optimizat vs fara optimizator in CI
- [x] rularea executabilului Windows sub Wine in CI

## Gramatica initiala

```text
Program       := "incepe" Instructiune* "sfarsit"
Instructiune  := Declarare | Afisare
Declarare     := "intreg" Identificator "=" Expresie ";"
Afisare       := "afiseaza" "(" Expresie ")" ";"
Expresie      := Termen (("+" | "-") Termen)*
Termen        := Factor (("*" | "/") Factor)*
Factor        := Numar | Identificator | "(" Expresie ")"
```

## Exemple pentru incepatori

### Exemplul 1 - afisarea unui numar

```text
incepe
    afiseaza(42);
sfarsit
```

Rezultat:

```text
42
```

### Exemplul 2 - calcul simplu

```text
incepe
    intreg x = 5;
    afiseaza(x + 2);
sfarsit
```

Rezultat:

```text
7
```

### Exemplul 3 - paranteze

```text
incepe
    intreg x = 2;
    afiseaza((x + 3) * 4);
sfarsit
```

Rezultat:

```text
20
```

## Mesaje de eroare pentru incepatori

Erorile trebuie sa fie scurte, clare si actionabile.

Exemplu:

```text
exemplu.ro:3:7: eroare: lipseste ';' la sfarsitul instructiunii
```

Mesajele trebuie sa:

- indice linia si coloana
- spuna ce a fost asteptat
- evite jargonul tehnic unde este posibil
- ofere un exemplu atunci cand problema este neclara

## Criteriul de acceptare pentru POC

POC-ul este terminat atunci cand comanda:

```text
rompp examples/salut.ro -o salut
```

produce un executabil care afiseaza:

```text
7
```

si cand erorile de sintaxa sau semantice indica fisierul, linia si coloana.

## Evolutii dupa POC

- [ ] 1. Inlocuirea backendului C++ cu LLVM IR.
  - [x] 1a. Backend LLVM IR experimental (`--backend=llvm`) pentru
    `intreg`, `real`, `logic`, functii, `daca`, `cat timp`, `pentru`,
    `opreste` si `continua`.
  - [x] 1b. Conversii intre `intreg`, `real` si `logic` si `citeste`
    pentru `intreg` si `real` in backendul LLVM.
  - [x] 1c. Pointeri catre valori scalare (`&x`, `*p`, `*p = ...`,
    parametri/rezultate pointer si comparatii `==`/`!=`).
  - [x] 1d. Suport pentru `text` in backendul LLVM (literale, variabile,
    concatenare, comparatii, conversii, `citeste`, afisare si pointeri
    catre text) folosind un mic runtime C++ standard.
  - [x] 1e. Indexarea pointerilor scalari in backendul LLVM (`p[i]`,
    `p[i] = ...`, `&p[i]`, inclusiv pointeri catre `text`).
  - [ ] 1f. Extinderea backendului LLVM la tablouri, structuri, clase,
    sabloane, pointeri catre tablouri/structuri si `pentru fiecare`.
  - [ ] 1g. Inlocuirea completa a backendului C++ si eliminarea lui.
- [x] 2. Adaugarea instructiunilor `daca`/`altfel`.
- [x] 3. Adaugarea buclelor `cat timp`.
- [x] 4. Adaugarea functiilor.
- [x] 5. Adaugarea tipurilor `text`, `logic` si `real`.
- [x] 6. Imbunatatirea diagnosticului si recuperarii dupa erori.
- [x] 7. Adaugarea simbolurilor de depanare.
- [x] 8. Adaugarea optimizarilor AST simple (pliere constanta, ramuri
  constante si eliminare cod mort).
- [ ] 9. Adaugarea unui linker si a unui format propriu de obiect.
- [x] 10. Tablouri cu mai multe dimensiuni (`intreg[][]`).
- [x] 11. Apel explicit de sabloane (`functie<intreg>(...)`) si
  verificarea tipurilor din sabloane.
- [x] 12. Bucla `pentru fiecare` peste tablouri.
