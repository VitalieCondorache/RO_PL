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
        "$director/programul_meu.ro" \
        "$director/programul_meu.exe" \
        "$director/no-g++" \
        "$director/no-g++.rompp.cpp" \
        "$director/apo's-trophe" \
        "$director/apo's-trophe.rompp.cpp" \
        "$director/sugestie.ro" \
        "$director/sugestie" \
        "$director/ciclic.ro" \
        "$director/ciclic" \
        "$director/args.txt" \
        "$director/mingw_args.txt" \
        "$director/fakebin/g++" \
        "$director/fakebin/x86_64-w64-mingw32-g++" \
        "$director/out" \
        "$director/err"
    rm -rf \
        "$director/ok.dSYM" \
        "$director/programul_meu.exe.dSYM" \
        "$director/apo's-trophe.dSYM"
    rmdir "$director/fakebin"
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
verifica_esec "$rompp" "$sursa" -o
verifica_esec "$rompp" "$sursa" -o a -o b

verifica_esec "$rompp" "$director/lipsa.ro" -o "$director/lipsa"
verifica_esec "$rompp" "$director/lipsa.ro"

cat >"$director/lex.ro" <<'EOF'
incepe
    @
sfarsit
EOF
verifica_esec "$rompp" "$director/lex.ro" -o "$director/lex"
grep -q ':2:5: eroare:' "$director/err"
grep -q '^        @$' "$director/err"
grep -q '^        \^$' "$director/err"

cat >"$director/syntax.ro" <<'EOF'
incepe
    intreg x = 1
sfarsit
EOF
verifica_esec "$rompp" "$director/syntax.ro" -o "$director/syntax"
grep -q ':3:1: eroare:' "$director/err"
grep -q '^    sfarsit$' "$director/err"
grep -q '^    \^$' "$director/err"

cat >"$director/semantic.ro" <<'EOF'
incepe
    afiseaza(y);
sfarsit
EOF
verifica_esec "$rompp" "$director/semantic.ro" -o "$director/semantic"
grep -q ':2:14: eroare:' "$director/err"
grep -q '^        afiseaza(y);$' "$director/err"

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

cat >"$director/sugestie.ro" <<'EOF'
incepe
    intreg total = 1;
    afiseaza(totl);
sfarsit
EOF
verifica_esec "$rompp" "$director/sugestie.ro" -o "$director/sugestie"
grep -q "poate ai vrut 'total'" "$director/err"

cat >"$director/ciclic.ro" <<'EOF'
incepe
clasa X {
    Y y;
}
clasa Y {
    X x;
}
sfarsit
EOF
verifica_esec "$rompp" "$director/ciclic.ro" -o "$director/ciclic"
grep -E -q 'ciclic\.ro:3:[0-9]+:' "$director/err"

cat >"$director/ok.ro" <<'EOF'
incepe
    afiseaza(7);
sfarsit
EOF
"$rompp" "$director/ok.ro" -o "$director/ok"
test "$("$director/ok")" = "7"

cat >"$director/programul_meu.ro" <<'EOF'
incepe
    afiseaza(11);
sfarsit
EOF
"$rompp" "$director/programul_meu.ro"
test -x "$director/programul_meu.exe"
test "$("$director/programul_meu.exe")" = "11"

mkdir "$director/fakebin"
cat >"$director/fakebin/g++" <<'EOF'
#!/bin/sh
printf '%s\n' "$@" > "$FAKE_GPP_ARGS"
EOF
chmod +x "$director/fakebin/g++"
PATH="$director/fakebin:$PATH" \
    FAKE_GPP_ARGS="$director/args.txt" \
    "$rompp" "$director/ok.ro" -o "$director/ok"
grep -q '^-g$' "$director/args.txt"

cat >"$director/fakebin/x86_64-w64-mingw32-g++" <<'EOF'
#!/bin/sh
printf '%s\n' "$@" > "$FAKE_MINGW_ARGS"
EOF
chmod +x "$director/fakebin/x86_64-w64-mingw32-g++"
PATH="/nonexistent_rompp_dir:$director/fakebin:/usr/bin:/bin" \
    FAKE_MINGW_ARGS="$director/mingw_args.txt" \
    "$rompp" "$director/ok.ro" --windows
test "$(tail -n 1 "$director/mingw_args.txt")" = "$director/ok.exe"
grep -q '^-std=c++17$' "$director/mingw_args.txt"
grep -q '^-g$' "$director/mingw_args.txt"
grep -q '^-static$' "$director/mingw_args.txt"
grep -q '\.rompp\.cpp$' "$director/mingw_args.txt"
PATH="/nonexistent_rompp_dir:$director/fakebin:/usr/bin:/bin" \
    FAKE_MINGW_ARGS="$director/mingw_args.txt" \
    "$rompp" "$director/ok.ro" --windows -o "$director/custom.exe"
test "$(tail -n 1 "$director/mingw_args.txt")" = "$director/custom.exe"

verifica_esec env PATH='' "$rompp" \
    "$director/ok.ro" --windows
grep -q 'nu gasesc compilatorul pentru Windows' "$director/err"
test ! -e "$director/ok.exe.rompp.cpp"

verifica_esec "$rompp" "$director/ok.ro" -o "$director/no-dir/out"

verifica_esec env PATH='' "$rompp" \
    "$director/ok.ro" -o "$director/no-g++"
test ! -e "$director/no-g++.rompp.cpp"

"$rompp" "$director/ok.ro" -o "$director/apo's-trophe"
test "$("$director/apo's-trophe")" = "7"

echo "Testele driverului au trecut."
