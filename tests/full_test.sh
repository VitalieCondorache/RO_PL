#!/bin/sh

set -eu

project="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
director="$(mktemp -d /tmp/rompp-full-test.XXXXXX)"

cleanup() {
    rm -rf "$director"
}

trap cleanup EXIT

echo "[1/7] Build strict cu GCC"
g++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O0 -g \
    "$project/src/main.cpp" \
    "$project/src/lexer.cpp" \
    "$project/src/parser.cpp" \
    "$project/src/semantic.cpp" \
    "$project/src/codegen.cpp" \
    "$project/src/optimizer.cpp" \
    "$project/src/llvm_codegen.cpp" \
    -o "$director/rompp"

if command -v clang++ >/dev/null 2>&1; then
    echo "[2/7] Build strict cu Clang si driver"
    clang++ -std=c++17 -Wall -Wextra -Wpedantic -Werror -O0 -g \
        "$project/src/main.cpp" \
        "$project/src/lexer.cpp" \
        "$project/src/parser.cpp" \
        "$project/src/semantic.cpp" \
        "$project/src/codegen.cpp" \
        "$project/src/optimizer.cpp" \
        "$project/src/llvm_codegen.cpp" \
        -o "$director/rompp-clang"
    sh "$project/tests/driver_test.sh" \
        "$director/rompp-clang" "$project/examples/salut.ro"
else
    echo "Clang nu este instalat - sar peste build-ul strict Clang"
fi

echo "[3/7] Teste unitare, driver, integrari si coverage 100%"
sh "$project/tests/coverage_test.sh"

echo "[4/7] Sanitizatoare"
sh "$project/tests/sanitizers_test.sh"

echo "[5/7] Toate exemplele din examples/ cu output .exe automat"
cp -R "$project/examples" "$director/examples"

verifica_exemplu() {
    nume="$1"
    asteptat="$2"
    "$director/rompp" "$director/examples/$nume.ro"
    executabil="$director/examples/$nume.exe"
    test -x "$executabil"
    if [ "$nume" = "citeste" ]; then
        obtinut="$(printf 'Ana Maria\n20\n9.5\n' | "$executabil")"
    else
        obtinut="$("$executabil")"
    fi
    if [ "$obtinut" != "$asteptat" ]; then
        echo "ESEC exemplu $nume: asteptat [$asteptat], obtinut [$obtinut]"
        exit 1
    fi
}

verifica_exemplu avansat "$(printf '2\nBob\n4\nBuna\n120')"
verifica_exemplu cat_timp "$(printf '0\n1\n2')"
verifica_exemplu citeste "$(printf 'Salut Ana Maria\n21\n9.5')"
verifica_exemplu clase "$(printf 'Salut Ana\n2006')"
verifica_exemplu daca "5"
verifica_exemplu functie "5"
verifica_exemplu importuri "6"
verifica_exemplu matrice "$(printf '2\n2\n9\n3\n7')"
verifica_exemplu mostenire "$(printf 'Salut Ana\n2006\nAna - Liceu')"
verifica_exemplu pentru "$(printf '16\nok\nslab')"
verifica_exemplu pentru_fiecare \
    "$(printf '3\n5\n7\n15\n1\n2\n3\n4\nunu\ndoi')"
verifica_exemplu sabloane "$(printf '42\nAna\n1\n2\n3\n7\n7\nSalut\nunu\n1')"
verifica_exemplu sabloane_avansate \
    "$(printf '5\n8\n5\nSalut lume\nAna!\n1\nexplicit\n7\n12')"
verifica_exemplu salut "7"
verifica_exemplu tablouri "$(printf '3\n7\n3\n0')"
verifica_exemplu tipuri "$(printf 'Salut Ana\n5\n14.5\n1')"

