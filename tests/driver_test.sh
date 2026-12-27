#!/bin/sh

set -eu

rompp="$1"
sursa="$2"
director="$(mktemp -d /tmp/rompp-driver-test.XXXXXX)"

cleanup() {
    rm -f \
        "$director/lex.ro" \
        "$director/syntax.ro" \
        "$director/semantic.ro" \
        "$director/importat-gresit.ro" \
        "$director/importator.ro" \
        "$director/ok.ro" \
        "$director/lex" \
        "$director/syntax" \
        "$director/semantic" \
        "$director/ok" \
        "$director/no-g++" \
        "$director/no-g++.rompp.cpp" \
        "$director/apo's-trophe" \
        "$director/apo's-trophe.rompp.cpp" \
        "$director/out" \
        "$director/err"
    rmdir "$director"
}

trap cleanup EXIT

verifica_esec() {
    if "$@" >"$director/out" 2>"$director/err"; then
        echo "Comanda trebuia sa esueze."
        exit 1
    fi
}

verifica_esec "$rompp"
verifica_esec "$rompp" "$sursa" -x executabil

verifica_esec "$rompp" "$director/lipsa.ro" -o "$director/lipsa"

cat >"$director/lex.ro" <<'EOF'
incepe
    @
sfarsit
EOF
verifica_esec "$rompp" "$director/lex.ro" -o "$director/lex"
grep -q ':2:5: eroare:' "$director/err"

cat >"$director/syntax.ro" <<'EOF'
incepe
    intreg x = 1
sfarsit
EOF
verifica_esec "$rompp" "$director/syntax.ro" -o "$director/syntax"
grep -q ':3:1: eroare:' "$director/err"

cat >"$director/semantic.ro" <<'EOF'
incepe
    afiseaza(y);
sfarsit
EOF
verifica_esec "$rompp" "$director/semantic.ro" -o "$director/semantic"
grep -q ':2:14: eroare:' "$director/err"

cat >"$director/importat-gresit.ro" <<'EOF'
functie intreg f() {
    returneaza lipsa;
}
EOF
cat >"$director/importator.ro" <<'EOF'
incepe
    importa "importat-gresit.ro";
sfarsit
EOF
verifica_esec "$rompp" "$director/importator.ro" -o "$director/importator"
grep -E -q 'importat-gresit\.ro:2:[0-9]+: eroare:' "$director/err"

cat >"$director/ok.ro" <<'EOF'
incepe
    afiseaza(7);
sfarsit
EOF
"$rompp" "$director/ok.ro" -o "$director/ok"
test "$("$director/ok")" = "7"

verifica_esec "$rompp" "$director/ok.ro" -o "$director/no-dir/out"

verifica_esec env PATH='' "$rompp" \
    "$director/ok.ro" -o "$director/no-g++"
test ! -e "$director/no-g++.rompp.cpp"

"$rompp" "$director/ok.ro" -o "$director/apo's-trophe"
test "$("$director/apo's-trophe")" = "7"

echo "Testele driverului au trecut."
