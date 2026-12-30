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
        "$director/ok_cpp" \
        "$director/programul_meu.ro" \
        "$director/programul_meu.exe" \
        "$director/no-g++" \
        "$director/no-g++.rompp.cpp" \
        "$director/no-clang" \
        "$director/no-clang.rompp.ll" \
        "$director/llvm.ro" \
        "$director/llvm" \
        "$director/llvm.rompp.ll" \
        "$director/llvm.rompp_runtime.cpp" \
        "$director/llvm_text.ro" \
        "$director/llvm_text" \
        "$director/llvm_text_cpp" \
        "$director/llvm_text.rompp.ll" \
        "$director/llvm_text.rompp_runtime.cpp" \
        "$director/text_cpp.out" \
        "$director/text_ll.out" \
        "$director/llvm_io.ro" \
        "$director/llvm_io" \
        "$director/llvm_io_cpp" \
        "$director/llvm_io.rompp.ll" \
        "$director/llvm_io.rompp_runtime.cpp" \
        "$director/io_cpp.out" \
        "$director/io_ll.out" \
        "$director/llvm_err.ro" \
        "$director/llvm_err.rompp.ll" \
        "$director/llvm_err.rompp_runtime.cpp" \
        "$director/clang-fail" \
        "$director/clang-fail.rompp.ll" \
        "$director/clang-fail.rompp_runtime.cpp" \
        "$director/runtime-fail" \
        "$director/runtime-fail.rompp.ll" \
        "$director/clang_args.txt" \
        "$director/apo's-trophe" \
        "$director/apo's-trophe.rompp.cpp" \
        "$director/sugestie.ro" \
        "$director/sugestie" \
        "$director/ciclic.ro" \
        "$director/ciclic" \
        "$director/args.txt" \
        "$director/mingw_args.txt" \
        "$director/fakebin/g++" \
        "$director/fakebin/clang++" \
        "$director/fakebin/x86_64-w64-mingw32-g++" \
        "$director/out" \
        "$director/err"
    rm -rf \
        "$director/ok.dSYM" \
        "$director/ok_cpp.dSYM" \
        "$director/llvm_io_cpp.dSYM" \
        "$director/llvm_text_cpp.dSYM" \
        "$director/runtime-fail.rompp_runtime.cpp" \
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

"$rompp" "$director/ok.ro" --backend=cpp -o "$director/ok_cpp"
test "$("$director/ok_cpp")" = "7"

cat >"$director/llvm.ro" <<'EOF'
incepe
    functie intreg dublu(intreg x) {
        returneaza x * 2;
    }
    functie intreg creste(intreg* p) {
        *p = *p + 1;
        returneaza *p;
    }
    intreg x = 5;
    real r = 2.5;
    logic ok = adevarat;
    daca (x > 3) {
        afiseaza(dublu(x));
    } altfel {
        afiseaza(0);
    }
    afiseaza(r + x);
    afiseaza(ok);
    cat timp (x < 7) {
        afiseaza(x);
        x = x + 1;
    }
    pentru (intreg i = 0; i < 3; i = i + 1) {
        daca (i == 1) {
            continua;
        }
        afiseaza(i);
    }
    intreg* ptr = &x;
    afiseaza(*ptr);
    afiseaza(creste(&x));
    afiseaza(x);
    afiseaza(ptr == &x);
sfarsit
EOF
"$rompp" "$director/llvm.ro" --backend=llvm -o "$director/llvm"
obtinut_llvm="$("$director/llvm")"
asteptat_llvm="$(printf '10\n7.5\n1\n5\n6\n0\n2\n7\n8\n8\n1')"
if [ "$obtinut_llvm" != "$asteptat_llvm" ]; then
    echo "ESEC: output LLVM diferit: [$obtinut_llvm]"
    exit 1
fi
test ! -e "$director/llvm.rompp.ll"
test ! -e "$director/llvm.rompp_runtime.cpp"

cat >"$director/llvm_text.ro" <<'EOF'
incepe
    functie text lipeste(text a, text b) {
        returneaza a + b;
    }
    functie intreg textLaIntreg(text s) {
        returneaza intreg(s);
    }
    functie real textLaReal(text s) {
        returneaza real(s);
    }
    functie text intLaText(intreg x) {
        returneaza text(x);
    }
    functie text realLaText(real r) {
        returneaza text(r);
    }
    functie text logicLaText(logic ok) {
        returneaza text(ok);
    }
    functie text acelasiText(text s) {
        returneaza text(s);
    }
    functie nimic comparaText(text a, text b) {
        afiseaza(a == b);
        afiseaza(a != b);
        afiseaza(a < b);
        afiseaza(a <= b);
        afiseaza(a > b);
        afiseaza(a >= b);
    }
    text mesaj = "Salut";
    text nume = "";
    citeste nume;
    afiseaza(lipeste(lipeste(mesaj, " "), nume));
    afiseaza(acelasiText(mesaj));
    afiseaza(intLaText(42));
    afiseaza(realLaText(2.5));
    afiseaza(logicLaText(adevarat));
    afiseaza(textLaIntreg("123"));
    afiseaza(textLaReal("2.75"));
    text* p = &mesaj;
    afiseaza(*p);
    *p = "Bob";
    afiseaza(mesaj);
    afiseaza(p[0]);
    p[0] = "Vlad";
    afiseaza(mesaj);
    comparaText("abc", "abd");
    afiseaza(realLaText(-0.0));
