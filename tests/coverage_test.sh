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
compileaza_obiect optimizer optimizer
compileaza_obiect llvm_codegen llvm_codegen
compileaza_obiect main main

compileaza_test_obiect lexer_test lexer_test
compileaza_test_obiect parser_test parser_test
compileaza_test_obiect semantic_test semantic_test
compileaza_test_obiect codegen_test codegen_test
compileaza_test_obiect types_test types_test
compileaza_test_obiect advanced_test advanced_test
compileaza_test_obiect class_methods_test class_methods_test
compileaza_test_obiect inheritance_test inheritance_test
compileaza_test_obiect dynamic_arrays_test dynamic_arrays_test
compileaza_test_obiect templates_test templates_test
compileaza_test_obiect struct_order_test struct_order_test
compileaza_test_obiect diagnostics_test diagnostics_test
compileaza_test_obiect debug_symbols_test debug_symbols_test
compileaza_test_obiect control_flow_test control_flow_test
compileaza_test_obiect input_conversions_test input_conversions_test
compileaza_test_obiect multidimensional_arrays_test multidimensional_arrays_test
compileaza_test_obiect advanced_templates_test advanced_templates_test
compileaza_test_obiect optimizer_test optimizer_test
compileaza_test_obiect unary_minus_test unary_minus_test
compileaza_test_obiect foreach_test foreach_test
compileaza_test_obiect llvm_codegen_test llvm_codegen_test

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
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/advanced_test.o" \
    -o "$director/advanced_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/class_methods_test.o" \
    -o "$director/class_methods_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/inheritance_test.o" \
    -o "$director/inheritance_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/dynamic_arrays_test.o" \
    -o "$director/dynamic_arrays_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/templates_test.o" \
    -o "$director/templates_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/codegen.o" "$director/struct_order_test.o" \
    -o "$director/struct_order_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" \
    "$director/diagnostics_test.o" \
    -o "$director/diagnostics_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/codegen.o" "$director/debug_symbols_test.o" \
    -o "$director/debug_symbols_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/control_flow_test.o" \
    -o "$director/control_flow_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/input_conversions_test.o" \
    -o "$director/input_conversions_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/multidimensional_arrays_test.o" \
    -o "$director/multidimensional_arrays_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/advanced_templates_test.o" \
    -o "$director/advanced_templates_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/optimizer.o" "$director/optimizer_test.o" \
    -o "$director/optimizer_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/optimizer.o" "$director/unary_minus_test.o" \
    -o "$director/unary_minus_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/codegen.o" \
    "$director/optimizer.o" "$director/foreach_test.o" \
    -o "$director/foreach_test"
g++ --coverage \
    "$director/lexer.o" "$director/parser.o" \
    "$director/semantic.o" "$director/optimizer.o" \
    "$director/llvm_codegen.o" "$director/llvm_codegen_test.o" \
    -o "$director/llvm_codegen_test"
g++ --coverage \
    "$director/main.o" "$director/lexer.o" \
    "$director/parser.o" "$director/semantic.o" \
    "$director/codegen.o" "$director/optimizer.o" \
    "$director/llvm_codegen.o" \
    -o "$director/rompp"

"$director/lexer_test"
"$director/parser_test"
"$director/semantic_test"
"$director/codegen_test"
"$director/types_test"
"$director/advanced_test"
"$director/class_methods_test"
"$director/inheritance_test"
"$director/dynamic_arrays_test"
"$director/templates_test"
"$director/struct_order_test"
"$director/diagnostics_test"
"$director/debug_symbols_test"
"$director/control_flow_test"
"$director/input_conversions_test"
"$director/multidimensional_arrays_test"
"$director/advanced_templates_test"
"$director/optimizer_test"
"$director/unary_minus_test"
"$director/foreach_test"
"$director/llvm_codegen_test"
sh "$project/tests/driver_test.sh" \
    "$director/rompp" "$project/examples/salut.ro"

printf 'functie dublu(intreg x) {\n    returneaza x * 2;\n}' \
    >"$director/importat.ro"
cat >"$director/importuri.ro" <<'EOF'
incepe
    importa "importat.ro"   ;
    afiseaza(dublu(3));
sfarsit
EOF
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$director/importuri.ro" 6

cat >"$director/import_in_text.ro" <<'EOF'
incepe
    text s = "importa\n";
    # importa "lipsa.ro";
    // importa "lipsa.ro";
    afiseaza(s);
sfarsit
EOF
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$director/import_in_text.ro" importa

rezultat_clase="$(printf 'Salut Ana\n2006')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/clase.ro" "$rezultat_clase"

rezultat_mostenire="$(printf 'Salut Ana\n2006\nAna - Liceu')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/mostenire.ro" \
    "$rezultat_mostenire"

rezultat_tablouri="$(printf '3\n7\n3\n0')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/tablouri.ro" \
    "$rezultat_tablouri"

