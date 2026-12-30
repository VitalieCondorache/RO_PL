#!/bin/sh

set -eu

LC_ALL=C
export LC_ALL

project="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
director="$(mktemp -d /tmp/rompp-diff-fuzz.XXXXXX)"

cleanup() {
    rm -rf "$director"
}

trap cleanup EXIT

surse="$project/src/lexer.cpp $project/src/parser.cpp $project/src/semantic.cpp $project/src/codegen.cpp $project/src/optimizer.cpp $project/src/llvm_codegen.cpp"

g++ -std=c++17 -O0 -I"$project/src" "$project/src/main.cpp" $surse \
    -o "$director/rompp_opt"

sed '/OptimizatorAST optimizator;/d; /optimizator.optimizeaza(program);/d' \
    "$project/src/main.cpp" >"$director/main_noopt.cpp"
if grep -q 'OptimizatorAST' "$director/main_noopt.cpp" ||
   grep -q 'optimizator.optimizeaza' "$director/main_noopt.cpp"; then
    echo "ESEC: nu am putut dezactiva optimizatorul in copia compilatorului"
    exit 1
fi
g++ -std=c++17 -O0 -I"$project/src" "$director/main_noopt.cpp" $surse \
    -o "$director/rompp_noopt"

ruleaza_caz() {
    nume="$1"
    sursa="$director/$nume.ro"
    executabil_opt="$director/$nume.opt"
    executabil_noopt="$director/$nume.noopt"
    if ! "$director/rompp_opt" "$sursa" -o "$executabil_opt" \
        >"$director/$nume.compilare_opt" 2>&1; then
        echo "ESEC: compilarea optimizata a esuat pentru $nume"
        cat "$director/$nume.compilare_opt"
        exit 1
    fi
    if ! "$director/rompp_noopt" "$sursa" -o "$executabil_noopt" \
        >"$director/$nume.compilare_noopt" 2>&1; then
        echo "ESEC: compilarea fara optimizator a esuat pentru $nume"
        cat "$director/$nume.compilare_noopt"
        exit 1
    fi
    if ! "$executabil_opt" >"$director/$nume.opt.out" 2>&1; then
        echo "ESEC: programul optimizat a esuat pentru $nume"
        exit 1
    fi
    if ! "$executabil_noopt" >"$director/$nume.noopt.out" 2>&1; then
        echo "ESEC: programul fara optimizator a esuat pentru $nume"
        exit 1
    fi
    if ! cmp -s "$director/$nume.opt.out" "$director/$nume.noopt.out"; then
        echo "ESEC: output diferit intre optimizat si fara optimizator la $nume"
        diff -u "$director/$nume.noopt.out" "$director/$nume.opt.out" |
            head -40 || true
        exit 1
    fi
    echo "$nume: OK"
}

awk '
function urmator() {
    seed = (seed * 1103 + 12345) % 32768
    return seed
}
BEGIN {
    seed = 1234567
    print "incepe"
    for (i = 0; i < 30; i++) {
        seed = urmator(); a = seed % 13 - 6
        seed = urmator(); b = seed % 11 - 5
        seed = urmator(); d = seed % 9 + 1
        seed = urmator(); op = seed % 5
        if (op == 0) opText = "+"
        else if (op == 1) opText = "-"
        else if (op == 2) opText = "*"
        else if (op == 3) opText = "/"
        else opText = "%"
        if (opText == "/" || opText == "%")
            expr = sprintf("(%d %s %d)", a, opText, d)
        else
            expr = sprintf("(%d %s %d)", a, opText, b)
        printf "    afiseaza(%s);\n", expr
        printf "    intreg v%d = %s;\n", i, expr
        printf "    afiseaza(v%d + %d);\n", i, a
        printf "    afiseaza(-(%s));\n", expr
    }
    print "    intreg suma = 0;"
    print "    pentru (intreg k = 0; k < 5; k = k + 1) {"
    print "        suma = suma + k;"
    print "    }"
    print "    afiseaza(suma);"
    print "    daca (suma > 5) {"
    print "        afiseaza(\"mare\");"
    print "    } altfel {"
    print "        afiseaza(\"mic\");"
    print "    }"
    print "    intreg[] numere = [3, -2, 7, 0];"
    print "    pentru fiecare n in numere {"
    print "        afiseaza(n * 2 + 1);"
    print "    }"
    print "sfarsit"
}' >"$director/intreg.ro"

