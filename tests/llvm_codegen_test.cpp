#include "../src/llvm_codegen.hpp"
#include "../src/optimizer.hpp"
#include "../src/parser.hpp"
#include "../src/semantic.hpp"

#include <iostream>
#include <memory>
#include <string>
#include <utility>
#include <vector>

namespace {

int esecur = 0;

void verifica(bool conditie, const std::string& mesaj) {
    if (!conditie) {
        std::cerr << "ESEC: " << mesaj << '\n';
        ++esecur;
    }
}

bool contine(const std::string& cod, const std::string& fragment) {
    return cod.find(fragment) != std::string::npos;
}

bool contineEroare(
    const RezultatLLVM& rezultat,
    const std::string& fragment) {
    for (const auto& eroare : rezultat.erori) {
        if (eroare.mesaj.find(fragment) != std::string::npos) {
            return true;
        }
    }
    return false;
}

std::string sursaValida() {
    return
        "incepe\n"
        "    functie intreg apelTardiv(intreg x) {\n"
        "        returneaza dublu(x);\n"
        "    }\n"
        "    functie intreg dublu(intreg x) {\n"
        "        returneaza x * 2;\n"
        "    }\n"
        "    functie real media(real a, real b) {\n"
        "        returneaza (a + b) / 2.0;\n"
        "    }\n"
        "    functie logic par(intreg x) {\n"
        "        returneaza x % 2 == 0;\n"
        "    }\n"
        "    functie nimic scrie(intreg x) {\n"
        "        afiseaza(x);\n"
        "    }\n"
        "    functie intreg creste(intreg* p) {\n"
        "        *p = *p + 1;\n"
        "        returneaza *p;\n"
        "    }\n"
        "    functie real citesteReal(real* p) {\n"
        "        returneaza *p;\n"
        "    }\n"
        "    functie logic citesteLogic(logic* p) {\n"
        "        returneaza *p;\n"
        "    }\n"
        "    functie text lipeste(text a, text b) {\n"
        "        returneaza a + b;\n"
        "    }\n"
        "    functie intreg textLaIntreg(text s) {\n"
        "        returneaza intreg(s);\n"
        "    }\n"
        "    functie real textLaReal(text s) {\n"
        "        returneaza real(s);\n"
        "    }\n"
        "    functie text intLaText(intreg x) {\n"
        "        returneaza text(x);\n"
        "    }\n"
        "    functie text realLaText(real r) {\n"
        "        returneaza text(r);\n"
        "    }\n"
        "    functie text logicLaText(logic ok) {\n"
        "        returneaza text(ok);\n"
        "    }\n"
        "    functie text acelasiText(text s) {\n"
        "        returneaza text(s);\n"
        "    }\n"
        "    functie nimic comparaText(text a, text b) {\n"
        "        afiseaza(a == b);\n"
        "        afiseaza(a != b);\n"
        "        afiseaza(a < b);\n"
        "        afiseaza(a <= b);\n"
        "        afiseaza(a > b);\n"
        "        afiseaza(a >= b);\n"
        "    }\n"
        "    functie text citesteSiReturneaza() {\n"
        "        text linie = \"\";\n"
        "        citeste linie;\n"
        "        returneaza linie;\n"
        "    }\n"
        "    functie intreg calculeaza(intreg x, real r, logic ok) {\n"
        "        intreg a = x + 2;\n"
        "        a = a - 1;\n"
        "        a = a * 2;\n"
        "        a = a / 2;\n"
        "        a = a % 3;\n"
        "        real b = r + 1.5;\n"
        "        b = b - 1.5;\n"
        "        b = b * 2.0;\n"
        "        b = b / 2.0;\n"
        "        afiseaza(-a);\n"
        "        afiseaza(-b);\n"
        "        afiseaza(a < x);\n"
        "        afiseaza(a <= x);\n"
        "        afiseaza(a > x);\n"
        "        afiseaza(a >= x);\n"
        "        afiseaza(a == x);\n"
        "        afiseaza(a != x);\n"
        "        afiseaza(b < r);\n"
        "        afiseaza(b <= r);\n"
        "        afiseaza(b > r);\n"
        "        afiseaza(b >= r);\n"
        "        afiseaza(b == r);\n"
        "        afiseaza(b != r);\n"
        "        afiseaza(a < r);\n"
        "        afiseaza(ok == adevarat);\n"
        "        afiseaza(ok != fals);\n"
        "        afiseaza(par(x) si par(x + 1));\n"
        "        afiseaza(par(x) sau par(x + 1));\n"
        "        afiseaza(nu ok);\n"
        "        afiseaza(ok);\n"
        "        afiseaza(r);\n"
        "        afiseaza(intreg(r));\n"
        "        afiseaza(real(x));\n"
        "        afiseaza(intreg(ok));\n"
        "        afiseaza(real(ok));\n"
        "        afiseaza(intreg(x));\n"
        "        afiseaza(real(r));\n"
        "        daca (a > x) {\n"
        "            afiseaza(1);\n"
        "        } altfel {\n"
        "            afiseaza(2);\n"
        "        }\n"
        "        daca (a > 100) {\n"
        "            afiseaza(3);\n"
        "        }\n"
        "        cat timp (a < 3) {\n"
        "            a = a + 1;\n"
        "            daca (a == 2) {\n"
        "                continua;\n"
        "            }\n"
        "            afiseaza(a);\n"
        "        }\n"
        "        pentru (intreg i = 0; i < 4; i = i + 1) {\n"
        "            daca (i == 1) {\n"
        "                opreste;\n"
        "            }\n"
        "            afiseaza(i);\n"
        "        }\n"
        "        returneaza a;\n"
        "    }\n"
        "    functie intreg semn(intreg x) {\n"
        "        daca (x >= 0) {\n"
        "            returneaza 1;\n"
        "        } altfel {\n"
        "            returneaza -1;\n"
        "        }\n"
        "    }\n"
        "    intreg x = 5;\n"
        "    real r = 2.5;\n"
        "    logic ok = adevarat;\n"
        "    text mesaj = \"Salut\";\n"
        "    text nume = \" lume\";\n"
        "    text linie = \"\";\n"
        "    intreg citit = 0;\n"
        "    real realCitit = 0.0;\n"
        "    citeste citit;\n"
        "    citeste realCitit;\n"
        "    citeste linie;\n"
        "    afiseaza(mesaj);\n"
        "    afiseaza(lipeste(mesaj, nume));\n"
        "    afiseaza(text(mesaj));\n"
        "    afiseaza(intLaText(x));\n"
        "    afiseaza(realLaText(r));\n"
        "    afiseaza(logicLaText(ok));\n"
        "    afiseaza(textLaIntreg(\"123\"));\n"
        "    afiseaza(textLaReal(\"2.75\"));\n"
        "    afiseaza(acelasiText(mesaj));\n"
        "    comparaText(mesaj, nume);\n"
        "    afiseaza(citesteSiReturneaza());\n"
        "    text* ptext = &mesaj;\n"
        "    afiseaza(*ptext);\n"
        "    *ptext = \"Bob\";\n"
        "    afiseaza(mesaj);\n"
        "    afiseaza(ptext[0]);\n"
        "    ptext[0] = \"Ana\";\n"
        "    afiseaza(mesaj);\n"
        "    afiseaza(\"a\\nb\\tc\\\"d\\\\e\");\n"
        "    intreg* p = &x;\n"
        "    real* pr = &r;\n"
        "    logic* pok = &ok;\n"
        "    afiseaza(*p);\n"
        "    *p = *p + 1;\n"
        "    afiseaza(x);\n"
        "    afiseaza(p[0]);\n"
        "    p[0] = p[0] + 1;\n"
        "    intreg* p0 = &p[0];\n"
        "    afiseaza(*p0);\n"
        "    afiseaza(creste(&x));\n"
        "    afiseaza(p == &x);\n"
        "    afiseaza(p != &x);\n"
        "    *pr = *pr + 1.0;\n"
        "    afiseaza(citesteReal(pr));\n"
        "    *pok = fals;\n"
        "    afiseaza(citesteLogic(pok));\n"
        "    x = x + 1;\n"
        "    r = r + x;\n"
        "    ok = par(x);\n"
        "    scrie(apelTardiv(x));\n"
        "    afiseaza(dublu(x));\n"
        "    afiseaza(media(x, 2));\n"
        "    afiseaza(par(x));\n"
        "    afiseaza(calculeaza(x, r, ok));\n"
        "    afiseaza(semn(x));\n"
        "    afiseaza(intreg(realCitit));\n"
        "    afiseaza(real(citit));\n"
        "    afiseaza(2.0);\n"
        "    afiseaza(2.5);\n"
        "    afiseaza(10000000000.0 * 10000000000.0);\n"
        "sfarsit\n";
}

void verificaGenereazaValid() {
    const std::string sursa = sursaValida();
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    Program program = parser.analizeaza();
    verifica(parser.erori().empty(),
             "programul LLVM valid se parseaza");
    VerificatorSemantic verificator;
    verifica(verificator.verifica(program).empty(),
             "programul LLVM valid este valid semantic");
    OptimizatorAST optimizator;
    optimizator.optimizeaza(program);
    GeneratorCodLLVM generator;
    const RezultatLLVM rezultat = generator.genereaza(program);
    verifica(rezultat.erori.empty(),
             "programul LLVM valid se genereaza fara erori");
    const std::string& cod = rezultat.cod;
    verifica(contine(cod, "source_filename = \"rompp\"") &&
                 contine(cod, "@rompp_fmt_int") &&
                 contine(cod, "@rompp_fmt_real") &&
                 contine(cod, "@rompp_fmt_text") &&
                 contine(cod, "@rompp_fmt_citeste_int") &&
                 contine(cod, "@rompp_fmt_citeste_real") &&
                 contine(cod, "declare i32 @printf(i8*, ...)") &&
                 contine(cod, "declare i32 @scanf(i8*, ...)") &&
                 contine(cod, "declare i8* @rompp_rt_text_concat") &&
                 contine(cod, "declare i8* @rompp_rt_text_read()"),
             "antetul modulului LLVM este generat");
    verifica(contine(cod,
                     "define i32 @rompp_fn_apelTardiv(i32 %arg0)") &&
                 contine(cod, "call i32 @rompp_fn_dublu"),
             "apelul catre o functie definita mai tarziu este generat");
    verifica(contine(cod, "define double @rompp_fn_media(") &&
                 contine(cod, "define i1 @rompp_fn_par(") &&
                 contine(cod, "define void @rompp_fn_scrie(") &&
                 contine(cod,
                         "define i32 @rompp_fn_creste(i32* %arg0)") &&
                 contine(cod,
                         "define double @rompp_fn_citesteReal("
                         "double* %arg0)") &&
                 contine(cod,
                         "define i1 @rompp_fn_citesteLogic("
                         "i1* %arg0)") &&
                 contine(cod,
                         "define i8* @rompp_fn_lipeste("
                         "i8* %arg0, i8* %arg1)") &&
                 contine(cod, "define i8* @rompp_fn_intLaText") &&
                 contine(cod, "define double @rompp_fn_textLaReal") &&
                 contine(cod, "define i32 @main()"),
             "semnaturile functiilor si main sunt generate");
    verifica(contine(cod, "alloca i32*") &&
                 contine(cod, "alloca double*") &&
                 contine(cod, "alloca i1*") &&
                 contine(cod, "alloca i8**") &&
                 contine(cod, "icmp eq i32*") &&
                 contine(cod, "icmp ne i32*") &&
                 contine(cod, "getelementptr i32, i32* ") &&
                 contine(cod, "getelementptr i8*, i8** "),
             "pointerii scalari sunt generati");
    verifica(contine(cod, "store i8*") &&
                 contine(cod, "load i8*") &&
                 contine(cod, "call i8* @rompp_rt_text_concat") &&
                 contine(cod, "call i32 @rompp_rt_text_to_int") &&
                 contine(cod, "call double @rompp_rt_text_to_real") &&
                 contine(cod, "call i8* @rompp_rt_text_from_int") &&
                 contine(cod, "call i8* @rompp_rt_text_from_real") &&
                 contine(cod, "call i8* @rompp_rt_text_from_bool") &&
                 contine(cod, "call i32 @rompp_rt_text_compare") &&
                 contine(cod, "call i8* @rompp_rt_text_read") &&
                 contine(cod, "icmp eq i32") &&
                 contine(cod, "icmp slt i32"),
             "operatiile si conversiile text sunt generate");
    verifica(contine(cod, "@rompp_str_0 = private unnamed_addr constant") &&
                 contine(cod, "[4 x i8] c\"%s\\0A\\00\"") &&
                 contine(cod, "c\"\\61\\0A\\62\\09\\63\\22\\64\\5C\\65\\00\"") &&
                 contine(cod, "getelementptr inbounds i8, i8* @rompp_fmt_text"),
             "literalele si formatarea text sunt generate");
    verifica(contine(cod, "add i32") && contine(cod, "sub i32") &&
                 contine(cod, "mul i32") && contine(cod, "sdiv i32") &&
                 contine(cod, "srem i32") &&
                 contine(cod, "sub i32 0,"),
             "operatiile intregi sunt generate");
    verifica(contine(cod, "fadd double") &&
                 contine(cod, "fsub double") &&
                 contine(cod, "fmul double") &&
                 contine(cod, "fdiv double") &&
                 contine(cod, "fneg double"),
             "operatiile reale sunt generate");
    verifica(contine(cod, "sitofp i32") &&
                 contine(cod, "fptosi double") &&
                 contine(cod, "select i1 ") &&
                 contine(cod, "fcmp oeq double") &&
                 contine(cod, "fcmp une double") &&
                 contine(cod, "fcmp olt double") &&
                 contine(cod, "fcmp ole double") &&
                 contine(cod, "fcmp ogt double") &&
                 contine(cod, "fcmp oge double"),
             "conversiile si comparatiile reale sunt generate");
    verifica(contine(cod, "icmp eq i32") &&
                 contine(cod, "icmp ne i32") &&
                 contine(cod, "icmp slt i32") &&
                 contine(cod, "icmp sle i32") &&
                 contine(cod, "icmp sgt i32") &&
                 contine(cod, "icmp sge i32"),
             "comparatiile intregi sunt generate");
    verifica(contine(cod, "icmp eq i1") &&
                 contine(cod, "icmp ne i1") &&
                 contine(cod, "xor i1") &&
                 contine(cod, "zext i1"),
             "operatiile logice sunt generate");
    verifica(contine(cod, "load i32,") &&
                 contine(cod, "load double,") &&
                 contine(cod, "load i1,") &&
                 contine(cod, "store i32") &&
                 contine(cod, "store double") &&
                 contine(cod, "store i1"),
             "incarcarile si stocarile sunt generate");
    verifica(contine(cod, "define i32 @rompp_fn_calculeaza(") &&
                 contine(cod, "ret i1") && contine(cod, "ret double") &&
                 contine(cod, "ret void") &&
                 contine(cod, "unreachable"),
             "retururile si terminatoarele sunt generate");
    verifica(contine(cod, "call void @rompp_fn_scrie(") &&
                 contine(cod, "call i32 (i8*, ...) @printf(") &&
                 contine(cod, "call i32 (i8*, ...) @scanf(") &&
                 contine(cod, "getelementptr inbounds i8, i8* "
                              "@rompp_fmt_int"),
             "apelurile void si afisarea sunt generate");
    verifica(contine(cod, "br label %") && contine(cod, "br i1 "),
             "siturile si ramurile sunt generate");
    verifica(contine(cod, "2.0") && contine(cod, "2.5") &&
                 contine(cod, "1.0e+20"),
             "constantele reale sunt formatate pentru LLVM");
    verifica(!contine(cod, "phi "),
             "nu se foloseste phi inutil");
}

Program parseazaSimplu(const std::string& sursa) {
    Lexer lexer(sursa);
    Parser parser(lexer.analizeaza());
    return parser.analizeaza();
}

RezultatLLVM genereazaSimplu(const std::string& sursa) {
    Program program = parseazaSimplu(sursa);
    GeneratorCodLLVM generator;
    return generator.genereaza(program);
}

void verificaEroriSursa() {
    const auto eroareStructura = genereazaSimplu(
        "incepe\n"
        "    clasa P {\n"
        "        intreg x;\n"
        "    }\n"
        "sfarsit\n");
    verifica(eroareStructura.erori.size() == 1 &&
                 contineEroare(eroareStructura,
                               "structuri sau clase"),
             "structurile sunt respinse de backendul LLVM");

    const auto eroareSablon = genereazaSimplu(
        "incepe\n"
        "    sablon T\n"
        "    functie T identitate(T x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "sfarsit\n");
    verifica(contineEroare(eroareSablon, "sabloane"),
             "sabloanele sunt respinse de backendul LLVM");

    const auto eroareRetur = genereazaSimplu(
        "incepe\n"
        "    functie intreg[] f() {\n"
        "        returneaza [1];\n"
        "    }\n"
        "sfarsit\n");
    verifica(contineEroare(eroareRetur,
                           "numai tipuri intreg, real, logic sau text"),
             "returul tablou este respins de backendul LLVM");

    const auto eroareParametru = genereazaSimplu(
        "incepe\n"
        "    functie intreg f(intreg[] v) {\n"
        "        returneaza 1;\n"
        "    }\n"
        "sfarsit\n");
    verifica(contineEroare(eroareParametru,
                           "numai tipuri intreg, real, logic sau text"),
             "parametrul tablou este respins de backendul LLVM");

    const auto eroareDeclarare = genereazaSimplu(
        "incepe\n"
        "    intreg[] v = [1];\n"
        "sfarsit\n");
    verifica(contineEroare(eroareDeclarare,
                           "variabile intreg, real, logic sau text"),
             "variabila tablou este respinsa de backendul LLVM");

    const auto eroareTablou = genereazaSimplu(
        "incepe\n"
        "    text s = \"x\";\n"
        "    intreg[] v = [1];\n"
        "sfarsit\n");
    verifica(contineEroare(eroareTablou,
                           "variabile intreg, real, logic sau text"),
             "variabila tablou este respinsa dupa o variabila text");

    const auto citesteValid = genereazaSimplu(
        "incepe\n"
        "    intreg x = 0;\n"
        "    text s = \"\";\n"
        "    citeste x;\n"
        "    citeste s;\n"
        "sfarsit\n");
    verifica(citesteValid.erori.empty() &&
                 contine(citesteValid.cod, "@scanf") &&
                 contine(citesteValid.cod,
                         "@rompp_fmt_citeste_int") &&
                 contine(citesteValid.cod,
                         "call i8* @rompp_rt_text_read()"),
             "citeste intreg si text este generat");

    const auto eroareCiteste = genereazaSimplu(
        "incepe\n"
        "    logic ok = adevarat;\n"
        "    citeste ok;\n"
        "sfarsit\n");
    verifica(contineEroare(eroareCiteste,
                           "citeste numai pentru intreg, real si text"),
             "citeste logic este respins de backendul LLVM");

    const auto eroareCitesteNedeclarat = genereazaSimplu(
        "incepe\n"
        "    citeste x;\n"
        "sfarsit\n");
    verifica(contineEroare(eroareCitesteNedeclarat,
                           "variabila nu este declarata"),
             "citeste fara declaratie este raportat");

    const auto textValid = genereazaSimplu(
        "incepe\n"
        "    text s = \"x\";\n"
        "    text* p = &s;\n"
        "    citeste s;\n"
        "    afiseaza(s);\n"
        "    afiseaza(text(s));\n"
        "    afiseaza(text(2));\n"
        "    afiseaza(text(2.5));\n"
        "    afiseaza(text(adevarat));\n"
        "    afiseaza(intreg(s));\n"
        "    afiseaza(real(s));\n"
        "    afiseaza(s + \"y\");\n"
        "    afiseaza(s == \"x\");\n"
        "    afiseaza(s != \"x\");\n"
        "    afiseaza(s < \"x\");\n"
        "    afiseaza(s <= \"x\");\n"
        "    afiseaza(s > \"x\");\n"
        "    afiseaza(s >= \"x\");\n"
        "    afiseaza(*p);\n"
        "    *p = \"z\";\n"
        "    afiseaza(p == &s);\n"
        "    afiseaza(p != &s);\n"
        "    afiseaza(\"a\\nb\\tc\\\"d\\\\e\");\n"
        "sfarsit\n");
    verifica(textValid.erori.empty() &&
                 contine(textValid.cod, "alloca i8**") &&
                 contine(textValid.cod, "icmp eq i8**") &&
                 contine(textValid.cod, "call i8* @rompp_rt_text_read") &&
                 contine(textValid.cod, "call i32 @rompp_rt_text_to_int") &&
                 contine(textValid.cod, "call double @rompp_rt_text_to_real") &&
                 contine(textValid.cod, "call i8* @rompp_rt_text_concat") &&
                 contine(textValid.cod, "icmp eq i32") &&
                 contine(textValid.cod, "icmp slt i32"),
             "operatiile cu text sunt generate de backendul LLVM");

    const auto eroareTextBinar = genereazaSimplu(
        "incepe\n"
        "    text s = \"x\";\n"
        "    afiseaza(s + 1);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareTextBinar,
                           "operatiile cu text necesita doua texte"),
             "operatia binara mixta cu text este respinsa");

    const auto eroareTextComparatie = genereazaSimplu(
        "incepe\n"
        "    text s = \"x\";\n"
        "    afiseaza(s == 1);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareTextComparatie,
                           "comparatia cu text necesita doua texte"),
             "comparatia mixta cu text este respinsa");

