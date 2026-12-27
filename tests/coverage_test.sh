#!/bin/sh

set -eu

project="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
director="$(mktemp -d /tmp/rompp-coverage.XXXXXX)"

cleanup() {
    rm -rf "$director"
}

trap cleanup EXIT

compileaza_obiect() {
    sursa="$1"
    obiect="$2"
    g++ -std=c++17 -O0 -g --coverage \
        -c "$project/src/$sursa.cpp" -o "$director/$obiect.o"
}

compileaza_test_obiect() {
    sursa="$1"
    obiect="$2"
    g++ -std=c++17 -O0 -g --coverage \
        -c "$project/tests/$sursa.cpp" -o "$director/$obiect.o"
}

compileaza_obiect lexer lexer
compileaza_obiect parser parser
compileaza_obiect semantic semantic
compileaza_obiect codegen codegen
compileaza_obiect main main

compileaza_test_obiect lexer_test lexer_test
compileaza_test_obiect parser_test parser_test
compileaza_test_obiect semantic_test semantic_test
compileaza_test_obiect codegen_test codegen_test
compileaza_test_obiect types_test types_test

g++ --coverage \
    "$director/lexer.o" "$director/lexer_test.o" \
    -o "$director/lexer_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/parser_test.o" \
    -o "$director/parser_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/semantic_test.o" \
    -o "$director/semantic_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/codegen.o" "$director/codegen_test.o" \
    -o "$director/codegen_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/types_test.o" \
    -o "$director/types_test"
g++ --coverage \
    "$director/main.o" "$director/lexer.o" \
    "$director/parser.o" "$director/semantic.o" \
    "$director/codegen.o" \
    -o "$director/rompp"

"$director/lexer_test"
"$director/parser_test"
"$director/semantic_test"
"$director/codegen_test"
"$director/types_test"
sh "$project/tests/driver_test.sh" \
    "$director/rompp" "$project/examples/salut.ro"

ln -s "$project/src" "$director/src"

verifica_acoperire() {
    sursa="$1"
    raport="$(
        cd "$director"
        gcov -o "$director" "$project/src/$sursa.cpp"
    )"
    procent="$(printf '%s\n' "$raport" |
        awk -v fisier="src/$sursa.cpp" '
            index($0, fisier) {
                getline
                print
                exit
            }
        ')"

    printf '%s\n' "$procent"
    if ! printf '%s\n' "$procent" |
         grep -q '^Lines executed:100\.00%'; then
        awk '/#####:/ {
            split($0, a, ":");
            gsub(/^[ ]+/, "", a[2]);
            print a[2]
        }' "$director/$sursa.cpp.gcov"
        return 1
    fi
}

verifica_acoperire lexer
verifica_acoperire parser
verifica_acoperire semantic
verifica_acoperire codegen
verifica_acoperire main

echo "Acoperirea de linii este 100% pentru tot codul sursa."