awk '
function urmator() {
    seed = (seed * 1103 + 12345) % 32768
    return seed
}
BEGIN {
    seed = 7654321
    print "incepe"
    for (i = 0; i < 25; i++) {
        seed = urmator(); n = seed % 401 - 200
        seed = urmator(); rwhole = seed % 201 - 100
        seed = urmator(); frac = seed % 100
        realText = sprintf("%d.%02d", rwhole, frac)
        printf "    afiseaza(text(%d));\n", n
        printf "    afiseaza(text(%s));\n", realText
        printf "    afiseaza(intreg(%s));\n", realText
        printf "    afiseaza(intreg(%s) + %d);\n", realText, n
        printf "    afiseaza(real(%d));\n", n
        printf "    afiseaza(real(%d) / 4.0);\n", n
        printf "    afiseaza(intreg(\"  %dabc\"));\n", n
        printf "    afiseaza(real(\"%sxyz\"));\n", realText
        if (i % 2 == 0) print "    afiseaza(text(adevarat));"
        else print "    afiseaza(text(fals));"
        print "    afiseaza(intreg(adevarat));"
        print "    afiseaza(real(fals));"
    }
    print "    afiseaza(text(\"Salut\"));"
    print "    afiseaza(intreg(42));"
    print "    afiseaza(real(2.5));"
    print "    afiseaza(text(1.23456789));"
    print "    afiseaza(text(2.0));"
    print "    afiseaza(intreg(2147483647.9));"
    print "    afiseaza(intreg(-2147483648.0));"
    print "sfarsit"
}' >"$director/conversii.ro"

awk '
function urmator() {
    seed = (seed * 1103 + 12345) % 32768
    return seed
}
BEGIN {
    seed = 13579
    print "incepe"
    for (i = 0; i < 25; i++) {
        seed = urmator(); aWhole = seed % 101 - 50
        seed = urmator(); aFrac = seed % 100
        seed = urmator(); bWhole = seed % 101 - 50
        seed = urmator(); bFrac = seed % 100
        if (bWhole == 0 && bFrac == 0) bWhole = 1
        r1 = sprintf("%d.%02d", aWhole, aFrac)
        r2 = sprintf("%d.%02d", bWhole, bFrac)
        seed = urmator(); op = seed % 4
        if (op == 0) opText = "+"
        else if (op == 1) opText = "-"
        else if (op == 2) opText = "*"
        else opText = "/"
        printf "    afiseaza(%s %s %s);\n", r1, opText, r2
        printf "    afiseaza(-(%s + %s));\n", r1, r2
        printf "    afiseaza((%s * %s) - %s);\n", r1, r2, r1
    }
    print "    afiseaza(1.5 + 2.25);"
    print "    afiseaza(0.0);"
    print "    afiseaza(-0.0);"
    print "    real[] mixte = [1, 2.5];"
    print "    pentru fiecare numar in mixte {"
    print "        afiseaza(numar);"
    print "    }"
    print "    pentru fiecare numar in [1, 2.5, 3] {"
    print "        afiseaza(numar);"
    print "    }"
    print "sfarsit"
}' >"$director/real.ro"

awk '
function urmator() {
    seed = (seed * 1103 + 12345) % 32768
    return seed
}
BEGIN {
    seed = 2468135
    print "incepe"
    for (i = 0; i < 25; i++) {
        seed = urmator(); a = seed % 21 - 10
        seed = urmator(); b = seed % 21 - 10
        printf "    intreg x%d = %d;\n", i, a
        printf "    intreg y%d = %d;\n", i, b
        printf "    daca (x%d < y%d) {\n", i, i
        printf "        afiseaza(x%d);\n", i
        printf "    } altfel {\n"
        printf "        afiseaza(y%d);\n", i
        printf "    }\n"
        printf "    x%d = x%d + y%d;\n", i, i, i
        printf "    afiseaza(x%d * 2 - y%d);\n", i, i
        printf "    text t%d = \"a%d\";\n", i, i
        printf "    text u%d = \"b\";\n", i
        printf "    afiseaza(t%d + u%d);\n", i, i
        printf "    afiseaza(%d == %d);\n", a, b
        printf "    afiseaza(%d < %d);\n", a, b
        printf "    afiseaza(text(%d) + \"-\" + text(%d));\n", a, b
    }
    print "    text s1 = \"a\\n\";"
    print "    text s2 = \"a \";"
    print "    afiseaza(s1 < s2);"
    print "    text s3 = \"a\\t\";"
    print "    afiseaza(s3 == s3);"
    print "    afiseaza(adevarat si fals);"
    print "    afiseaza(nu (1 > 2));"
    print "sfarsit"
}' >"$director/flux.ro"

