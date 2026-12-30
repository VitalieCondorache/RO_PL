#!/bin/sh

set -eu

rompp="${1:-./build-direct/rompp}"

if ! command -v x86_64-w64-mingw32-g++ >/dev/null 2>&1; then
    echo "ESEC: x86_64-w64-mingw32-g++ nu este instalat (instaleaza MinGW-w64)"
    exit 1
fi

director="$(mktemp -d /tmp/rompp-windows-cross.XXXXXX)"

cleanup() {
    rm -rf "$director"
}

trap cleanup EXIT

cat >"$director/myprogram.ro" <<'EOF'
incepe
    sablon T
    functie T dublu(T x) {
        returneaza x * 2;
    }

    clasa Cutie {
        intreg val;

        functie intreg obtine() {
            returneaza val;
        }
    }

    intreg[] numere = [1, 2, 3];
    text mesaj = "Salut " + text(dublu(21));
    afiseaza(mesaj);
    afiseaza(numere.lungime());
    Cutie c = {7};
    afiseaza(c.obtine());
sfarsit
EOF

"$rompp" "$director/myprogram.ro" --windows
executabil="$director/myprogram.exe"
test -f "$executabil"
if [ "$(head -c 2 "$executabil")" != "MZ" ]; then
    echo "ESEC: fisierul generat nu are antet MZ"
    exit 1
fi

if command -v file >/dev/null 2>&1; then
    if ! file "$executabil" | grep -q 'PE32'; then
        echo "ESEC: fisierul generat nu este PE32"
        exit 1
    fi
fi

if command -v x86_64-w64-mingw32-objdump >/dev/null 2>&1; then
    if ! x86_64-w64-mingw32-objdump -f "$executabil" |
        grep -q 'pei-x86-64'; then
        echo "ESEC: objdump nu recunoaste PE x86-64"
        exit 1
    fi
fi

"$rompp" "$director/myprogram.ro" --windows -o "$director/jocul_meu.exe"
test -f "$director/jocul_meu.exe"
if [ "$(head -c 2 "$director/jocul_meu.exe")" != "MZ" ]; then
    echo "ESEC: fisierul cu nume ales nu are antet MZ"
    exit 1
fi

wine_cmd=""
if command -v wine64 >/dev/null 2>&1; then
    wine_cmd="wine64"
elif command -v wine >/dev/null 2>&1; then
    wine_cmd="wine"
fi

if [ -n "$wine_cmd" ]; then
    WINEDEBUG=-all
    WINEDLLOVERRIDES="mscoree,mshtml="
    WINEPREFIX="$director/wineprefix"
    export WINEDEBUG WINEDLLOVERRIDES WINEPREFIX
    if ! "$wine_cmd" "$executabil" \
        >"$director/wine.out" 2>"$director/wine.err"; then
        echo "ESEC: rularea executabilului Windows sub Wine a esuat"
        cat "$director/wine.err"
        exit 1
    fi
    obtinut="$(tr -d '\r' <"$director/wine.out")"
    asteptat="$(printf 'Salut 42\n3\n7')"
    if [ "$obtinut" != "$asteptat" ]; then
        echo "ESEC: output diferit sub Wine"
        echo "asteptat: [$asteptat]"
        echo "obtinut: [$obtinut]"
        cat "$director/wine.err"
        exit 1
    fi
    echo "Rularea sub Wine a trecut."
else
    echo "Wine nu este instalat - sar peste rularea executabilului Windows"
fi

echo "Testul Windows cross-compile a trecut."
