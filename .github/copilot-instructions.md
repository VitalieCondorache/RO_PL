# Copilot instructions for `rompp`

`rompp` is an experimental compiler for a beginner-friendly programming
language with Romanian ASCII-only keywords. The compiler is written in
C++17 and compiles `.ro` sources to C++17, then invokes `g++` to produce
a native executable.

Pipeline: `.ro` file -> lexer -> parser -> AST -> semantic checks ->
C++ code generation -> `g++` -> executable.

These instructions are mandatory for every change in this repository.

## Strict rules (always apply)

These five rules are strict, global rules. They override any other
guidance and must be respected in every change.

1. **No diacritics in the `.ro` language.** Never use diacritics in the
   keywords of the `.ro` language or anywhere in the language surface
   (keywords, error messages, suggestions, examples, README). The entire
   source language and all user-facing text stay ASCII-only.
2. **C++17 without external dependencies.** All C++ code must be C++17
   and must not use external dependencies; the C++ standard library is
   the only allowed dependency.
3. **`const` correctness in lexer and parser.** Functions in
   `src/lexer.{hpp,cpp}` and `src/parser.{hpp,cpp}` must be marked
   `const` whenever they do not modify object state.
4. **Codegen functions require tests.** Every new function in codegen
   (`src/codegen.{hpp,cpp}`) must have a test in `tests/` that exercises
   it, including its error or fallback branches.
5. **No `using namespace std;` in headers.** Never write
   `using namespace std;` in header files (`*.hpp`). Use explicit `std::`
   qualification; doing the same in `.cpp` files is preferred.

## Required verification commands

Run these before declaring any task finished. All must pass.

```bash
# 1. Direct build (must be warning-free)
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp \
    -o build-direct/rompp

# 2. End-to-end smoke test (must print 7)
./build-direct/rompp examples/salut.ro -o build-direct/salut
./build-direct/salut

# 3. Full test suite + 100% line coverage (mandatory)
sh tests/coverage_test.sh
# Required last line:
# Acoperirea de linii este 100% pentru tot codul sursa.

# 4. Sanitizers (ASan + UBSan) for all tests, driver and key examples
sh tests/sanitizers_test.sh
# Required last line:
# Sanitizatoarele au trecut pentru toate testele.

# 5. Whitespace / patch hygiene
git diff --check
```

When CMake is available (also used by GitHub Actions CI):

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
sh tests/coverage_test.sh
```

## Repository layout

- `src/main.cpp`: driver (CLI `rompp file.ro -o exe`, import expansion,
  error reporting with source snippet and caret, runs `g++ -std=c++17 -g`).
- `src/lexer.{hpp,cpp}`: tokenizer (`TipToken`, `Token`, positions).
- `src/ast.hpp`: all AST node types (`Expresie*`, `Instructiune` nodes,
  `TipValoare`, `Structura`, `Functie`, `Program`).
- `src/parser.{hpp,cpp}`: recursive-descent parser, precedence, error
  recovery, scope-independent syntax checks (e.g. `opreste`/`continua`
  only inside loops, `returneaza` only inside functions).
- `src/semantic.{hpp,cpp}`: type/scope/member/overload-free name checks,
  template deduction, inheritance validation, Levenshtein suggestions.
- `src/codegen.{hpp,cpp}`: C++17 backend, `#line` mapping to `.ro`
  sources, struct ordering (bases and field dependencies first).
- `tests/*_test.cpp`: unit tests per stage; `tests/driver_test.sh`,
  `tests/integration_test.sh`, `tests/input_integration_test.sh`: shell
  tests; `tests/coverage_test.sh`: canonical full verification;
  `tests/sanitizers_test.sh`: ASan + UBSan run of all tests and examples.
- `examples/*.ro`: user-facing examples, each wired into
  `tests/coverage_test.sh` and `CMakeLists.txt` integration tests.
- `README.md`: beginner guide in Romanian (ASCII only, no diacritics).

## Non-negotiable engineering rules