sfarsit
EOF
"$rompp" "$director/llvm_text.ro" -o "$director/llvm_text_cpp"
"$rompp" "$director/llvm_text.ro" --backend=llvm -o "$director/llvm_text"
printf 'lume\n' | "$director/llvm_text_cpp" >"$director/text_cpp.out"
printf 'lume\n' | "$director/llvm_text" >"$director/text_ll.out"
if ! cmp -s "$director/text_cpp.out" "$director/text_ll.out"; then
    echo "ESEC: output diferit la text LLVM"
    cat "$director/text_cpp.out" "$director/text_ll.out"
    exit 1
fi
asteptat_text="$(printf 'Salut lume\nSalut\n42\n2.5\nadevarat\n123\n2.75\nSalut\nBob\nBob\nVlad\n0\n1\n1\n1\n0\n0\n-0')"
if [ "$(cat "$director/text_ll.out")" != "$asteptat_text" ]; then
    echo "ESEC: output text LLVM neasteptat"
    cat "$director/text_ll.out"
    exit 1
fi
test ! -e "$director/llvm_text.rompp.ll"
test ! -e "$director/llvm_text.rompp_runtime.cpp"

cat >"$director/llvm_err.ro" <<'EOF'
incepe
    intreg[] v = [1];
sfarsit
EOF
verifica_esec "$rompp" "$director/llvm_err.ro" --backend=llvm \
    -o "$director/llvm_err"
grep -q 'variabile intreg, real, logic sau text' "$director/err"
test ! -e "$director/llvm_err.rompp.ll"
test ! -e "$director/llvm_err.rompp_runtime.cpp"

verifica_esec env PATH='' "$rompp" \
    "$director/ok.ro" --backend=llvm -o "$director/no-clang"
grep -q 'nu gasesc compilatorul clang' "$director/err"
test ! -e "$director/no-clang.rompp.ll"

verifica_esec "$rompp" "$director/ok.ro" --backend=llvm --windows
grep -q 'backendul LLVM nu suporta optiunea --windows' "$director/err"

mkdir "$director/runtime-fail.rompp_runtime.cpp"
verifica_esec "$rompp" "$director/ok.ro" --backend=llvm \
    -o "$director/runtime-fail"
grep -q 'nu pot crea fisierul temporar' "$director/err"
test ! -e "$director/runtime-fail.rompp.ll"
rmdir "$director/runtime-fail.rompp_runtime.cpp"

cat >"$director/fakebin/clang++" <<'EOF'
#!/bin/sh
printf '%s\n' "$@" > "$FAKE_CLANG_ARGS"
exit 1
EOF
chmod +x "$director/fakebin/clang++"
if PATH="$director/fakebin:$PATH" \
    FAKE_CLANG_ARGS="$director/clang_args.txt" \
    "$rompp" "$director/ok.ro" --backend=llvm \
    -o "$director/clang-fail" >"$director/out" 2>"$director/err"; then
    echo "ESEC: compilarea LLVM cu clang++ defect trebuia sa esueze"
    exit 1
fi
grep -q 'compilarea LLVM a esuat' "$director/err"
grep -q '^-Wno-override-module$' "$director/clang_args.txt"
grep -q '\.rompp\.ll$' "$director/clang_args.txt"
grep -q '\.rompp_runtime\.cpp$' "$director/clang_args.txt"
test ! -e "$director/clang-fail.rompp.ll"
test ! -e "$director/clang-fail.rompp_runtime.cpp"

cat >"$director/llvm_io.ro" <<'EOF'
incepe
    intreg x = 0;
    real r = 0.0;
    citeste x;
    citeste r;
    afiseaza(intreg(r));
    afiseaza(real(x));
    afiseaza(real(x) / 2.0);
    afiseaza(intreg(adevarat));
    afiseaza(real(fals));
    afiseaza(intreg(-r));
sfarsit
EOF
"$rompp" "$director/llvm_io.ro" -o "$director/llvm_io_cpp"
"$rompp" "$director/llvm_io.ro" --backend=llvm -o "$director/llvm_io"
printf '7 2.75\n' | "$director/llvm_io_cpp" >"$director/io_cpp.out"
printf '7 2.75\n' | "$director/llvm_io" >"$director/io_ll.out"
if ! cmp -s "$director/io_cpp.out" "$director/io_ll.out"; then
    echo "ESEC: output diferit la citeste/conversii LLVM"
    cat "$director/io_cpp.out" "$director/io_ll.out"
    exit 1
fi
test "$(printf '2\n7\n3.5\n1\n0\n-2')" = "$(cat "$director/io_ll.out")"
test ! -e "$director/llvm_io.rompp.ll"
test ! -e "$director/llvm_io.rompp_runtime.cpp"

echo "Testele driverului au trecut."
