#!/bin/sh

set -eu

project="$(CDPATH= cd -- "$(dirname "$0")/.." && pwd)"
director="$(mktemp -d /tmp/rompp-sanitizers.XXXXXX)"

cleanup() {
    rm -rf "$director"
}

trap cleanup EXIT

surse="$project/src/lexer.cpp $project/src/parser.cpp $project/src/semantic.cpp $project/src/codegen.cpp $project/src/optimizer.cpp $project/src/llvm_codegen.cpp"

compileaza() {
    nume="$1"
    shift
    g++ -std=c++17 -O1 -g \
        -fsanitize=address,undefined \
        -fno-omit-frame-pointer \
        "$@" \
        -o "$director/$nume"
}

compileaza lexer_test "$project/src/lexer.cpp" "$project/tests/lexer_test.cpp"
compileaza parser_test "$project/src/lexer.cpp" "$project/src/parser.cpp" "$project/tests/parser_test.cpp"
compileaza semantic_test "$project/src/lexer.cpp" "$project/src/parser.cpp" "$project/src/semantic.cpp" "$project/tests/semantic_test.cpp"
compileaza codegen_test "$project/src/lexer.cpp" "$project/src/parser.cpp" "$project/src/codegen.cpp" "$project/tests/codegen_test.cpp"
compileaza types_test $surse "$project/tests/types_test.cpp"
compileaza advanced_test $surse "$project/tests/advanced_test.cpp"
compileaza class_methods_test $surse "$project/tests/class_methods_test.cpp"
compileaza inheritance_test $surse "$project/tests/inheritance_test.cpp"
compileaza dynamic_arrays_test $surse "$project/tests/dynamic_arrays_test.cpp"
compileaza templates_test $surse "$project/tests/templates_test.cpp"
compileaza struct_order_test "$project/src/lexer.cpp" "$project/src/parser.cpp" "$project/src/codegen.cpp" "$project/tests/struct_order_test.cpp"
compileaza diagnostics_test "$project/src/lexer.cpp" "$project/src/parser.cpp" "$project/src/semantic.cpp" "$project/tests/diagnostics_test.cpp"
compileaza debug_symbols_test "$project/src/lexer.cpp" "$project/src/parser.cpp" "$project/src/codegen.cpp" "$project/tests/debug_symbols_test.cpp"
compileaza control_flow_test $surse "$project/tests/control_flow_test.cpp"
compileaza input_conversions_test $surse "$project/tests/input_conversions_test.cpp"
compileaza multidimensional_arrays_test $surse "$project/tests/multidimensional_arrays_test.cpp"
compileaza advanced_templates_test $surse "$project/tests/advanced_templates_test.cpp"
compileaza optimizer_test $surse "$project/tests/optimizer_test.cpp"
compileaza unary_minus_test $surse "$project/tests/unary_minus_test.cpp"
compileaza foreach_test $surse "$project/tests/foreach_test.cpp"
compileaza llvm_codegen_test $surse "$project/tests/llvm_codegen_test.cpp"
compileaza rompp "$project/src/main.cpp" $surse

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

rezultat_mostenire="$(printf 'Salut Ana\n2006\nAna - Liceu')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/mostenire.ro" \
    "$rezultat_mostenire"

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

rezultat_sabloane_avansate="$(printf '5\n8\n5\nSalut lume\nAna!\n1\nexplicit\n7\n12')"
sh "$project/tests/integration_test.sh" \
    "$director/rompp" "$project/examples/sabloane_avansate.ro" \
    "$rezultat_sabloane_avansate"

echo "Sanitizatoarele au trecut pentru toate testele."