- Use C++17 only. Code must compile with zero warnings under
  `-Wall -Wextra -Wpedantic` (both GCC and Clang).
- Do not add external dependencies. Standard library only.
- Keep the language surface Romanian without diacritics (keywords, error
  messages, suggestions, examples, README). Identifiers are ASCII only.
- Every diagnostic must carry file, line and column. Preserve the existing
  output shape: `file:line:col: eroare: <message>` followed by the source
  line and a `^` caret; suggestions use `; poate ai vrut '<name>'`.
- Never break existing behavior or existing tests. Never delete tests.
  If a new keyword or feature invalidates an old test identifier (as
  happened when `citeste` became a keyword), rename the identifier in the
  test and keep the test coverage intact.
- Line coverage must remain exactly 100% for every `src/*.cpp` file
  (`lexer`, `parser`, `semantic`, `codegen`, `main`). Every new line,
  including error paths and malformed-syntax branches, must be exercised
  by tests.
- Every behavior change requires tests in the same change:
  - unit tests in a dedicated `tests/<feature>_test.cpp` (or additions to
    the matching existing test file);
  - register new test binaries in `tests/coverage_test.sh`,
    `tests/sanitizers_test.sh` AND `CMakeLists.txt` (`add_executable` +
    `add_test`);
  - user-visible features require an `examples/<name>.ro` plus an
    integration test in `tests/coverage_test.sh`, `CMakeLists.txt` and
    the sanitizer script;
  - codegen changes must be verified by compiling and running a real
    example through the driver, not only by string assertions.
- Do not add dead code, unused helpers, hidden defaults, broad `catch (...)`
  blocks, or unsafe casts. No `reinterpret_cast` unless unavoidable and
  documented.
- Do not commit generated artifacts: `build-direct/`, executables,
  `*.rompp.cpp`, `.dSYM` bundles, coverage output.
- Do not add plan/notes files (e.g. `codex.md` is local-only and ignored).
  Update `README.md` only for user-visible changes and keep it ASCII-only
  with balanced code fences.
- Preserve the dependency direction: `lexer` and `parser` know nothing
  about semantic types; `semantic` and `codegen` operate on the AST;
  `main.cpp` orchestrates the pipeline. Do not move logic between stages
  without a clear reason.

## Coding conventions

- Naming mirrors the existing code (Romanian domain language):
  - tokens/types: `TipToken`, `TipData`, `TipValoare`;
  - AST nodes: `Expresie*`, `Instructiune` subclasses (`Daca`, `Pentru`,
    `Citeste`, `ExpresieConversie`, ...);
  - parser methods: `parseazaX`; semantic methods: `verificaX`, `cautaX`,
    `sugestie`, `substituieSabloane`; codegen methods: `genereazaX`,
    `numeX`, `emiteX`, `escapaX`;
  - classes/structs PascalCase; functions/methods lowerCamelCase; class
    data members end with `_` (`sabloaneCurente_`, `adancimeBucla_`);
    locals lowerCamelCase; enum values PascalCase.
- Formatting: 4 spaces, no tabs, braces on the same line as in existing
  files, wrap near 80 columns. Keep diffs minimal; never reformat
  unrelated code.
- Comments: avoid unnecessary comments; code must be self-explanatory.
  All user-facing strings remain Romanian without diacritics.
- Error messages: reuse existing phrasing patterns (`se astepta ...`,
  `lipseste ';' la sfarsitul instructiunii`,
  `variabila 'x' nu este declarata`,
  `structura 'X' nu contine membrul 'Y'`), lowercase start, no trailing
  period, with line/column positions. Add Levenshtein suggestions where
  similar diagnostics already do.
- Parser recovery: use `sincronizeaza()` and its stop-token list; when
  adding a statement keyword, add it to the stop-token list too.
- Tests use a plain `main()` with a `verifica(bool, message)` helper and
  no external framework. Codegen assertions either match exact output or
  search for substrings with `std::string::npos`.

## AST annotation contract (semantic -> codegen)

