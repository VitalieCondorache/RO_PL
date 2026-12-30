# Copilot instructions for `rompp`

`rompp` is an experimental compiler for a beginner-friendly programming
language with Romanian ASCII-only keywords. The compiler is written in
C++17 and compiles `.ro` sources to C++17, then invokes `g++` to produce
a native executable.

Pipeline: `.ro` file -> lexer -> parser -> AST -> semantic checks ->
AST optimizations -> C++ code generation -> `g++` -> executable.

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

## Additional strict rules (always apply)

### Pipeline, driver and ownership

- **Single error channel.** `lexer`, `parser`, `semantic`, `optimizer`
  and `codegen` must never write to `stdout`/`stderr` and never terminate
  the process; they collect diagnostics in `erori_` and expose them via
  `erori()`. Only `main.cpp` prints diagnostics and chooses exit codes.
- **No exceptions, no manual memory.** Do not use `throw`/`try`/`catch`,
  `new`/`delete`, or owning raw pointers in `src/`. Use
  `std::unique_ptr` with `std::make_unique`, `std::optional`, and error
  vectors.
- **Process execution only in the driver.** `std::system` is allowed
  only in `src/main.cpp`, and every user-controlled path must pass
  through `citez()` quoting. Never build shell commands from unquoted
  strings or spawn processes from other components.
- **One-way dependencies.** `lexer` and `parser` must not include
  semantic, optimizer or codegen headers; `semantic`, `optimizer`,
  `codegen` and `llvm_codegen` depend only on `ast.hpp` and their own
  header; `codegen` must never include `parser.hpp`, `semantic.hpp` or
  `optimizer.hpp`; `main.cpp` is the only orchestrator.
- **`OptimizatorAST` is stateless and runs after semantic.** Semantic runs
  before optimization, and codegen runs after it; the optimizer must keep
  mutable semantic annotations intact (template arguments, array method
  flags, conversion source types, `Citeste::esteText`) and must preserve
  expression types when replacing nodes with folded literals. It must not
  fold integer overflow, division/modulo by zero, or non-finite reals.
- **`GeneratorCod` is stateless.** Every method of `GeneratorCod` must
  stay `const`; it has no data members. Pass everything needed (AST,
  origin lines) as parameters.
- **`GeneratorCodLLVM` is stateless and experimental.** It emits textual
  LLVM IR only for the scalar subset (`intreg`, `real`, `logic`, `text`),
  functions with scalar parameters/return or `nimic`, assignments,
  `afiseaza`, `citeste` for `intreg`/`real`/`text`, `daca`, `cat timp`,
  `pentru`, `opreste`, `continua`, arithmetic/comparisons/logic, text
  literals/concatenation/comparisons/printing, function calls, scalar
  conversions between `intreg`/`real`/`logic`/`text`, and pointers to
  scalar values including `text` (`&x`, `*p`, `*p = ...`, pointer
  parameters/returns, pointer indexing `p[i]` / `p[i] = ...` / `&p[i]`
  and `==`/`!=` pointer comparisons; printing pointers and `&p` are
  rejected); unsupported constructs return friendly
  `RezultatLLVM::erori` and main prints them
  through the single error channel. It never writes to streams or
  executes processes. Text operations call a small embedded C++17
  standard-library runtime (`sursaRuntimeLLVM()`) compiled together with
  the generated IR; its read-only string values are tracked and freed at
  process exit. The runtime source uses only C++17 stdlib and mirrors
  C++ backend formatting and `std::stoi`/`std::stod` behavior. The
  default C++ backend stays unchanged and `--backend=llvm` cannot be
  combined with `--windows`; LLVM debug line mapping is not implemented
  yet.
- **Driver contract is stable.** CLI supports `rompp <file.ro>` (creates
  `<file>.exe` next to the source by replacing its extension),
  `rompp <file.ro> -o <exe>`, the optional `--backend=cpp` (default) or
  `--backend=llvm` flag, and the optional `--windows` flag in any
  position after the source (uses `x86_64-w64-mingw32-g++` from `PATH`
  with `-static` to build a Windows `.exe`; missing MinGW-w64 produces a
  clear error). `--backend=llvm` is experimental, invokes `clang++
  -Wno-override-module` on temporary `<exe>.rompp.ll` and
  `<exe>.rompp_runtime.cpp` files (the embedded text runtime), rejects
  `--windows` and requires `clang++` in `PATH` with a clear error if
  missing. Every failure exits with code 1; temporary `.rompp.cpp` /
  `.rompp.ll` / `.rompp_runtime.cpp` files are always removed; import
  expansion keeps the depth limit of 20 and the line-origin mapping;
  diagnostics stages run in order: lexer, parser, semantic (and LLVM
  generation errors before invoking `clang++`). Driver tests simulate
  MinGW and a failing `clang++` with fake executables in `PATH`; CI
  installs Clang (including `clang++`) for the LLVM backend tests.