    const auto eroareConversieText = genereazaSimplu(
        "incepe\n"
        "    intreg x = 1;\n"
        "    intreg* p = &x;\n"
        "    afiseaza(text(p));\n"
        "sfarsit\n");
    verifica(contineEroare(eroareConversieText,
                           "conversia nu este suportata"),
             "conversia unui pointer la text este respinsa");

    const auto eroareIndexareBaza = genereazaSimplu(
        "incepe\n"
        "    intreg x = 1;\n"
        "    afiseaza(x[0]);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareIndexareBaza,
                           "indexarea LLVM suporta numai pointeri scalari"),
             "indexarea unei valori care nu este pointer este respinsa");

    const auto eroareIndexareIndex = genereazaSimplu(
        "incepe\n"
        "    intreg x = 1;\n"
        "    intreg* p = &x;\n"
        "    afiseaza(p[adevarat]);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareIndexareIndex,
                           "indexul in backendul LLVM trebuie sa fie intreg"),
             "indexul care nu este intreg este respins");

    Program declarareNimic;
    TipValoare tipNimic;
    tipNimic.tip = TipData::Nimic;
    declarareNimic.instructiuni.push_back(
        std::make_unique<Declarare>(
            tipNimic, "x", std::make_unique<ExpresieNumar>(1),
            Pozitie{1, 1}));
    GeneratorCodLLVM generatorNimic;
    verifica(contineEroare(generatorNimic.genereaza(declarareNimic),
                           "variabile intreg, real, logic sau text"),
             "declararea de tip nimic este respinsa");

    const auto eroareFiecare = genereazaSimplu(
        "incepe\n"
        "    pentru fiecare x in [1, 2] {\n"
        "        afiseaza(x);\n"
        "    }\n"
        "sfarsit\n");
    verifica(contineEroare(eroareFiecare, "bucla pentru fiecare"),
             "pentru fiecare este respins de backendul LLVM");

    const auto eroareAfisarePointer = genereazaSimplu(
        "incepe\n"
        "    intreg x = 0;\n"
        "    intreg* p = &x;\n"
        "    afiseaza(p);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareAfisarePointer,
                           "afisarea pointerilor"),
             "afisarea unui pointer este respinsa");

    const auto eroareAdresaPointer = genereazaSimplu(
        "incepe\n"
        "    intreg x = 0;\n"
        "    intreg* p = &x;\n"
        "    afiseaza(&p);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareAdresaPointer,
                           "adresa unui pointer nu este suportata"),
             "adresa unui pointer este respinsa");

    const auto eroareComparatiePointer = genereazaSimplu(
        "incepe\n"
        "    intreg x = 0;\n"
        "    intreg* p = &x;\n"
        "    afiseaza(p < &x);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareComparatiePointer,
                           "comparatia pointerilor suporta numai"),
             "comparatia de ordine pe pointeri este respinsa");

    const auto eroareComparatieTipPointer = genereazaSimplu(
        "incepe\n"
        "    intreg x = 0;\n"
        "    real r = 0.0;\n"
        "    intreg* p = &x;\n"
        "    real* q = &r;\n"
        "    afiseaza(p == q);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareComparatieTipPointer,
                           "pointeri de acelasi tip"),
             "comparatia pointerilor de tipuri diferite este respinsa");

    const auto eroareExpresieMain = genereazaSimplu(
        "incepe\n"
        "    afiseaza([1, 2]);\n"
        "    afiseaza(2);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareExpresieMain,
                           "nu suporta inca aceasta expresie"),
             "expresia lista este respinsa in main");

    const auto eroareExpresieFunctie = genereazaSimplu(
        "incepe\n"
        "    functie intreg f() {\n"
        "        afiseaza([1]);\n"
        "        returneaza 1;\n"
        "    }\n"
        "    afiseaza(f());\n"
        "sfarsit\n");
    verifica(contineEroare(eroareExpresieFunctie,
                           "nu suporta inca aceasta expresie"),
             "expresia lista este respinsa in functie");
}