In the real pipeline semantic always runs before codegen. Codegen relies
on mutable annotations set by `VerificatorSemantic`; in tests that assert
generated C++ for these features, run semantic first:

- `ExpresieApelMetoda::tablou`: true for built-in array methods
  (`adauga`, `lungime`, `sterge`, `insereaza`, `goleste`, `ultimul`).
- `ExpresieApelFunctie::argumenteSablon`: deduced explicit template
  arguments emitted for generic function calls.
- `Citeste::esteText`: true when reading a `text` variable (emits
  `std::getline(std::cin >> std::ws, name)`); otherwise `std::cin >> name`.
- `ExpresieConversie::sursaTip`: source type recorded for conversion
  codegen (`std::to_string`, `static_cast`, `std::stoi`/`std::stod`,
  logic ternaries, `std::ostringstream` for real-to-text).

If new semantic knowledge is needed by codegen, add a mutable annotation
on the AST node, set it in semantic, and cover both default and annotated
paths in tests.

## Language reference (keep `README.md` in sync)

- Keywords: `incepe`, `sfarsit`, `intreg`, `text`, `logic`, `real`,
  `nimic`, `afiseaza`, `citeste`, `daca`, `altfel`, `cat timp`, `pentru`,
  `functie`, `returneaza`, `opreste`, `continua`, `adevarat`, `fals`,
  `si`, `sau`, `nu`, `structura`, `clasa`, `mosteneste`, `sablon`,
  `importa`.
- Preserved features: imports, functions and recursion, structs/classes
  with fields and methods, single inheritance with value/pointer upcasts,
  dynamic arrays (`std::vector`) with built-in methods, multidimensional
  arrays such as `intreg[][]` (nested `std::vector`), function/class
  templates with deduction and explicit generated template arguments,
  `pentru (init; conditie; pas)`, `altfel daca`, integer-only `%`,
  loop-only `opreste`/`continua`, `citeste` for `intreg`/`real`/`text`,
  conversions `text(x)`, `intreg(x)`, `real(x)`, friendly diagnostics
  with source snippet and suggestions, `#line` mapping and `-g` debug
  symbols. An empty array literal `[]` is compatible with any array type
  because its element type is `TipData::Necunoscut` with one array
  dimension.
- Documented limitations (do not contradict or silently change): single
  inheritance only; template classes cannot inherit or be inherited; no
  user-written explicit template call syntax; template bodies are
  type-checked loosely and validated by `g++` at instantiation; runtime
  bounds/parse errors are unchecked, like raw indexing.

## Workflow for every change

1. Read the relevant pipeline stages and existing tests before editing.
2. Implement the smallest coherent change; keep existing APIs stable
   where possible.
3. Add or update tests (unit, integration/example, coverage script,
   `CMakeLists.txt`) and update `README.md` for user-visible behavior.
4. Run the full verification commands above: warning-free build, coverage
   script with 100% line coverage, sanitizers on affected tests/driver,
   `git diff --check`.
5. Probe end-to-end: compile and run at least one relevant `.ro` example
   through `./build-direct/rompp`; when README programs change, verify
   every documented program still compiles and matches its listed output.
6. Git: work on a dedicated branch with a human-readable name
   (`feature/...`, `fix/...`, `docs/...`). Commit subjects are short
   imperative English sentences matching history (for example
   `Add keyboard input and type conversions`). Author and committer must
   be the human developer identity, never a bot. Merge into `main` only
   after every check passes; never force-push shared branches.

## Definition of done

- [ ] Requirement implemented with no regressions.
- [ ] Unit tests added/updated and registered in `tests/coverage_test.sh`,
      `tests/sanitizers_test.sh` and `CMakeLists.txt`.
- [ ] `sh tests/coverage_test.sh` ends with the 100% coverage message.
- [ ] `sh tests/sanitizers_test.sh` ends with its success message.
- [ ] Zero compiler warnings; `git diff --check` clean.
- [ ] `README.md` updated for user-visible changes; all README programs
      verified end-to-end.
- [ ] No generated files or unrelated edits committed.