### Language evolution invariants

- **New keyword checklist.** Adding a keyword requires updating
  `TipToken`, `tipCuvantCheie` in the lexer, the parser synchronization
  stop-token list, the `README.md` keyword list, and the language
  reference in this file. Never delete a test that breaks; rename the
  colliding test identifier instead.
- **New AST node checklist.** Every new `Instructiune`/`Expresie` node
  must be handled in semantic (`verificaInstructiune`/`verificaExpresie`)
  and in codegen (`genereazaInstructiune`/`genereazaExpresie`), and
  covered by valid and error tests. Statement codegen must call
  `emiteOrigine(...)` with its `Pozitie` so `#line` mapping stays
  complete.
- **Lexer/parser robustness invariants.** The lexer skips a leading
  UTF-8 BOM without changing line/column positions and rejects C++
  reserved identifiers (keywords plus `std`, `main`, `NULL`) with a
  lexical error. Numeric literals are parsed without `std::stoi`/
  `std::stod` or exceptions: integer/real overflow produces friendly
  parser errors (`numarul intreg este prea mare`,
  `numarul real este prea mare`), and `-2147483648` is accepted as the
  minimum integer literal. Expression nesting (parentheses/unary minus)
  and block nesting are capped at 256 with friendly errors
  (`expresiile sunt prea adanc imbricate`,
  `codul este prea adanc imbricat`), never stack overflow.
- **Annotation and aggregate-init contract.** Semantic data needed by
  codegen lives only in `mutable` AST fields documented in the AST
  annotation contract. Every new field on AST nodes and `TipValoare`
  must have a default member initializer so aggregate initialization
  stays free of `-Wmissing-field-initializers` warnings.
- **Type-system invariants.** Compatibility rules stay explicit and
  centralized: `TipData::Necunoscut` matches anything, `real` accepts
  `intreg`, derived-to-base compatibility applies only to values or
  pointers with equal flags, and arrays must match element type and
  `dimensiuniTablou`. Scalar numeric array literals promote an initial
  `intreg` element type to `real` when a later element is `real` (for
  example `[1, 2.5]` is `real[]`); nested arrays and template types are
  not promoted by this rule. Lookups use `cautaCamp`, `cautaMetoda`,
  `tipVariabila`, `substituieSabloane`; never add ad-hoc map scans. Any
  new `VerificatorSemantic` state member must be reset in `verifica()`.
- **Diagnostics are a stable API.** Never change existing message
  fragments, the suggestion suffix `; poate ai vrut '<name>'`, or the
  `file:line:col: eroare:` format without deliberately updating every
  asserting test. Messages stay Romanian ASCII, lowercase start, no
  trailing period, identifiers in single quotes; collect all errors when
  the stage supports recovery.
- **Suggestions are deterministic.** Sort candidate names before
  Levenshtein matching; keep thresholds: 1 for names of length at most 3,
  2 otherwise.

### Codegen invariants

- **Fixed generated prelude.** Generated C++ includes are exactly
  `<iostream>`, `<sstream>`, `<string>`, `<vector>`, in that order.
  Changing or reordering includes requires updating exact-output tests
  (`tests/codegen_test.cpp`, `tests/class_methods_test.cpp`) and
  re-running examples.
- **Valid C++17 output, proven end-to-end.** Every codegen change must
  be validated by compiling and running a real `.ro` example through the
  driver, not only by string assertions. Parenthesize generated
  subexpressions when precedence is not obvious; use immediately invoked
  lambdas only when single evaluation requires it.
- **Topological struct ordering stays.** Base classes and
  field/template-argument dependencies are emitted before dependents;
  the cycle fallback remains deterministic.
- **No identifier mangling.** Codegen emits user identifiers verbatim;
  collision handling belongs in semantic diagnostics, never in ad-hoc
  codegen renaming. Because identifiers are emitted verbatim, the lexer
  rejects C++ reserved names (including `std`, `main`, `NULL`) up front.
- **Input hygiene.** A leading UTF-8 BOM is ignored, CRLF line endings
  already work, and deep nesting is rejected with friendly errors so
  user input cannot crash the compiler with stack overflow.

### Tests, coverage and documentation