rezultat_sabloane="$(printf '42\nAna\n1\n2\n3\n7\n7\nSalut\nunu\n1')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/sabloane.ro" \
    "$rezultat_sabloane"

rezultat_sabloane_avansate="$(printf '5\n8\n5\nSalut lume\nAna!\n1\nexplicit\n7\n12')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/sabloane_avansate.ro" \
    "$rezultat_sabloane_avansate"

cat >"$director/ordine.ro" <<'EOF'
incepe
    clasa Copil mosteneste Parinte {
        intreg y;
        functie intreg total() {
            returneaza x + y;
        }
    }
    clasa Parinte {
        intreg x;
    }
    clasa Gazda {
        Interior i;
    }
    clasa Interior {
        intreg v;
    }
    Copil c = {1, 2};
    Interior valoare = {7};
    Gazda g = {valoare};
    afiseaza(c.total());
    afiseaza(g.i.v);
sfarsit
EOF
rezultat_ordine="$(printf '3\n7')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$director/ordine.ro" "$rezultat_ordine"

cat >"$director/sabloane_explicit.ro" <<'EOF'
incepe
    sablon T
    functie T identitate(T x) {
        returneaza x;
    }
    afiseaza("Salut " + identitate("Ana"));
    intreg[] numere = identitate([1, 2]);
    afiseaza(numere.lungime());
    afiseaza(numere[1]);
sfarsit
EOF
rezultat_sabloane_explicit="$(printf 'Salut Ana\n2\n2')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$director/sabloane_explicit.ro" \
    "$rezultat_sabloane_explicit"

cat >"$director/lant.ro" <<'EOF'
incepe
    clasa Persoana {
        text nume;
        functie nimic salut() {
            afiseaza("Salut " + nume);
        }
    }
    functie Persoana crea() {
        returneaza {"Ana"};
    }
    functie intreg[] fa() {
        returneaza [1, 2];
    }
    crea().salut();
    fa().insereaza(1, 9);
    intreg[] v = [4, 5];
    v.insereaza(2, 6);
    afiseaza(v.lungime());
    afiseaza(v.ultimul());
sfarsit
EOF
rezultat_lant="$(printf 'Salut Ana\n3\n6')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$director/lant.ro" "$rezultat_lant"

rezultat_pentru="$(printf '16\nok\nslab')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/pentru.ro" \
    "$rezultat_pentru"

rezultat_pentru_fiecare="$(printf '3\n5\n7\n15\n1\n2\n3\n4\nunu\ndoi')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/pentru_fiecare.ro" \
    "$rezultat_pentru_fiecare"

intrare_citeste="$(printf 'Ana Maria\n20\n9.5\n')"
rezultat_citeste="$(printf 'Salut Ana Maria\n21\n9.5')"
sh "$project/tests/input_integration_test.sh" \
    "$director/rompp" "$project/examples/citeste.ro" \
    "$intrare_citeste" "$rezultat_citeste"

rezultat_matrice="$(printf '2\n2\n9\n3\n7')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/matrice.ro" \
    "$rezultat_matrice"

cat >"$director/missing_import.ro" <<'EOF'
incepe
    importa "lipsa.ro";
sfarsit
EOF
cat >"$director/import_fara_text.ro" <<'EOF'
incepe
    importa sfarsit
EOF
cat >"$director/import_fara_inchidere.ro" <<'EOF'
incepe
    importa "x;
sfarsit
EOF
cat >"$director/import_fara_punct.ro" <<'EOF'
incepe
    importa "x"
sfarsit
EOF
cat >"$director/import_recursiv.ro" <<'EOF'
importa "lipsa.ro";
EOF
cat >"$director/import_recursiv_principal.ro" <<'EOF'
incepe
    importa "import_recursiv.ro";
sfarsit
EOF

for sursa in \
    missing_import.ro \
    import_fara_text.ro \
    import_fara_inchidere.ro \
    import_fara_punct.ro \
    import_recursiv_principal.ro
do
    if "$director/rompp" "$director/$sursa" \
        -o "$director/$sursa.out" >"$director/out" 2>"$director/err"; then
        echo "Importul invalid trebuia sa esueze."
        exit 1
    fi
done

for index in 0 1 2 3 4 5 6 7 8 9 10 11 12 13 14 15 16 17 18 19 20 21
do
    urmator=$((index + 1))
    printf 'importa "n%s.ro";\n' "$urmator" \
        >"$director/n${index}.ro"
done
cat >"$director/import_adanc.ro" <<'EOF'
incepe
    importa "n0.ro";
sfarsit
EOF
if "$director/rompp" "$director/import_adanc.ro" \
    -o "$director/import_adanc.out" >"$director/out" 2>"$director/err"; then
    echo "Importul prea adanc trebuia sa esueze."
    exit 1
fi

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
verifica_acoperire optimizer
verifica_acoperire llvm_codegen
verifica_acoperire main

echo "Acoperirea de linii este 100% pentru tot codul sursa."
