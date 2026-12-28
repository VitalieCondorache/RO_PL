# rompp - invata sa faci programe

`rompp` este un program care citeste cod in limba romana si face un
program pe calculator.

In acest README:

- folosim cuvinte mici;
- aratam fiecare pas;
- aratam ce trebuie sa vezi;
- nu folosim cuvinte grele.

## Ce vei face

Vei face trei lucruri:

```text
1. Scrii cod in fisierul program.ro.
2. Compileaza codul.
3. Rulezi programul.
```

## Ce trebuie sa ai

Ai nevoie de:

1. Visual Studio Code;
2. folderul `RO-PL`;
3. un terminal in VS Code;
4. programul `g++`.

Nu ai nevoie de:

- CMake;
- extensii;
- cunostinte de C++;
- cunostinte despre compilatoare.

## Pasul 1 - deschide folderul

1. Deschide Visual Studio Code.
2. Apasa **File**.
3. Apasa **Open Folder**.
4. Alege folderul `RO-PL`.
5. Apasa **Terminal**.
6. Apasa **New Terminal**.

Acum ai un terminal in partea de jos.

## Pasul 2 - verifica g++

Scrie in terminal:

```bash
g++ --version
```

Apasa **Enter**.

Daca vezi un numar de versiune, este bine.

Daca vezi:

```text
command not found
```

atunci `g++` nu este instalat. Instaleaza `g++`, inchide VS Code,
deschide din nou VS Code si repeta pasul.

## Pasul 3 - fa compilatorul rompp

Scrie in terminal:

```bash
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp \
    -o build-direct/rompp
```

Apasa **Enter**.

Daca nu vezi nicio eroare, ai reusit.

Verifica ca exista acest fisier:

```text
build-direct/rompp
```

## Pasul 4 - fa primul fisier

In VS Code:

1. Apasa **File**.
2. Apasa **New File**.
3. Scrie exact:

```text
incepe
    intreg x = 5;
    afiseaza(x + 2);
sfarsit
```

4. Apasa **File**.
5. Apasa **Save**.
6. Scrie numele:

```text
program.ro
```

7. Salveaza fisierul in folderul `RO-PL`.

Important:

- scrie `incepe` la inceput;
- scrie `sfarsit` la sfarsit;
- pune `;` la sfarsitul instructiunilor;
- nu folosi diacritice.

## Pasul 5 - compileaza

Scrie in terminal:

```bash
./build-direct/rompp program.ro -o program
```

Apasa **Enter**.

Ce inseamna:

```text
./build-direct/rompp  -> foloseste compilatorul
program.ro            -> citeste acest fisier
-o program            -> face fisierul program
```

Daca nu vezi nicio eroare, ai reusit.

## Pasul 6 - ruleaza

Scrie in terminal:

```bash
./program
```

Apasa **Enter**.

Trebuie sa vezi:

```text
7
```

Acum ai facut primul program.

## Daca nu merge

Nu te speria. Citeste eroarea.

### Eroarea spune ca lipseste `;`

Gresit:

```text
afiseaza(1)
```

Corect:

```text
afiseaza(1);
```

Pune `;` la sfarsit.

### Eroarea spune ca lipseste `)`

Gresit:

```text
afiseaza(1;
```

Corect:

```text
afiseaza(1);
```

Pune `)` inainte de `;`.

### Eroarea spune ca lipseste `}`

Verifica daca ai scris `sfarsit` la sfarsitul programului.

### Eroarea spune ca variabila nu este declarata

Gresit:

```text
afiseaza(x);
```

Corect:

```text
intreg x = 5;
afiseaza(x);
```

Mai intai spune ce tip are variabila.

### Eroarea spune ca tipul nu este bun

Gresit:

```text
intreg x = "Ana";
```

Corect:

```text
text x = "Ana";
```

Foloseste tipul potrivit:

```text
intreg -> numar intreg
text   -> cuvinte
logic  -> adevarat sau fals
real   -> numar cu virgula
```

## Cum arata o eroare

Cand ceva nu este scris corect, rompp arata:

- fisierul;
- linia si coloana;
- ce este gresit;
- linia de cod si un semn `^` sub locul gresit.

Uneori primesti si o sugestie.

Exemplu:

```text
program.ro:3:14: eroare: variabila 'totl' nu este declarata; poate ai vrut 'total'
    afiseaza(totl);
             ^
```

## Ruleaza din nou dupa modificare

1. Deschide `program.ro`.
2. Schimba codul.
3. Salveaza cu **Ctrl+S** sau **Cmd+S**.
4. Scrie:

```bash
./build-direct/rompp program.ro -o program
```

5. Scrie:

```bash
./program
```

Nu trebuie sa stergi programul vechi. Comanda noua il inlocuieste.

## Incearca aceste programe

### Program 1 - afiseaza un numar

```text
incepe
    afiseaza(42);
sfarsit
```

Rezultat:

```text
42
```

### Program 2 - aduna doua numere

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