- **Per-change test kit.** New parser branches require malformed
  snippets in a syntax-error list; new semantic errors require
  `contineEroare` assertions (and suggestion tests both matched and
  absent); new codegen functions require tests exercising normal and
  fallback branches in `tests/`.
- **Hermetic, deterministic tests.** Shell tests start with `set -eu`,
  use `mktemp -d` under `${TMPDIR:-/tmp}`, clean up via `trap`, and never
  depend on the current directory; tests must not use network, time, or
  randomness.
- **No coverage exclusions.** Never ignore or exclude uncovered lines;
  keep 100% line coverage for every `src/*.cpp`. If gcov marks a closing
  brace or multiline return uncovered, simplify the function (single-line
  return or early `if` return) instead of hiding it.
- **Documentation sync in the same branch.** Keyword/type/feature
  changes update `README.md` (keywords and a runnable example with
  `Rezultat:`), `PLAN.md` checklists, and the language reference in this
  file. Every `examples/*.ro` stays wired into `tests/coverage_test.sh`,
  `tests/sanitizers_test.sh`, and `CMakeLists.txt`;
  `examples/salut.ro` must always print `7`.

### Git and repository hygiene

- **Branch/commit discipline.** Never commit directly to `main`; use
  human-readable branches (`feature/`, `fix/`, `docs/`, `quality/`).
  Commit subjects are short imperative English (at most 72 characters),
  one logical change per commit, no AI/tool attribution and no
  `Co-authored-by` trailers; author and committer are the human
  developer. Fast-forward merge only after all checks pass; never
  force-push or rewrite published history.
- **Repository hygiene.** Never commit `build/`, `build-direct/`,
  executables, `.dSYM`, `*.rompp.cpp`, coverage/gcov artifacts, or new
  build systems and third-party libraries; never add ignore rules that
  hide source files.

### C++ style

- **Header hygiene.** All headers use `#pragma once` and contain no
  `using namespace` or `using std::...` declarations; include only what
  the header itself uses and qualify `std::` explicitly.
- **C++ hygiene.** Use `std::size_t` for positions, counts, dimensions
  and loop indices (build stays warning-free under
  `-Wall -Wextra -Wpedantic` on GCC and Clang). Use `std::string`,
  `std::vector`, `std::optional`, `std::unique_ptr`; no C-style arrays,
  `printf`/`sprintf`, `goto`, `const_cast`/`reinterpret_cast`, or
  function-like macros.


## Required verification commands

Run these before declaring any task finished. All must pass.