Program programAfisare(std::unique_ptr<Expresie> expresie) {
    Program program;
    program.instructiuni.push_back(
        std::make_unique<Afisare>(std::move(expresie), Pozitie{1, 1}));
    return program;
}

std::unique_ptr<Expresie> realLLVM(double valoare) {
    return std::make_unique<ExpresieNumarReal>(valoare, "1.0");
}

void verificaEroriConversiiSiFunctii() {
    GeneratorCodLLVM generator;
    const auto eroareDeclarare = genereazaSimplu(
        "incepe\n"
        "    real r = adevarat;\n"
        "sfarsit\n");
    verifica(contineEroare(eroareDeclarare, "conversie"),
             "conversia din declarare este respinsa");

    const auto eroareAtribuire = genereazaSimplu(
        "incepe\n"
        "    real r = 2.5;\n"
        "    r = adevarat;\n"
        "sfarsit\n");
    verifica(contineEroare(eroareAtribuire, "conversie"),
             "conversia din atribuire este respinsa");

    const auto eroareRetur = genereazaSimplu(
        "incepe\n"
        "    functie real f() {\n"
        "        returneaza adevarat;\n"
        "    }\n"
        "sfarsit\n");
    verifica(contineEroare(eroareRetur, "conversie"),
             "conversia din returneaza este respinsa");

    const auto eroareArgument = genereazaSimplu(
        "incepe\n"
        "    functie real f(real x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    afiseaza(f(adevarat));\n"
        "sfarsit\n");
    verifica(contineEroare(eroareArgument, "conversie"),
             "conversia din argumentul apelului este respinsa");

    const auto eroareVariabila = genereazaSimplu(
        "incepe\n"
        "    afiseaza(y);\n"
        "sfarsit\n");
    verifica(contineEroare(eroareVariabila,
                           "variabila nu este declarata"),
             "variabila nedeclarata este raportata");

    const auto eroareAtribuireNedeclarata = genereazaSimplu(
        "incepe\n"
        "    y = 1;\n"
        "sfarsit\n");
    verifica(contineEroare(eroareAtribuireNedeclarata,
                           "variabila nu este declarata"),
             "atribuirea catre o variabila nedeclarata este raportata");

    const auto eroareNimic = genereazaSimplu(
        "incepe\n"
        "    functie nimic f() {\n"
        "    }\n"
        "    afiseaza(f());\n"
        "sfarsit\n");
    verifica(contineEroare(eroareNimic,
                           "nu se poate afisa o functie nimic"),
             "afisarea unei functii nimic este respinsa");

    const auto eroareNumarArgumente = genereazaSimplu(
        "incepe\n"
        "    functie intreg f(intreg x) {\n"
        "        returneaza x;\n"
        "    }\n"
        "    afiseaza(f());\n"
        "sfarsit\n");
    verifica(contineEroare(eroareNumarArgumente,
                           "numarul de argumente nu este suportat"),
             "numarul de argumente este verificat");

    const auto eroareFunctieLipsa = genereazaSimplu(
        "incepe\n"
        "    afiseaza(lipsa(1));\n"
        "sfarsit\n");
    verifica(contineEroare(eroareFunctieLipsa,
                           "functia nu este declarata"),
             "functia lipsa este raportata");

    Program atribuireInvalida;
    atribuireInvalida.instructiuni.push_back(
        std::make_unique<Atribuire>(
            std::make_unique<ExpresieNumar>(1),
            std::make_unique<ExpresieNumar>(2),
            Pozitie{1, 1}));
    verifica(contineEroare(generator.genereaza(atribuireInvalida),
                           "expresia nu are o adresa suportata"),
             "atribuirea catre o expresie este respinsa");

    Program opresteInAfara;
    opresteInAfara.instructiuni.push_back(
        std::make_unique<Opreste>(Pozitie{1, 1}));
    verifica(contineEroare(generator.genereaza(opresteInAfara),
                           "opreste nu este in interiorul unei bucle"),
             "opreste in afara buclei este respins");

    Program continuaInAfara;
    continuaInAfara.instructiuni.push_back(
        std::make_unique<Continua>(Pozitie{1, 1}));
    verifica(contineEroare(generator.genereaza(continuaInAfara),
                           "continua nu este in interiorul unei bucle"),
             "continua in afara buclei este respins");
}

