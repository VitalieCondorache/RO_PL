cmake_minimum_required(VERSION 3.16)

project(rompp LANGUAGES CXX)

add_executable(rompp
    src/main.cpp
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    src/optimizer.cpp
    src/llvm_codegen.cpp
)

target_compile_features(rompp PRIVATE cxx_std_17)

target_compile_options(rompp PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

enable_testing()

add_executable(rompp_lexer_test
    src/lexer.cpp
    tests/lexer_test.cpp
)

target_compile_features(rompp_lexer_test PRIVATE cxx_std_17)

target_compile_options(rompp_lexer_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME lexer COMMAND rompp_lexer_test)

add_executable(rompp_parser_test
    src/lexer.cpp
    src/parser.cpp
    tests/parser_test.cpp
)

target_compile_features(rompp_parser_test PRIVATE cxx_std_17)

target_compile_options(rompp_parser_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME parser COMMAND rompp_parser_test)

add_executable(rompp_semantic_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    tests/semantic_test.cpp
)

target_compile_features(rompp_semantic_test PRIVATE cxx_std_17)

target_compile_options(rompp_semantic_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME semantic COMMAND rompp_semantic_test)

add_executable(rompp_codegen_test
    src/lexer.cpp
    src/parser.cpp
    src/codegen.cpp
    tests/codegen_test.cpp
)

target_compile_features(rompp_codegen_test PRIVATE cxx_std_17)

target_compile_options(rompp_codegen_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME codegen COMMAND rompp_codegen_test)

add_executable(rompp_types_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/types_test.cpp
)

target_compile_features(rompp_types_test PRIVATE cxx_std_17)

target_compile_options(rompp_types_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME types COMMAND rompp_types_test)

add_executable(rompp_advanced_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/advanced_test.cpp
)

target_compile_features(rompp_advanced_test PRIVATE cxx_std_17)

target_compile_options(rompp_advanced_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME advanced COMMAND rompp_advanced_test)

add_executable(rompp_class_methods_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/class_methods_test.cpp
)

target_compile_features(rompp_class_methods_test PRIVATE cxx_std_17)

target_compile_options(rompp_class_methods_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME class_methods COMMAND rompp_class_methods_test)

add_executable(rompp_inheritance_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/inheritance_test.cpp
)

target_compile_features(rompp_inheritance_test PRIVATE cxx_std_17)

target_compile_options(rompp_inheritance_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME inheritance COMMAND rompp_inheritance_test)

add_executable(rompp_dynamic_arrays_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/dynamic_arrays_test.cpp
)

target_compile_features(rompp_dynamic_arrays_test PRIVATE cxx_std_17)

target_compile_options(rompp_dynamic_arrays_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME dynamic_arrays COMMAND rompp_dynamic_arrays_test)

add_executable(rompp_templates_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/templates_test.cpp
)

target_compile_features(rompp_templates_test PRIVATE cxx_std_17)

target_compile_options(rompp_templates_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME templates COMMAND rompp_templates_test)

add_executable(rompp_struct_order_test
    src/lexer.cpp
    src/parser.cpp
    src/codegen.cpp
    tests/struct_order_test.cpp
)

target_compile_features(rompp_struct_order_test PRIVATE cxx_std_17)

target_compile_options(rompp_struct_order_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME struct_order COMMAND rompp_struct_order_test)

add_executable(rompp_diagnostics_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    tests/diagnostics_test.cpp
)

target_compile_features(rompp_diagnostics_test PRIVATE cxx_std_17)

target_compile_options(rompp_diagnostics_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME diagnostics COMMAND rompp_diagnostics_test)

add_executable(rompp_debug_symbols_test
    src/lexer.cpp
    src/parser.cpp
    src/codegen.cpp
    tests/debug_symbols_test.cpp
)

target_compile_features(rompp_debug_symbols_test PRIVATE cxx_std_17)

target_compile_options(rompp_debug_symbols_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME debug_symbols COMMAND rompp_debug_symbols_test)

add_executable(rompp_control_flow_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/control_flow_test.cpp
)

target_compile_features(rompp_control_flow_test PRIVATE cxx_std_17)

target_compile_options(rompp_control_flow_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME control_flow COMMAND rompp_control_flow_test)

add_executable(rompp_input_conversions_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/input_conversions_test.cpp
)

target_compile_features(rompp_input_conversions_test PRIVATE cxx_std_17)

target_compile_options(rompp_input_conversions_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME input_conversions COMMAND rompp_input_conversions_test)

add_executable(rompp_multidimensional_arrays_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/multidimensional_arrays_test.cpp
)

target_compile_features(rompp_multidimensional_arrays_test PRIVATE cxx_std_17)

target_compile_options(rompp_multidimensional_arrays_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME multidimensional_arrays
    COMMAND rompp_multidimensional_arrays_test
)

add_executable(rompp_advanced_templates_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    tests/advanced_templates_test.cpp
)

target_compile_features(rompp_advanced_templates_test PRIVATE cxx_std_17)

target_compile_options(rompp_advanced_templates_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(
    NAME advanced_templates
    COMMAND rompp_advanced_templates_test
)

add_executable(rompp_optimizer_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    src/optimizer.cpp
    tests/optimizer_test.cpp
)

target_compile_features(rompp_optimizer_test PRIVATE cxx_std_17)

target_compile_options(rompp_optimizer_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME optimizer COMMAND rompp_optimizer_test)

add_executable(rompp_unary_minus_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    src/optimizer.cpp
    tests/unary_minus_test.cpp
)

target_compile_features(rompp_unary_minus_test PRIVATE cxx_std_17)

target_compile_options(rompp_unary_minus_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME unary_minus COMMAND rompp_unary_minus_test)

add_executable(rompp_foreach_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/codegen.cpp
    src/optimizer.cpp
    tests/foreach_test.cpp
)

target_compile_features(rompp_foreach_test PRIVATE cxx_std_17)

target_compile_options(rompp_foreach_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME for_each COMMAND rompp_foreach_test)

add_executable(rompp_llvm_codegen_test
    src/lexer.cpp
    src/parser.cpp
    src/semantic.cpp
    src/optimizer.cpp
    src/llvm_codegen.cpp
    tests/llvm_codegen_test.cpp
)

target_compile_features(rompp_llvm_codegen_test PRIVATE cxx_std_17)

target_compile_options(rompp_llvm_codegen_test PRIVATE
    -Wall
    -Wextra
    -Wpedantic
)

add_test(NAME llvm_codegen COMMAND rompp_llvm_codegen_test)

add_test(
    NAME integration
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/salut.ro
        7
)

add_test(
    NAME driver
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/driver_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/salut.ro
)

add_test(
    NAME integration_daca
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/daca.ro
        5
)

add_test(
    NAME integration_cat_timp
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/cat_timp.ro
        "0\n1\n2"
)

add_test(
    NAME integration_functie
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/functie.ro
        5
)

add_test(
    NAME integration_tipuri
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/tipuri.ro
        "Salut Ana\n5\n14.5\n1"
)

add_test(
    NAME integration_importuri
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/importuri.ro
        6
)

add_test(
    NAME integration_avansat
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/avansat.ro
        "2\nBob\n4\nBuna\n120"
)

add_test(
    NAME integration_clase
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/clase.ro
        "Salut Ana\n2006"
)

add_test(
    NAME integration_mostenire
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/mostenire.ro
        "Salut Ana\n2006\nAna - Liceu"
)

add_test(
    NAME integration_tablouri
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/tablouri.ro
        "3\n7\n3\n0"
)

add_test(
    NAME integration_sabloane
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/sabloane.ro
        "42\nAna\n1\n2\n3\n7\n7\nSalut\nunu\n1"
)

add_test(
    NAME integration_pentru
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/pentru.ro
        "16\nok\nslab"
)

add_test(
    NAME integration_sabloane_avansate
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/sabloane_avansate.ro
        "5\n8\n5\nSalut lume\nAna!\n1\nexplicit\n7\n12"
)

add_test(
    NAME integration_citeste
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/input_integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/citeste.ro
        "Ana Maria\n20\n9.5\n"
        "Salut Ana Maria\n21\n9.5"
)

add_test(
    NAME integration_matrice
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/matrice.ro
        "2\n2\n9\n3\n7"
)

add_test(
    NAME integration_pentru_fiecare
    COMMAND sh
        ${CMAKE_SOURCE_DIR}/tests/integration_test.sh
        $<TARGET_FILE:rompp>
        ${CMAKE_SOURCE_DIR}/examples/pentru_fiecare.ro
        "3\n5\n7\n15\n1\n2\n3\n4\nunu\ndoi"
)