```bash
# 1. Direct build (must be warning-free)
mkdir -p build-direct
g++ -std=c++17 -Wall -Wextra -Wpedantic \
    src/main.cpp src/lexer.cpp src/parser.cpp \
    src/semantic.cpp src/codegen.cpp src/optimizer.cpp \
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

# 5. Full compiler test (strict GCC+Clang, coverage, sanitizers, all
#    examples, all README programs, .exe and --windows scenarios)
sh tests/full_test.sh
# Required last line:
# Toate testele complete au trecut.

# 6. Differential optimizer fuzz test (optimized vs unoptimized)
sh tests/differential_fuzz_test.sh
# Required last line:
# Testul diferential optimizat vs fara optimizator a trecut.

# 7. Whitespace / patch hygiene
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

- `src/main.cpp`: driver (CLI `rompp file.ro` for automatic `file.exe`
  output, `-o exe`, optional `--windows` MinGW-w64 target; import
  expansion, error reporting with source snippet and caret, runs
  `g++ -std=c++17 -g` or `x86_64-w64-mingw32-g++ -std=c++17 -g -static`).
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
- `src/llvm_codegen.{hpp,cpp}`: experimental textual LLVM IR backend
  (`GeneratorCodLLVM`, stateless) for the scalar numeric/logic/text
  subset; `RezultatLLVM` returns generated IR and diagnostics;
  `sursaRuntimeLLVM()` returns the embedded C++17 stdlib text runtime
  source compiled alongside the IR; requires an external `clang++` tool
  only from `main.cpp`.
- `src/optimizer.{hpp,cpp}`: stateless AST optimizer (`OptimizatorAST`)
  run by `main` after semantic and before codegen: folds constant integer,
  real, text and logic expressions/comparisons, folds constant `daca` /
  `cat timp` conditions, and removes unreachable code after
  `returneaza`/`opreste`/`continua`. Constant `daca` branches are spliced
  only when the kept branch has no direct `Declarare` (otherwise the block
  stays as `if (true/false)` to preserve scopes); `cat timp (fals)` is
  dropped. Text comparisons decode escapes before folding while text
  concatenation keeps the raw escaped literal representation. It also
  applies algebraic identities for integer `0`/`1` literals (`x + 0`,
  `0 + x`, `x - 0`, `x * 1`, `1 * x`, `x / 1` -> `x`), empty-text
  concatenation identities (`x + ""`, `"" + x` -> `x`) and double
  negation (`nu nu x` -> `x`), unary minus folding (`-5`, `-2.5`,
  `-(-x)` -> `x`), and safe constant conversion folding (`text`/`intreg`/
  `real` on integer, real, text and logic literals, plus identity
  conversions of constants). Real-to-text conversion uses the same
  default `std::ostringstream` formatting and classic locale as codegen;
  text-to-integer accepts `std::stoi`-compatible prefixes in range;
  text-to-real accepts finite `strtod` prefixes; real-to-int uses
  `std::trunc` only when the truncated value fits in `int`. Invalid
  text, out-of-range values and non-finite reals stay unfolded so
  runtime behavior is unchanged. Local constant propagation runs per
  instruction list: exact scalar-type literals (`intreg`, `real`,
  `text`, `logic`; declared type must match the literal type) are
  substituted into later pure expressions and updated through simple
  assignments; constants are invalidated on calls, address-of,
  complex assignments, `citeste` and control flow, and loops never
  inherit outer constants. Constant `daca` conditions are propagated
  before splicing.
- `tests/*_test.cpp`: unit tests per stage; `tests/driver_test.sh`,
  `tests/integration_test.sh`, `tests/input_integration_test.sh`: shell
  tests; `tests/coverage_test.sh`: canonical full verification;
  `tests/sanitizers_test.sh`: ASan + UBSan run of all tests and examples;
  `tests/full_test.sh`: complete end-to-end suite (strict GCC and Clang
  builds, coverage, sanitizers, all examples, all README programs, CLI
  `.exe` and `--windows` scenarios); `tests/differential_fuzz_test.sh`:
  builds both an optimized and a no-optimizer compiler, generates
  deterministic `.ro` programs with awk and a fixed LCG, and compares
  their runtime output and also compares the C++ backend with the LLVM
  backend on a generated scalar and text program;
  `tests/windows_cross_test.sh`:
  real MinGW-w64 cross-compile check producing a Windows PE `.exe`,
  verifying the MZ/PE header with `file`/`objdump`, and running it under
  Wine when Wine is available.
- `.github/workflows/ci.yml`: CMake build + ctest, coverage, sanitizers,
  `tests/full_test.sh`, `tests/differential_fuzz_test.sh`, and a
  `windows-cross` Ubuntu job with real MinGW-w64 and Wine that runs
  `tests/windows_cross_test.sh` and requires the Wine execution.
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
  (`lexer`, `parser`, `semantic`, `codegen`, `optimizer`, `main`). Every
  new line, including error paths and malformed-syntax branches, must be
  exercised by tests.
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
  about semantic types; `semantic`, `optimizer` and `codegen` operate on
  the AST; `main.cpp` orchestrates the pipeline. Do not move logic between
  stages without a clear reason.

## Coding conventions

- Naming mirrors the existing code (Romanian domain language):
  - tokens/types: `TipToken`, `TipData`, `TipValoare`;
  - AST nodes: `Expresie*`, `Instructiune` subclasses (`Daca`, `Pentru`,
    `Citeste`, `ExpresieConversie`, ...);
  - parser methods: `parseazaX`; semantic methods: `verificaX`, `cautaX`,
    `sugestie`, `substituieSabloane`; optimizer methods: `optimizeazaX`,
    `pliazaX`, `propagaX`, `actualizeazaX`, `esteTerminator`,
    `contineDeclarari`; codegen methods:
    `genereazaX`, `numeX`, `emiteX`, `escapaX`;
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
- `ExpresieApelFunctie::argumenteSablon`: explicit/validated template
  arguments emitted for generic function calls. The parser fills
  `argumenteSablonExplicite` from `f<T1, T2>(...)`; semantic validates
  them and copies them into `argumenteSablon` (deduction fills it
  otherwise), so tests asserting generated C++ for explicit calls must
  run semantic first.
- `Citeste::esteText`: true when reading a `text` variable (emits
  `std::getline(std::cin >> std::ws, name)`); otherwise `std::cin >> name`.
- `PentruFiecare::tipElement`: element type computed by semantic (array
  dimension removed, or unknown when the collection is invalid). Codegen
  uses it to emit `std::vector<Element>{...}` when the collection is an
  array literal, because C++ range-for cannot iterate a bare braced-init
  list.
- `ExpresieConversie::sursaTip`: source type recorded for conversion
  codegen (`std::to_string`, `static_cast`, `std::stoi`/`std::stod`,
  logic ternaries, `std::ostringstream` for real-to-text).

If new semantic knowledge is needed by codegen, add a mutable annotation
on the AST node, set it in semantic, and cover both default and annotated
paths in tests. The optimizer runs between semantic and codegen and must
never erase or invalidate these annotations when folding expressions.

## Language reference (keep `README.md` in sync)

- Keywords: `incepe`, `sfarsit`, `intreg`, `text`, `logic`, `real`,
  `nimic`, `afiseaza`, `citeste`, `daca`, `altfel`, `cat timp`, `pentru`,
  `fiecare`, `in`, `functie`, `returneaza`, `opreste`, `continua`,
  `adevarat`, `fals`, `si`, `sau`, `nu`, `structura`, `clasa`,
  `mosteneste`, `sablon`, `importa`.
- Preserved features: imports, functions and recursion, structs/classes
  with fields and methods, single inheritance with value/pointer upcasts,
  dynamic arrays (`std::vector`) with built-in methods, multidimensional
  arrays such as `intreg[][]` (nested `std::vector`), function/class
  templates with deduction, user-written explicit template calls for
  free functions (`f<T1, T2>(...)`, parsed with backtracking so `<`
  comparisons keep working) and generated template arguments, template
  requirement checking (`CerintaSablon` masks for numbers/intreg/text/
  order/equality/logic/indexing plus required field/method names,
  recorded during symbolic verification and validated against concrete
  template arguments for functions and classes), AST optimizations
  (constant folding for integer/real/text/logic expressions and
  comparisons, integer `0`/`1` and empty-text algebraic identities,
  double negation, local constant propagation, constant `daca`/`cat timp`
  handling, dead-code removal after terminators), unary minus and
  negative numbers (`-5`, `-x`, `-(...)` parsed as `ExpresieMinus`,
  numeric-only semantic check, template capability `CERINTA_NUMAR`),
  `pentru (init; conditie; pas)`, `pentru fiecare nume in tablou` over
  non-pointer arrays (simple arrays, rows of multidimensional arrays and
  `T[]` template arrays; the loop variable is a copy in its own loop
  scope and supports `opreste`/`continua`/`returneaza`), `altfel daca`,
  integer-only `%`, loop-only `opreste`/`continua`,
  `citeste` for `intreg`/`real`/`text`,
  conversions `text(x)`, `intreg(x)`, `real(x)`, friendly diagnostics
  with source snippet and suggestions, `#line` mapping and `-g` debug
  symbols. An empty array literal `[]` is compatible with any array type
  because its element type is `TipData::Necunoscut` with one array
  dimension.
- Documented limitations (do not contradict or silently change): single
  inheritance only; template classes cannot inherit or be inherited;
  explicit template arguments are only for free functions (methods
  belong to generic classes); conversions on template values are still
  rejected; template requirement checking is direct-only (it does not
  propagate through generic wrappers calling generic functions with
  symbolic `T`, nor into nested generic type arguments), remaining
  template body mismatches are validated by `g++` at instantiation;
  `pentru fiecare` requires a non-pointer array and its loop variable is
  a copy (modifying it does not change the array); runtime bounds/parse
  errors are unchecked, like raw indexing. The experimental
  `--backend=llvm` supports scalar `intreg`/`real`/`logic`/`text`,
  scalar functions, `daca`, `cat timp`, `pentru`, `opreste`, `continua`,
  arithmetic/comparisons/logic and calls, scalar conversions among
  `intreg`/`real`/`logic`/`text`, text literals/concatenation/
  comparisons/printing, `citeste` for `intreg`/`real`/`text` and
  pointers to scalar values including `text` (`&`, `*`, assignment
  through pointer, pointer parameters/returns, pointer indexing and
  `==`/`!=`); arrays, structs/classes, templates, pointers to
  arrays/structs, pointer-to-pointer addresses, pointer printing and
  `pentru fiecare` are rejected with diagnostics; LLVM output has no
  debug line mapping yet and needs `clang++`. The optimizer is
  intentionally conservative: it
  does not simplify `x * 0` or real literal `0.0`/`1.0` identities, does
  not propagate constants through loops, calls or control-flow
  boundaries, and keeps `if (true/false)` when the kept branch declares
  variables directly.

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