void verificaEroriExpresii() {
    GeneratorCodLLVM generator;
    Program minusLogic = programAfisare(
        std::make_unique<ExpresieMinus>(
            std::make_unique<ExpresieLogic>(true)));
    verifica(contineEroare(generator.genereaza(minusLogic),
                           "minusul unar necesita o valoare numerica"),
             "minusul pe logic este respins");

    Program realModulo = programAfisare(
        std::make_unique<ExpresieBinara>(
            '%', realLLVM(1.0), realLLVM(2.0)));
    verifica(contineEroare(generator.genereaza(realModulo),
                           "operatorul nu este suportat pentru valori reale"),
             "modulo pe real este respins");

    Program intOperator = programAfisare(
        std::make_unique<ExpresieBinara>(
            '&', std::make_unique<ExpresieNumar>(1),
            std::make_unique<ExpresieNumar>(2)));
    verifica(contineEroare(generator.genereaza(intOperator),
                           "operatorul binar nu este suportat"),
             "operatorul binar necunoscut este respins");

    Program operanziLogici = programAfisare(
        std::make_unique<ExpresieBinara>(
            '+', std::make_unique<ExpresieLogic>(true),
            std::make_unique<ExpresieLogic>(false)));
    verifica(contineEroare(generator.genereaza(operanziLogici),
                           "operatiile numerice necesita valori numerice"),
             "operatiile numerice pe logic sunt respinse");

    Program realSiLogic = programAfisare(
        std::make_unique<ExpresieBinara>(
            '+', realLLVM(1.0),
            std::make_unique<ExpresieLogic>(true)));
    verifica(contineEroare(generator.genereaza(realSiLogic),
                           "conversie"),
             "amestecul real si logic este respins");

    Program comparatieLogica = programAfisare(
        std::make_unique<ExpresieComparatie>(
            "<", std::make_unique<ExpresieLogic>(true),
            std::make_unique<ExpresieLogic>(false)));
    verifica(contineEroare(generator.genereaza(comparatieLogica),
                           "comparatia logic este suportata numai"),
             "comparatia logica invalida este respinsa");

    Program comparatieRealInvalida = programAfisare(
        std::make_unique<ExpresieComparatie>(
            "?", realLLVM(1.0), realLLVM(2.0)));
    verifica(contineEroare(generator.genereaza(comparatieRealInvalida),
                           "operatorul de comparatie nu este suportat"),
             "operatorul de comparatie real invalid este respins");

    Program comparatieIntInvalida = programAfisare(
        std::make_unique<ExpresieComparatie>(
            "?", std::make_unique<ExpresieNumar>(1),
            std::make_unique<ExpresieNumar>(2)));
    verifica(contineEroare(generator.genereaza(comparatieIntInvalida),
                           "operatorul de comparatie nu este suportat"),
             "operatorul de comparatie intreg invalid este respins");

    Program comparatieTextInvalida = programAfisare(
        std::make_unique<ExpresieComparatie>(
            "?", std::make_unique<ExpresieText>("a"),
            std::make_unique<ExpresieText>("b")));
    verifica(contineEroare(generator.genereaza(comparatieTextInvalida),
                           "operatorul de comparatie nu este suportat"),
             "operatorul de comparatie text invalid este respins");

    Program comparatieTipuri = programAfisare(
        std::make_unique<ExpresieComparatie>(
            "==", std::make_unique<ExpresieLogic>(true),
            std::make_unique<ExpresieNumar>(1)));
    verifica(contineEroare(generator.genereaza(comparatieTipuri),
                           "comparatiile necesita valori numerice sau logice"),
             "comparatia dintre logic si intreg este respinsa");

    Program comparatieRealLogic = programAfisare(
        std::make_unique<ExpresieComparatie>(
            "==", realLLVM(1.0),
            std::make_unique<ExpresieLogic>(true)));
    verifica(contineEroare(generator.genereaza(comparatieRealLogic),
                           "conversie"),
             "comparatia dintre real si logic este respinsa");

    Program conversieTintaInvalida = programAfisare(
        std::make_unique<ExpresieConversie>(
            TipData::Logic,
            std::make_unique<ExpresieLogic>(true),
            Pozitie{1, 1}));
    verifica(contineEroare(generator.genereaza(conversieTintaInvalida),
                           "conversia nu este suportata"),
             "tinta de conversie necunoscuta este respinsa");

    const auto conversieIntregInvalid = genereazaSimplu(
        "incepe\n"
        "    functie nimic f() {\n"
        "    }\n"
        "    afiseaza(intreg(f()));\n"
        "sfarsit\n");
    verifica(contineEroare(conversieIntregInvalid,
                           "conversia nu este suportata"),
             "conversia din nimic la intreg este respinsa");

    const auto conversieRealInvalida = genereazaSimplu(
        "incepe\n"
        "    functie nimic f() {\n"
        "    }\n"
        "    afiseaza(real(f()));\n"
        "sfarsit\n");
    verifica(contineEroare(conversieRealInvalida,
                           "conversia nu este suportata"),
             "conversia din nimic la real este respinsa");

    Program dereferentiereInvalida = programAfisare(
        std::make_unique<ExpresieDereferentiere>(
            std::make_unique<ExpresieNumar>(1)));
    verifica(contineEroare(generator.genereaza(dereferentiereInvalida),
                           "dereferentierea necesita un pointer"),
             "dereferentierea unei valori simple este respinsa");

    Program atribuireDerefInvalida;
    atribuireDerefInvalida.instructiuni.push_back(
        std::make_unique<Atribuire>(
            std::make_unique<ExpresieDereferentiere>(
                std::make_unique<ExpresieNumar>(1)),
            std::make_unique<ExpresieNumar>(2),
            Pozitie{1, 1}));
    verifica(contineEroare(
                 generator.genereaza(atribuireDerefInvalida),
                 "dereferentierea necesita un pointer"),
             "atribuirea prin dereferentiere invalida este respinsa");

    Program adresaInvalida = programAfisare(
        std::make_unique<ExpresieAdresa>(
            std::make_unique<ExpresieNumar>(1)));
    verifica(contineEroare(generator.genereaza(adresaInvalida),
                           "expresia nu are o adresa suportata"),
             "adresa unei valori simple este respinsa");
}

} // namespace

int main() {
    verificaGenereazaValid();
    verificaEroriSursa();
    verificaEroriConversiiSiFunctii();
    verificaEroriExpresii();

    if (esecur != 0) {
        std::cerr << esecur << " verificari au esuat.\n";
        return 1;
    }

    std::cout << "Toate verificarile backendului LLVM au trecut.\n";
    return 0;
}