awk '
function urmator() {
    seed = (seed * 1103 + 12345) % 32768
    return seed
}
BEGIN {
    seed = 97531
    print "incepe"
    print "    functie intreg dublu(intreg x) { returneaza x * 2; }"
    print "    functie intreg creste(intreg* p) {"
    print "        *p = *p + 1;"
    print "        returneaza *p;"
    print "    }"
    print "    functie text lipesteText(text a, text b) { returneaza a + b; }"
    print "    functie text textDinIntreg(intreg x) { returneaza text(x); }"
    print "    functie text textDinReal(real r) { returneaza text(r); }"
    print "    functie text textDinLogic(logic ok) { returneaza text(ok); }"
    print "    functie intreg intregDinText(text s) { returneaza intreg(s); }"
    print "    functie real realDinText(text s) { returneaza real(s); }"
    print "    intreg suma = 0;"
    for (i = 0; i < 25; i++) {
        seed = urmator(); a = seed % 13 - 6
        seed = urmator(); b = seed % 11 - 5
        seed = urmator(); d = seed % 9 + 1
        seed = urmator(); op = seed % 5
        if (op == 0) opText = "+"
        else if (op == 1) opText = "-"
        else if (op == 2) opText = "*"
        else if (op == 3) opText = "/"
        else opText = "%"
        if (opText == "/" || opText == "%")
            expr = sprintf("(%d %s %d)", a, opText, d)
        else
            expr = sprintf("(%d %s %d)", a, opText, b)
        printf "    intreg v%d = %s;\n", i, expr
        printf "    afiseaza(v%d);\n", i
        printf "    suma = suma + v%d;\n", i
        seed = urmator()
        r1 = sprintf("%d.%02d", seed % 41 - 20, seed % 100)
        printf "    real w%d = %s * 1.5;\n", i, r1
        printf "    afiseaza(w%d);\n", i
        printf "    afiseaza(intreg(w%d));\n", i
        printf "    afiseaza(real(v%d));\n", i
    }
    print "    intreg* ptr = &suma;"
    print "    afiseaza(*ptr);"
    print "    afiseaza(creste(ptr));"
    print "    afiseaza(ptr == &suma);"
    print "    afiseaza(ptr[0]);"
    print "    ptr[0] = ptr[0] + 1;"
    print "    afiseaza(ptr[0]);"
    print "    daca (suma > 0) { afiseaza(dublu(suma)); } altfel { afiseaza(0); }"
    print "    intreg k = 0;"
    print "    cat timp (k < 3) { afiseaza(k); k = k + 1; }"
    print "    pentru (intreg j = 0; j < 3; j = j + 1) {"
    print "        daca (j == 1) { continua; }"
    print "        afiseaza(j);"
    print "    }"
    print "    text ta = \"ana\";"
    print "    text tb = \"bob\";"
    print "    afiseaza(lipesteText(ta, tb));"
    print "    afiseaza(ta < tb);"
    print "    afiseaza(ta >= tb);"
    print "    afiseaza(ta == tb);"
    print "    afiseaza(textDinIntreg(suma));"
    print "    afiseaza(textDinReal(1.25));"
    print "    afiseaza(textDinLogic(suma > 0));"
    print "    afiseaza(intregDinText(\"123\"));"
    print "    afiseaza(realDinText(\"2.5\"));"
    print "sfarsit"
}' >"$director/llvm.ro"

ruleaza_caz intreg
ruleaza_caz conversii
ruleaza_caz real
ruleaza_caz flux

if ! "$director/rompp_opt" "$director/llvm.ro" \
    -o "$director/llvm_cpp" >"$director/llvm_cpp.log" 2>&1; then
    echo "ESEC: compilarea C++ pentru testul LLVM a esuat"
    cat "$director/llvm_cpp.log"
    exit 1
fi
if ! "$director/rompp_opt" "$director/llvm.ro" --backend=llvm \
    -o "$director/llvm_ll" >"$director/llvm_ll.log" 2>&1; then
    echo "ESEC: compilarea LLVM a esuat"
    cat "$director/llvm_ll.log"
    exit 1
fi
if ! "$director/llvm_cpp" >"$director/llvm_cpp.out" 2>&1; then
    echo "ESEC: programul C++ pentru testul LLVM a esuat"
    exit 1
fi
if ! "$director/llvm_ll" >"$director/llvm_ll.out" 2>&1; then
    echo "ESEC: programul LLVM a esuat"
    exit 1
fi
if ! cmp -s "$director/llvm_cpp.out" "$director/llvm_ll.out"; then
    echo "ESEC: output diferit intre backendul C++ si backendul LLVM"
    diff -u "$director/llvm_cpp.out" "$director/llvm_ll.out" |
        head -40 || true
    exit 1
fi
echo "llvm: OK"

echo "Testul diferential optimizat vs fara optimizator a trecut."