### Program 3 - afiseaza cuvinte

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

### Program 4 - ia o decizie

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

### Program 5 - repeta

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

### Program 6 - functie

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

In folderul `examples/` ai si programe gata facute pentru lucrurile noi:
`clase.ro`, `mostenire.ro`, `tablouri.ro` si `sabloane.ro`.

### Program 7 - clasa cu metode

O clasa poate avea campuri si metode.

O metoda se scrie cu `functie` in interiorul clasei.

In metoda poti folosi direct numele campurilor.

O metoda se cheama cu `obiect.metoda()`.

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

### Program 8 - mostenire

O clasa poate mosteni o alta clasa cu `mosteneste`.

Clasa copil primeste campurile si metodele parintelui.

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

### Program 9 - tablou dinamic

Un tablou dinamic poate creste si se poate micsora.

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

Ai grija: nu chema `sterge()` sau `ultimul()` cand tabloul este gol.

### Program 10 - sablon

Un sablon este o functie sau o clasa care merge cu orice tip.

Scrie `sablon T` inainte de `functie` sau de `clasa`.

Cand folosesti o clasa sablon, scrie tipul intre `<` si `>`, de exemplu
`Cutie<intreg>`.

Poti scrie tipul intre `<` si `>` si cand apelezi o functie sablon, de
exemplu `identitate<intreg>(5)`.

Daca o operatie nu se potriveste cu tipul cerut, rompp te anunta inainte
de compilare. De exemplu, o functie care foloseste `*` cere numere, iar
una care scrie `x.nume` cere o structura cu campul `nume`.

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

### Program 11 - bucla pentru

Bucla `pentru` are trei parti: pornirea, conditia si pasul.

`continua` sare la pasul urmator.

`opreste` iese din bucla.

Semnul `%` este restul impartirii.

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

### Program 12 - altfel daca

Poti lega mai multe verificari cu `altfel daca`.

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

### Program 13 - citeste de la tastatura

Poti citi valori de la tastatura cu `citeste`.

Scrie numele variabilei dupa `citeste`.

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

### Program 15 - tablou cu doua dimensiuni

Un tablou poate avea mai multe dimensiuni.

Scrie cate un `[]` pentru fiecare dimensiune, de exemplu `intreg[][]`.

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

## Cuvinte pe care le poti folosi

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

## Ce poate face rompp

rompp poate:

- pune numere in variabile;
- pune cuvinte in variabile;
- pune adevarat sau fals in variabile;
- face calcule cu `+`, `-`, `*`, `/` si `%`;
- compara numere;
- face decizii cu `daca`, `altfel` si `altfel daca`;
- repeta instructiuni cu `cat timp` si `pentru`;
- sari peste pasi cu `continua` si opri bucla cu `opreste`;
- crea functii;
- citi date de la tastatura cu `citeste`;
- schimba tipul valorilor cu `text(...)`, `intreg(...)` si `real(...)`;
- crea tablouri;
- crea tablouri dinamice (`adauga`, `lungime`, `sterge`, `insereaza`,
  `goleste`, `ultimul`);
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
- folosi pointeri;
- importa alte fisiere;
- folosi comentarii;
- folosi recursivitate.

## Ce nu poate face rompp

rompp nu poate inca:

- mostenire multipla (o clasa are un singur parinte);
- conversii de tip pe valori sablon, de exemplu `intreg(x)` cand `x`
  este de tip `T`;
- verificarea cerintelor sablon prin functii generice intermediare (o
  functie `sablon` care apeleaza alta functie `sablon` cu `T`);
- optimizari complexe: de exemplu `x + 0` sau `x * 1` raman neschimbate.

## Cum functioneaza in spate

Nu trebuie sa intelegi aceasta parte pentru a folosi rompp.

```text
fisier .ro
  -> citeste cuvintele
  -> face un arbore
  -> verifica erorile
  -> optimizeaza arborele
  -> face cod C++
  -> foloseste g++
  -> face executabilul
```

Codul C++ generat pastreaza numarul liniei din fisierul `.ro`, iar
executabilul are simboluri de depanare.

## Teste

Pentru a testa tot proiectul:

```bash
sh tests/coverage_test.sh
```

Trebuie sa vezi:

```text
Acoperirea de linii este 100% pentru tot codul sursa.
```

Pentru verificari cu sanitizatoare:

```bash
sh tests/sanitizers_test.sh
```

Trebuie sa vezi:

```text
Sanitizatoarele au trecut pentru toate testele.
```

## Structura proiectului

```text
RO-PL/
|-- README.md
|-- CMakeLists.txt
|-- src/
|   `-- codul compilatorului
|-- tests/
|   `-- testele proiectului
|-- examples/
|   `-- programe de exemplu
`-- build-direct/
    `-- compilatorul rompp
```

## Contributii

Vezi [CONTRIBUTING.md](CONTRIBUTING.md).

## Licenta

Vezi [LICENSE](LICENSE).