echo "[6/7] Toate cele 17 programe din README"
readme_dir="$director/readme"
mkdir -p "$readme_dir"
awk -v outdir="$readme_dir" '
function flush_program() {
    if (num != "" && expected != "") {
        printf "%s", source > (outdir "/p" num ".ro");
        close(outdir "/p" num ".ro");
        printf "%s", expected > (outdir "/p" num ".out");
        close(outdir "/p" num ".out");
        count++;
    }
    num = "";
    source = "";
    expected = "";
    current = "";
    have_source = 0;
    looking = 0;
    in_fence = 0;
}
BEGIN {
    in_program = 0;
    count = 0;
    in_fence = 0;
    have_source = 0;
    looking = 0;
    num = "";
    source = "";
    expected = "";
    current = "";
}
/^### Program [0-9]+ - / {
    flush_program();
    split($0, parti, " ");
    num = parti[3];
    in_program = 1;
    next;
}
/^## / {
    if (in_program == 1) {
        flush_program();
        in_program = 0;
    }
    next;
}
in_program == 0 {
    next;
}
$0 == "```text" || $0 == "```" {
    if (in_fence == 1) {
        in_fence = 0;
        if (current == "source") {
            have_source = 1;
        }
        if (current == "expected") {
            looking = 0;
        }
        current = "";
        next;
    }
    if ($0 == "```text") {
        if (have_source == 0 && looking == 0) {
            in_fence = 1;
            current = "source";
            next;
        }
        if (looking == 1 && expected == "") {
            in_fence = 1;
            current = "expected";
            next;
        }
    }
    next;
}
in_fence == 1 {
    if (current == "source") {
        source = source $0 "\n";
    }
    if (current == "expected") {
        expected = expected $0 "\n";
    }
    next;
}
/^Rezultat:/ {
    looking = 1;
    next;
}
END {
    flush_program();
    print count;
}
' "$project/README.md" >"$director/readme_count.txt"

if [ "$(cat "$director/readme_count.txt")" != "17" ]; then
    echo "ESEC: nu am gasit toate cele 17 programe din README"
    exit 1
fi

numar=1
while [ "$numar" -le 17 ]; do
    sursa="$readme_dir/p$numar.ro"
    asteptat_fisier="$readme_dir/p$numar.out"
    test -f "$sursa"
    test -f "$asteptat_fisier"
    "$director/rompp" "$sursa"
    executabil="$readme_dir/p$numar.exe"
    test -x "$executabil"
    obtinut="$(printf 'Ana\n20\n' | "$executabil")"
    asteptat="$(cat "$asteptat_fisier")"
    if [ "$obtinut" != "$asteptat" ]; then
        echo "ESEC program README $numar: asteptat [$asteptat], obtinut [$obtinut]"
        exit 1
    fi
    numar=$((numar + 1))
done

echo "[7/7] Scenarii utilizator: .exe automat, -o, --windows"
user_dir="$director/user"
mkdir -p "$user_dir"
cat >"$user_dir/myprogram.ro" <<'EOF'
incepe
    afiseaza("Salut din myprogram!");
sfarsit
EOF

"$director/rompp" "$user_dir/myprogram.ro"
test -x "$user_dir/myprogram.exe"
test "$("$user_dir/myprogram.exe")" = "Salut din myprogram!"

"$director/rompp" "$user_dir/myprogram.ro" -o "$user_dir/programul_meu.exe"
test -x "$user_dir/programul_meu.exe"
test "$("$user_dir/programul_meu.exe")" = "Salut din myprogram!"

mkdir -p "$user_dir/fakebin"
cat >"$user_dir/fakebin/x86_64-w64-mingw32-g++" <<'EOF'
#!/bin/sh
printf '%s\n' "$@" > "$FAKE_MINGW_ARGS"
EOF
chmod +x "$user_dir/fakebin/x86_64-w64-mingw32-g++"

PATH="/nonexistent_rompp_dir:$user_dir/fakebin:/usr/bin:/bin" \
    FAKE_MINGW_ARGS="$user_dir/mingw_args.txt" \
    "$director/rompp" "$user_dir/myprogram.ro" --windows
test "$(tail -n 1 "$user_dir/mingw_args.txt")" = "$user_dir/myprogram.exe"
grep -q '^-std=c++17$' "$user_dir/mingw_args.txt"
grep -q '^-g$' "$user_dir/mingw_args.txt"
grep -q '^-static$' "$user_dir/mingw_args.txt"
grep -q '\.rompp\.cpp$' "$user_dir/mingw_args.txt"

PATH="/nonexistent_rompp_dir:$user_dir/fakebin:/usr/bin:/bin" \
    FAKE_MINGW_ARGS="$user_dir/mingw_args.txt" \
    "$director/rompp" "$user_dir/myprogram.ro" --windows \
    -o "$user_dir/jocul_meu.exe"
test "$(tail -n 1 "$user_dir/mingw_args.txt")" = "$user_dir/jocul_meu.exe"

if env PATH='' "$director/rompp" "$user_dir/myprogram.ro" --windows \
    >"$user_dir/out" 2>"$user_dir/err"; then
    echo "ESEC: --windows trebuia sa esueze fara MinGW"
    exit 1
fi
grep -q 'nu gasesc compilatorul pentru Windows' "$user_dir/err"

echo "Toate testele complete au trecut."

