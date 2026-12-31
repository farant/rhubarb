/* probatio_umbrator_iudex.c - iudex linguae umbratorum
 *
 * LEX: omnis regula probatur ex UTRAQUE parte - fons qui accipi debet
 * (SANAE) et fons qui recusari debet (PRAVAE), hic cum codice culpae
 * et cum OCTETO ubi culpa iacere debet (acus in fonte).
 *
 * Typi per declarationes probantur: 'f3 a = EXPR;' accipitur solum
 * si typus expressionis f3 est (valor initialis exacte convenire
 * debet), ergo quaeque SANA typum expressionis suae asserit.
 *
 * Fons casus brevis in functionem involvitur quae parametrum
 * cuiusque typi habet (INVOLUCRUM); casus 'plenus' post praeambulum
 * solum ponitur.
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_iudex.h"
#include "umbrator_typi.h"
#include "umbrator_registrum.h"
#include "umbrator_registrum_coctum.h"
#include "piscina.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define NUMERUS(tabula) \
    ((i32)(magnitudo(tabula) / magnitudo((tabula)[0])))

#define FONS_MAXIMUS 4096

hic_manens constans character* constans PRAEAMBULUM =
    "truncus Quadrum : quadrum {\n"
    "    m4 pm;\n"
    "    f4 pv;\n"
    "    f4 vs[4];\n"
    "    m4 ms[2];\n"
    "}\n"
    "textura2 tex : 0;\n"
    "captor   cap : 0;\n"
    "structura Vertex {\n"
    "    f4 locus : positio;\n"
    "    f2 uv;\n"
    "}\n"
    "f32 dimidium (f32 a) { redde a * 0.5; }\n"
    "vacuum otium () { }\n"
    "f32 abicit (f32 a) { si (a < 0.0) { excide; } redde a; }\n";

hic_manens constans character* constans INVOLUCRUM =
    "vacuum f (f32 x, f2 v2, f3 v3, f4 v4, i32 n, i2 w2, i3 w3,\n"
    "    i4 w4,\n"
    "    b32 b, m4 m, Vertex vx)\n"
    "{\n";


/* ==================================================
 * Adiutores
 * ================================================== */

/* fontem casus componit; reddit offset ubi textus casus incipit */
interior i32
_componere (
             character* fons,
    constans character* textus,
                   b32  plenus)
{
    i32 initium;

    strcpy(fons, PRAEAMBULUM);
    si (!plenus)
    {
        strcat(fons, INVOLUCRUM);
    }
    initium = (i32)strlen(fons);
    strcat(fons, textus);
    si (!plenus)
    {
        strcat(fons, "\n}\n");
    }
    redde initium;
}

interior UmbratorIudicium*
_iudicare (
               Piscina* piscina,
    constans character* fons)
{
    UmbratorFons tabula[I];

    tabula[0].via      = "casus";
    tabula[0].textus   = fons;
    tabula[0].mensura  = (s32)strlen(fons);
    redde umbrator_iudicare(piscina, tabula, I, "casus");
}

interior vacuum
_culpas_imprimere (
    constans UmbratorIudicium* x,
           constans character* fons)
{
    i32 k;
    i32 m = xar_numerus(x->culpae);

    per (k = ZEPHYRUM; k < m; k++)
    {
        UmbratorCulpa* c = (UmbratorCulpa*)xar_obtinere(x->culpae, k);

        imprimere("      %u:%u %s", c->linea, c->columna,
            umbrator_culpa_titulus(c->codex));
        si (fons != NIHIL && c->offset >= ZEPHYRUM)
        {
            imprimere(" ad '%.12s'", fons + c->offset);
        }
        imprimere("\n");
    }
}


/* ==================================================
 * I. sanae: fontes qui accipi debent
 * ================================================== */

hic_manens constans character* constans SANAE[] = {
    /* numerus scriptus: i32 aut f32 fit */
    "f32 a = 1;",
    "f32 a = -1;",
    "f32 a = (1 + 2) * 3;",
    "i32 a = 1 + 2;",
    "f32 a = 2147483647;",
    /* arithmetica: vector cum scalari, matrix cum vectore */
    "f3 a = v3 * 2.0;",
    "f3 a = 2.0 * v3;",
    "f3 a = x * v3;",
    "i2 a = n * w2;",
    "f3 a = x - v3;",
    "f3 a = v3 * 2;",
    "f3 a = v3 + v3;",
    "f3 a = v3 / x;",
    "f3 a = -v3;",
    "f4 a = m * v4;",
    "i2 a = w2 + 1;",
    "i2 a = w2 * n;",
    "i32 a = (n << 1) & 2;",
    "i32 a = n | 1;",
    "i32 a = -n;",
    /* comparationes et logica */
    "b32 a = x < 1;",
    "b32 a = n <= 2 && x > 0.5 || b;",
    "b32 a = b == b;",
    "b32 a = !b;",
    "b32 a = n != 3;",
    "b32 a = x >= x;",
    /* ternarium */
    "f32 a = b ? 1.0 : x;",
    "f32 a = b ? 1 : x;",
    "f32 a = b ? x : 1;",
    "f3 a = b ? v3 : v3;",
    "i32 a = b ? 1 : 2;",
    "f32 a = n < 0 ? 1.0 - x : n > 1 ? x : 1.0;",
    /* membra et permutationes */
    "f32 a = v3.x;",
    "f2 a = v4.zw;",
    "f3 a = v4.rgb;",
    "f4 a = v2.xyxy;",
    "f32 a = v4.a;",
    "i2 a = w3.yx;",
    "f4 a = quadrum.pv;",
    "f4 a = quadrum.pm * v4;",
    "f32 a = quadrum.pv.w;",
    "f4 a = quadrum.vs[0];",
    "f4 a = quadrum.vs[n + 1];",
    "f3 a = quadrum.vs[i32(x)].xyz;",
    "f4 a = quadrum.ms[1] * quadrum.vs[3];",
    "i32 i; per (i = 0; i < 4; i++) { x += quadrum.vs[i].w; }",
    "f2 a = vx.uv;",
    "f32 a = vx.locus.z;",
    "f32 a = (v3 + v3).x;",
    /* constructores */
    "f4 a = f4(v3, 1.0);",
    "f4 a = f4(v2, v2);",
    "f4 a = f4(1, 2, 3, 4);",
    "f4 a = f4(x, v2, 1);",
    "f2 a = f2(n, n);",
    "f3 a = f3(x);",
    "f3 a = f3(1);",
    "i2 a = i2(v2);",
    "f2 a = f2(w2);",
    "i32 a = i32(x);",
    "f32 a = f32(n);",
    "i3 a = i3(n, w2);",
    /* functiones insitae */
    "f4 a = lege(tex, cap, v2);",
    "f4 a = lege_gradu(tex, cap, v2, 0);",
    "f4 a = lege_gradu(tex, cap, v2, x);",
    "f4 a = lege_derivatis(tex, cap, v2, v4);",
    "f4 a = onera(tex, w2);",
    "f32 a = onera(tex, w2).r;",
    "f3 a = misce(v3, v3, x);",
    "f3 a = misce(v3, v3, v3);",
    "f32 a = misce(1.0, x, 0.5);",
    "f32 a = misce(1, 2, x);",
    "f3 a = satura(v3);",
    "f32 a = satura(x);",
    "i2 a = coerce(w2, 0, n);",
    "f32 a = coerce(x, 0.0, 1);",
    "f3 a = coerce(v3, v3, x);",
    "f3 a = limen(0.5, v3);",
    "f32 a = limen(x, x);",
    "f32 a = scalare(v3, v3);",
    "f3 a = crux(v3, v3);",
    "f32 a = mensura(v2);",
    "f4 a = norma(v4);",
    "f3 a = potentia(v3, 2.4);",
    "f3 a = potentia(v3, v3);",
    "f32 a = exp(x) + radix(x);",
    "f2 a = pavimentum(v2);",
    "i32 a = absolutum(n);",
    "f3 a = absolutum(v3);",
    "f3 a = maximum(v3, 0.0);",
    "f3 a = maximum(v3, 0);",
    "i32 a = minimum(n, 3);",
    "i32 a = maximum(1, 2);",
    "f3 a = derivata_x(v3);",
    "f32 a = derivata_y(x);",
    /* functiones unitatis */
    "f32 a = dimidium(x);",
    "f32 a = dimidium(1);",
    "f32 a = dimidium(dimidium(x));",
    "f32 a = abicit(x);",
    /* sententiae */
    "f32 a; a = x; a += 1; a *= x; a /= 2.0; a -= x;",
    "f3 a; a = v3; a *= 2.0; a.x = 1; a.xy = v2; a.zx = v2;",
    "f3 a; a += v3; a *= v3; a -= x;",
    "f4 a = v4; a *= 2;",
    "f4 a; a = m * v4;",
    "Vertex s; s = vx; s.uv = v2; s.locus.w = 1.0;",
    "x = 1; v3.z = x; vx.uv.x = 2;",
    "i32 i; per (i = 0; i < 4; i++) { n = n + i; }",
    ("i32 i; i32 j; per (j = -1; j <= 2; j++) { "
        "per (i = 0; i < 1024; i++) { } }"),
    "i32 i; per (i = 0; i < 2; i++) { } per (i = 0; i < 2; i++) { }",
    "i32 i; per (i = 4; i < 0; i++) { }",
    "n++; n--;",
    "otium(); dimidium(x);",
    ("si (b) { x = 1; } alioquin si (x > 2) { x = 2; } "
        "alioquin { x = 3; }"),
    "{ f32 a = x; { f32 c = a; } }",
    "{ f32 a = x; } { f32 a = x; }",
    "x = n < 2 ? 1.0 : 2.0;",
    "si (x < 0.0) { excide; }",
    "redde;",
    "si (b) { redde; } x = 1;",
    ""
};

/* fontes pleni (post praeambulum soli) */
hic_manens constans character* constans SANAE_PLENAE[] = {
    "f32 g (f32 a) { si (a > 0.0) {redde 1;} alioquin {redde 2.0;} }",
    "f32 g (f32 a) { si (a > 0.0) { redde 1.0; } redde 0.0; }",
    "f32 g (f32 a) { { redde a; } }",
    ("f32 g (f32 a) { si (a > 0.0) { redde 1.0; } "
        "alioquin si (a < 0.0) "
        "{ redde 2.0; } alioquin { redde 3.0; } }"),
    "f3 g (f3 a) { redde a; }",
    "Vertex g (Vertex a) { redde a; }",
    ("vertex Vertex vv (f3 p, i32 k : index_verticis) { Vertex o; "
        "o.locus = f4(p, 1.0); o.uv = f2(k, 0); redde o; }"),
    ("vertex Vertex vv (f3 p) { Vertex o; "
        "o.locus = lege_gradu(tex, cap, p.xy, 0.0); "
        "o.uv = onera(tex, i2(p.xy)).xy; redde o; }"),
    ("pixelum f4 pp (Vertex v) { si (v.uv.x < 0.0) { excide; } "
        "redde lege(tex, cap, v.uv); }"),
    "pixelum vacuum pp (Vertex v) { abicit(v.uv.x); }",
    "pixelum f4 pp (Vertex v) { redde derivata_x(v.locus); }",
    /* nomen sedis non adhibitae liberum est */
    "f4 materia (f4 a) { redde a; }",
    "truncus P : propria { f4 a; m4 c; } f4 g () { redde propria.a; }",
    "captor c2 : 1; textura2 t3 : 3;",
    "structura S { f32 a; f2 c; f3 d; f4 e; }",
    /* membrum nomine functionis insitae: spatium suum */
    ("truncus P : propria { f4 satura; } f4 g () "
        "{ redde propria.satura; }")
};

interior vacuum
_sanam_probare (
        CredoContextus* c,
    constans character* textus,
                   b32  plenus)
{
           character fons[FONS_MAXIMUS];
    UmbratorIudicium* x;
      PiscinaNotatio  nota = piscina_notare(c->piscina);

    (vacuum)_componere(fons, textus, plenus);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    si (!x->sanum)
    {
        imprimere("    RECUSATA: '%s'\n", textus);
        _culpas_imprimere(x, fons);
    }
    CREDO_VERUM(x->sanum);
    CREDO_AEQUALIS_I32(xar_numerus(x->culpae), ZEPHYRUM);
    piscina_reficere(c->piscina, nota);
}

interior vacuum
_sanas_probare (
    CredoContextus* c)
{
    i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(SANAE); k++)
    {
        _sanam_probare(c, SANAE[k], FALSUM);
    }
    per (k = ZEPHYRUM; k < NUMERUS(SANAE_PLENAE); k++)
    {
        _sanam_probare(c, SANAE_PLENAE[k], VERUM);
    }
    imprimere("  sanae %u, plenae %u\n", NUMERUS(SANAE),
        NUMERUS(SANAE_PLENAE));
    CREDO_MAIOR_I32(NUMERUS(SANAE), C);
}


/* ==================================================
 * II. pravae: fontes qui recusari debent, culpa ad octetum
 * ================================================== */

nomen structura {
    constans character* textus;
                   i32  codex;
    constans character* acus;     /* ubi culpa iacet */
                   i32  vices;    /* occurrentia acus (0 = prima) */
                   b32  plenus;
} Prava;

#define PRAVA(textus, codex, acus) \
    { textus, (i32)UMBRATOR_CULPA_##codex, acus, ZEPHYRUM, FALSUM }
#define PRAVA_BIS(textus, codex, acus, vices) \
    { textus, (i32)UMBRATOR_CULPA_##codex, acus, vices, FALSUM }
#define PLENA(textus, codex, acus) \
    { textus, (i32)UMBRATOR_CULPA_##codex, acus, ZEPHYRUM, VERUM }
#define PLENA_BIS(textus, codex, acus, vices) \
    { textus, (i32)UMBRATOR_CULPA_##codex, acus, vices, VERUM }

hic_manens constans Prava PRAVAE[] = {
    /* valor initialis */
    PRAVA("f2 a = v3 * 2.0;", INITIUM_TYPUS, "v3 * 2.0"),
    PRAVA("i32 a = 1.0;", INITIUM_TYPUS, "1.0"),
    PRAVA("f32 a = n;", INITIUM_TYPUS, "n;"),
    PRAVA("f3 a = 1;", INITIUM_TYPUS, "1"),
    PRAVA("i32 a = x < 1;", INITIUM_TYPUS, "x <"),
    PRAVA("b32 a = 1;", INITIUM_TYPUS, "1"),
    PRAVA("f3 a = v4.xy;", INITIUM_TYPUS, "v4"),
    PRAVA("f4 a = quadrum.pm;", INITIUM_TYPUS, "quadrum"),
    PRAVA("f2 a = vx;", INITIUM_TYPUS, "vx"),

    /* operandi */
    PRAVA("f32 a = x + n;", OPERANDI, "+"),
    PRAVA("f3 a = v3 + v2;", OPERANDI, "+"),
    PRAVA("f4 a = v4 * m;", OPERANDI, "*"),
    PRAVA("m4 a = m + m;", OPERANDI, "+"),
    PRAVA("m4 a = m * m;", OPERANDI, "*"),
    PRAVA("f4 a = m / v4;", OPERANDI, "/"),
    PRAVA("f3 a = m * v3;", OPERANDI, "*"),
    PRAVA("i32 a = n << x;", OPERANDI, "<<"),
    PRAVA("f32 a = x & 1;", OPERANDI, "&"),
    PRAVA("f32 a = x | x;", OPERANDI, "|"),
    PRAVA("b32 a = v3 < v3;", OPERANDI, "<"),
    PRAVA("b32 a = v3 == v3;", OPERANDI, "=="),
    PRAVA("b32 a = b < b;", OPERANDI, "<"),
    PRAVA("b32 a = x && b;", OPERANDI, "&&"),
    PRAVA("b32 a = b || n;", OPERANDI, "||"),
    PRAVA("b32 a = !x;", OPERANDI, "!"),
    PRAVA("f32 a = -b;", OPERANDI, "-"),
    PRAVA("b32 a = x == n;", OPERANDI, "=="),
    PRAVA("f32 a = x * b;", OPERANDI, "*"),
    PRAVA("f2 a = vx + vx;", OPERANDI, "+"),
    PRAVA("i2 a = w2 + x;", OPERANDI, "+"),
    PRAVA("f32 a = 1 + b;", OPERANDI, "+"),

    /* ternarium et conditiones */
    PRAVA("f32 a = b ? x : n;", TERNARIUM, "?"),
    PRAVA("f3 a = b ? v3 : 1;", TERNARIUM, "?"),
    PRAVA("m4 a = b ? m : m;", TERNARIUM, "?"),
    PRAVA("Vertex a = b ? vx : vx;", TERNARIUM, "?"),
    PRAVA("f32 a = x ? 1.0 : 2.0;", CONDITIO_TYPUS, "x ?"),
    PRAVA("si (x) { }", CONDITIO_TYPUS, "x)"),
    PRAVA("si (1) { }", CONDITIO_TYPUS, "1"),
    PRAVA(
        "si (b) { } alioquin si (n) { }", CONDITIO_TYPUS, "n)"),

    /* membra et permutationes */
    PRAVA("f32 a = v2.z;", PERMUTATIO, "z"),
    PRAVA("f2 a = v4.xg;", PERMUTATIO, "xg"),
    PRAVA("f4 a = v3.xyzxy;", PERMUTATIO, "xyzxy"),
    PRAVA("f32 a = v3.q;", PERMUTATIO, "q"),
    PRAVA("f32 a = v3.a;", PERMUTATIO, "a;"),
    PRAVA("f32 a = x.x;", ACCESSUS, ".x"),
    PRAVA("f32 a = m.x;", ACCESSUS, ".x"),
    PRAVA("b32 a = b.x;", ACCESSUS, ".x"),
    PRAVA(
        "f4 a = quadrum.abest;", MEMBRUM_IGNOTUM, "abest"),
    PRAVA("f2 a = vx.abest;", MEMBRUM_IGNOTUM, "abest"),
    PRAVA("f4 a = quadrum.pv.pv;", PERMUTATIO, "pv;"),
    PRAVA("f4 a = quadrum.vs;", NON_VALOR, "quadrum"),
    PRAVA("f32 a = quadrum.vs.x;", ACCESSUS, ".x"),
    PRAVA("f4 a = quadrum.vs[4];", INDEX_EXTRA, "4]"),
    PRAVA("f4 a = quadrum.vs[1.0];", INDEX_TYPUS, "1.0"),
    PRAVA("f4 a = quadrum.vs[x];", INDEX_TYPUS, "x]"),
    PRAVA("f4 a = quadrum.pv[0];", INDICATIO, "[0]"),
    PRAVA("f32 a = v4[0];", INDICATIO, "[0]"),
    PRAVA("quadrum.vs[0] = v4;", ASSIGNATIO_SCOPUS, "quadrum"),

    /* quae valores non sunt */
    PRAVA("f4 a = quadrum;", NON_VALOR, "quadrum"),
    PRAVA("f32 a = tex;", NON_VALOR, "tex"),
    PRAVA("x = cap;", NON_VALOR, "cap"),
    PRAVA("f32 a = x + tex;", NON_VALOR, "tex"),
    PRAVA("f32 a = dimidium(tex);", NON_VALOR, "tex"),
    PRAVA("f2 a = f2(cap, x);", NON_VALOR, "cap"),
    PRAVA("f32 a = otium();", VALOR_VACUUS, "otium"),
    PRAVA("x = 1 + otium();", VALOR_VACUUS, "otium"),
    PRAVA("f32 a = ignotum;", NOMEN_IGNOTUM, "ignotum"),
    PRAVA("x = ignotum + 1;", NOMEN_IGNOTUM, "ignotum"),
    PRAVA("f32 a = dimidium;", NOMEN_NON_VALOR, "dimidium"),
    PRAVA_BIS("f32 a = f3;", NOMEN_NON_VALOR, "f3", I),
    PRAVA("f32 a = Vertex;", NOMEN_NON_VALOR, "Vertex"),
    PRAVA("f32 a = satura;", NOMEN_NON_VALOR, "satura"),
    PRAVA("f32 a = f;", NOMEN_NON_VALOR, "f;"),
    PRAVA(
        "f32 a = transitus.x;", NOMEN_IGNOTUM, "transitus"),
    PRAVA(
        "i32 a = 2147483648;", NUMERUS_NIMIUS, "2147483648"),
    PRAVA(
        "f32 a = 99999999999;", NUMERUS_NIMIUS, "99999999999"),

    /* constructores */
    PRAVA("f3 a = f3(v2);", CONSTRUCTOR, "f3(v2"),
    PRAVA("f4 a = f4(v3);", CONSTRUCTOR, "f4(v3"),
    PRAVA("f2 a = f2(1, 2, 3);", CONSTRUCTOR, "f2(1"),
    PRAVA("f4 a = f4(w2, v2);", CONSTRUCTOR, "f4(w2"),
    PRAVA("b32 a = b32(1);", CONSTRUCTOR, "b32(1"),
    PRAVA("m4 a = m4(1);", CONSTRUCTOR, "m4(1"),
    PRAVA("Vertex a = Vertex(1);", CONSTRUCTOR, "Vertex(1"),
    PRAVA("i32 a = i32(v2);", CONSTRUCTOR, "i32(v2"),
    PRAVA("f3 a = f3();", CONSTRUCTOR, "f3()"),
    PRAVA("f2 a = f2(b, b);", CONSTRUCTOR, "f2(b"),
    PRAVA("f32 a = f32(x, x);", CONSTRUCTOR, "f32(x"),
    PRAVA("f3 a = f3(m);", CONSTRUCTOR, "f3(m"),

    /* vocationes */
    PRAVA(
        "f32 a = dimidium(x, x);", ARGUMENTA_NUMERUS, "dimidium"),
    PRAVA(
        "f32 a = dimidium();", ARGUMENTA_NUMERUS, "dimidium"),
    PRAVA(
        "f3 a = satura(v3, v3);", ARGUMENTA_NUMERUS, "satura"),
    PRAVA(
        "f4 a = lege(tex, cap);", ARGUMENTA_NUMERUS, "lege"),
    PRAVA("otium(1);", ARGUMENTA_NUMERUS, "otium"),
    PRAVA("f32 a = dimidium(n);", ARGUMENTUM_TYPUS, "n)"),
    PRAVA("f32 a = dimidium(v2);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA("f32 a = dimidium(b);", ARGUMENTUM_TYPUS, "b)"),
    PRAVA(
        "f4 a = lege(cap, tex, v2);", ARGUMENTUM_TYPUS, "cap"),
    PRAVA(
        "f4 a = lege(tex, cap, v3);", ARGUMENTUM_TYPUS, "v3"),
    PRAVA_BIS(
        "f4 a = lege(tex, tex, v2);", ARGUMENTUM_TYPUS, "tex", I),
    PRAVA(
        "f4 a = lege_gradu(tex, cap, v2, n);", ARGUMENTUM_TYPUS,
        "n)"),
    PRAVA(
        "f4 a = lege_derivatis(tex, cap, v2, v2);", ARGUMENTUM_TYPUS,
        "v2)"),
    PRAVA("f4 a = onera(tex, v2);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA(
        "f4 a = onera(cap, w2);", ARGUMENTUM_TYPUS, "cap"),
    PRAVA(
        "f3 a = misce(v3, v2, x);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA(
        "f3 a = misce(v3, v3, v2);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA("f3 a = misce(v3, 1, x);", ARGUMENTUM_TYPUS, "1"),
    PRAVA("i32 a = satura(n);", ARGUMENTUM_TYPUS, "n)"),
    PRAVA(
        "f32 a = scalare(x, x);", ARGUMENTUM_TYPUS, "x, x"),
    PRAVA("f3 a = crux(v2, v2);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA("f3 a = maximum(v3, n);", ARGUMENTUM_TYPUS, "n)"),
    PRAVA(
        "f3 a = maximum(v3, v2);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA("f32 a = mensura(x);", ARGUMENTUM_TYPUS, "x)"),
    PRAVA("f32 a = norma(x);", ARGUMENTUM_TYPUS, "x)"),
    PRAVA(
        "i2 a = pavimentum(w2);", ARGUMENTUM_TYPUS, "w2)"),
    PRAVA("b32 a = absolutum(b);", ARGUMENTUM_TYPUS, "b)"),
    PRAVA("f3 a = limen(v2, v3);", ARGUMENTUM_TYPUS, "v2"),
    PRAVA(
        "f3 a = coerce(v3, n, x);", ARGUMENTUM_TYPUS, "n,"),
    PRAVA("f32 a = abest(x);", FUNCTIO_IGNOTA, "abest"),
    PRAVA("f();", RECURSIO, "f()"),
    PRAVA(
        "f32 a = (dimidium)(x);", VOCATIO_NON_NOMINIS, "(dimidium"),
    PRAVA("f32 a = v3.x(1);", VOCATIO_NON_NOMINIS, "v3"),
    PRAVA(
        "otium(0,1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16);",
        NIMIS_MULTA, "16"),

    /* nomina a lingua machinae reservata */
    PRAVA("f32 lerp = 1.0;", NOMEN_RESERVATUM, "lerp"),
    PRAVA("f4 float4x = v4;", NOMEN_RESERVATUM, "float4x"),
    PRAVA("i32 _i = 1;", NOMEN_RESERVATUM, "_i"),
    PRAVA("f32 a__b = 1.0;", NOMEN_RESERVATUM, "a__b"),
    PRAVA("f32 umbrator_k = 1.0;", NOMEN_RESERVATUM, "umbrator_k"),
    PRAVA("f32 SV_Target = 1.0;", NOMEN_RESERVATUM, "SV_Target"),
    PRAVA("f32 sample = 1.0; f32 a = sample;", NOMEN_RESERVATUM,
        "sample"),
    PLENA("f32 line (f32 a) { redde a; }", NOMEN_RESERVATUM, "line"),
    PLENA("f32 g (f32 half) { redde half; }", NOMEN_RESERVATUM, "half"),
    PLENA("structura S { f4 register; }", NOMEN_RESERVATUM, "register"),
    PLENA("structura template { f4 a; }", NOMEN_RESERVATUM, "template"),
    PLENA(
        "truncus T : materia { f4 texture; }", NOMEN_RESERVATUM,
        "texture"),
    PLENA("truncus class : materia { f4 a; }", NOMEN_RESERVATUM,
        "class"),
    PLENA("textura2 mix : 2;", NOMEN_RESERVATUM, "mix"),
    PLENA("captor Sampler9 : 2;", NOMEN_RESERVATUM, "Sampler9"),

    /* sententiae */
    PRAVA("x + 1;", SENTENTIA_INANIS, "x +"),
    PRAVA("x;", SENTENTIA_INANIS, "x;"),
    PRAVA("x == 1;", SENTENTIA_INANIS, "x =="),
    PRAVA("-x;", SENTENTIA_INANIS, "-x"),
    PRAVA("v3.x;", SENTENTIA_INANIS, "v3"),
    PRAVA("f32 a; a = x = 1;", ASSIGNATIO_INTUS, "= 1"),
    PRAVA("f32 a = n++;", ASSIGNATIO_INTUS, "++"),
    PRAVA("dimidium(x = 1);", ASSIGNATIO_INTUS, "= 1"),
    PRAVA("x = (n += 1);", ASSIGNATIO_INTUS, "+="),
    PRAVA("si (n++ < 2) { }", ASSIGNATIO_INTUS, "++"),
    PRAVA("quadrum.pv = v4;", ASSIGNATIO_SCOPUS, "quadrum"),
    PRAVA(
        "quadrum.pv.x = 1;", ASSIGNATIO_SCOPUS, "quadrum"),
    PRAVA("v3.xx = v2;", ASSIGNATIO_SCOPUS, "v3"),
    PRAVA("v4.xyx = v3;", ASSIGNATIO_SCOPUS, "v4"),
    PRAVA(
        "dimidium(x) = 1;", ASSIGNATIO_SCOPUS, "dimidium"),
    PRAVA("(x) = 1;", ASSIGNATIO_SCOPUS, "(x)"),
    PRAVA("i32 i; per (i = 0; i < 2; i++) { i = 1; }",
        ASSIGNATIO_SCOPUS,
        "i = 1;"),
    PRAVA("i32 i; per (i = 0; i < 2; i++) { i += 1; }",
        ASSIGNATIO_SCOPUS,
        "i += 1;"),
    PRAVA("x = n;", ASSIGNATIO_TYPUS, "="),
    PRAVA("v3 = v2;", ASSIGNATIO_TYPUS, "="),
    PRAVA("x += v3;", ASSIGNATIO_TYPUS, "+="),
    PRAVA("n = 1.5;", ASSIGNATIO_TYPUS, "="),
    PRAVA("vx = x;", ASSIGNATIO_TYPUS, "="),
    PRAVA("v3.xy = v3;", ASSIGNATIO_TYPUS, "="),
    PRAVA("v3 += v2;", OPERANDI, "+="),
    PRAVA("v4 *= m;", OPERANDI, "*="),
    PRAVA("n *= 2.0;", OPERANDI, "*="),
    PRAVA("b += b;", OPERANDI, "+="),
    PRAVA("x++;", INCREMENTUM, "++"),
    PRAVA("v3.x++;", INCREMENTUM, "++"),
    PRAVA("w2++;", INCREMENTUM, "++"),
    PRAVA("vx.uv--;", INCREMENTUM, "--"),
    PRAVA(
        "i32 i; per (i = 0; i < 2; i++) { i++; }", INCREMENTUM,
        "++; }"),
    PRAVA("x = 1; f32 a;", DECLARATIO_SERA, "f32 a"),
    PRAVA(
        "f32 a; a = 1; f32 c = a;", DECLARATIO_SERA, "f32 c"),
    PRAVA("si (b) { } f32 a;", DECLARATIO_SERA, "f32 a"),
    PRAVA("Ignotus a;", TYPUS_IGNOTUS, "Ignotus"),
    PRAVA("quadrum a;", TYPUS_IGNOTUS, "quadrum"),
    PRAVA("vacuum a;", TYPUS_NON_LICET, "vacuum a"),
    PRAVA("textura2 a;", TYPUS_NON_LICET, "textura2"),
    PRAVA("captor a;", TYPUS_NON_LICET, "captor"),
    PRAVA("f32 x;", NOMEN_OCCUPATUM, "x;"),
    PRAVA("f32 dimidium;", NOMEN_OCCUPATUM, "dimidium"),
    PRAVA("f32 satura;", NOMEN_OCCUPATUM, "satura"),
    PRAVA_BIS("f32 f3;", NOMEN_OCCUPATUM, "f3", I),
    PRAVA("f32 tex;", NOMEN_OCCUPATUM, "tex"),
    PRAVA("f32 quadrum;", NOMEN_OCCUPATUM, "quadrum"),
    PRAVA("f32 Vertex;", NOMEN_OCCUPATUM, "Vertex"),
    PRAVA("f32 Quadrum;", NOMEN_OCCUPATUM, "Quadrum"),
    PRAVA("f32 f;", NOMEN_OCCUPATUM, "f;"),
    PRAVA("f32 a; { f32 a; }", NOMEN_OCCUPATUM, "a; }"),
    PRAVA("f32 a = a;", NOMEN_IGNOTUM, "a;"),
    PRAVA("{ f32 a; } a = 1;", NOMEN_IGNOTUM, "a = 1"),

    /* per */
    PRAVA(
        "i32 i; per (i = 0; i < 4; i += 1) { }", PER_FORMA, "i += 1"),
    PRAVA(
        "i32 i; per (i = n; i < 4; i++) { }", PER_FORMA, "i = n"),
    PRAVA(
        "i32 i; per (i = 0; i > 4; i++) { }", PER_FORMA, "i > 4"),
    PRAVA(
        "i32 i; per (i = 0; n < 4; i++) { }", PER_FORMA, "n < 4"),
    PRAVA(
        "i32 i; per (i = 0; i < n; i++) { }", PER_FORMA, "i < n"),
    PRAVA(
        "i32 i; per (i = 0; 4 > i; i++) { }", PER_FORMA, "4 > i"),
    PRAVA(
        "i32 i; per (i = 0; i < 4.0; i++) { }", PER_FORMA, "i < 4.0"),
    PRAVA(
        "per (x = 0; x < 4; x++) { }", PER_FORMA, "x = 0"),
    PRAVA(
        "i32 i; per (i += 0; i < 4; i++) { }", PER_FORMA, "i += 0"),
    PRAVA_BIS(
        "i32 i; per (i; i < 4; i++) { }", PER_FORMA, "i;", I),
    PRAVA(
        "i32 i; per (i = 1 + 1; i < 4; i++) { }", PER_FORMA, "i = 1"),
    PRAVA(
        "i32 i; per (i = !1; i < 4; i++) { }", PER_FORMA, "i = !1"),
    PRAVA(
        "i32 i; i32 j; per (i = 0; i < 4; j++) { }", PER_FORMA,
        "j++"),
    PRAVA(
        "i32 i; per (i = 0; i < 4; i--) { }", PER_FORMA, "i--"),
    PRAVA(
        "i32 i; per (i = 0; i < 4; i) { }", PER_FORMA, "i) {"),
    PRAVA(
        "per (abest = 0; abest < 4; abest++) { }", PER_FORMA,
        "abest"),
    PRAVA_BIS(
        "i32 i; per (i = 0; i < 2; i++) "
        "{ per (i = 0; i < 2; i++) { } }",
        PER_FORMA, "i = 0", I),
    PRAVA(
        "i32 i; per (i = 0; i < 1025; i++) { }", PER_LONGUS, "per"),
    PRAVA(
        "i32 i; per (i = -1; i <= 1023; i++) { }", PER_LONGUS, "per"),

    /* redde in functione vacua */
    PRAVA("redde x;", REDDE_IN_VACUO, "redde"),

    /* --- fontes pleni --- */
    PLENA(
        "f32 g (f32 a) { si (a > 0.0) { redde 1.0; } }", REDDE_DEEST,
        "g ("),
    PLENA("f32 g (f32 a) { }", REDDE_DEEST, "g ("),
    PLENA(
        "f32 g (f32 a) { si (a > 0.0) { redde 1.0; } alioquin si "
        "(a < 0.0) { redde 2.0; } }", REDDE_DEEST, "g ("),
    PLENA(
        "f32 g (f32 a) { i32 i; per (i = 0; i < 2; i++) { redde a; } }",
        REDDE_DEEST, "g ("),
    PLENA(
        "f32 g (f32 a) { si (a < 0.0) { excide; } "
        "alioquin { redde a; } }",
        REDDE_DEEST, "g ("),
    PLENA(
        "Vertex g (Vertex a) { a.uv = a.uv; }", REDDE_DEEST, "g ("),
    PLENA(
        "f32 g (f32 a) { redde; }", REDDE_SINE_VALORE, "redde"),
    PLENA("f32 g (f3 a) { redde a; }", REDDE_TYPUS, "a; }"),
    PLENA("f2 g () { redde 1; }", REDDE_TYPUS, "1"),
    PLENA("i32 g () { redde 1.0; }", REDDE_TYPUS, "1.0"),

    PLENA(
        "truncus T : ignota { f4 a; }", SEDES_IGNOTA, "ignota"),
    PLENA(
        "truncus T : quadrum { f4 a; }", SEDES_OCCUPATA, "quadrum"),
    PLENA("truncus T : propria { }", CORPUS_VACUUM, "T"),
    PLENA("structura S { }", CORPUS_VACUUM, "S"),
    PLENA("truncus T : propria { f4 a[0]; }", SERIES_LONGITUDO, "0"),
    PLENA("truncus T : propria { f4 a[257]; }", SERIES_LONGITUDO,
        "257"),
    PLENA("structura S { f4 a[2]; }", SERIES_LOCUS, "[2]"),
    PLENA(
        "truncus T : propria { f4 a; f4 a; }", MEMBRUM_DUPLEX,
        "a; }"),
    PLENA(
        "structura S { f2 a; f3 a; }", MEMBRUM_DUPLEX, "a; }"),
    PLENA(
        "truncus T : propria { f3 a; }", TRUNCI_MEMBRUM, "f3"),
    PLENA(
        "truncus T : propria { f32 a; }", TRUNCI_MEMBRUM, "f32 a"),
    PLENA(
        "truncus T : propria { Vertex a; }", TRUNCI_MEMBRUM,
        "Vertex"),
    PLENA(
        "structura S { i32 a; }", STRUCTURAE_MEMBRUM, "i32"),
    PLENA(
        "structura S { m4 a; }", STRUCTURAE_MEMBRUM, "m4"),
    PLENA(
        "structura S { Vertex a; }", STRUCTURAE_MEMBRUM, "Vertex"),
    PLENA("structura S { textura2 a; }", STRUCTURAE_MEMBRUM,
        "textura2"),
    PLENA(
        "structura S { Ignotus a; }", TYPUS_IGNOTUS, "Ignotus"),
    PLENA(
        "structura S { f4 a : ignotus; }", SENSUS_IGNOTUS, "ignotus"),
    PLENA(
        "structura S { f3 a : positio; }", SENSUS_NON_LICET,
        ": positio"),
    PLENA_BIS("structura S { f4 a : positio; f4 c : positio; }",
        SENSUS_NON_LICET, ": positio", I),
    PLENA(
        "truncus T : propria { f4 a : positio; }", SENSUS_NON_LICET,
        ": positio"),
    PLENA(
        "structura S { f4 a : index_verticis; }", SENSUS_NON_LICET,
        ": index"),
    PLENA(
        "f32 g (f32 a : positio) { redde a; }", SENSUS_NON_LICET,
        ": positio"),
    PLENA("f32 g (i32 a : index_verticis) { redde 1.0; }",
        SENSUS_NON_LICET,
        ": index"),
    PLENA(
        "vertex Vertex vv (f32 a : index_verticis) { Vertex o; "
        "o.locus = f4(a); redde o; }", SENSUS_NON_LICET, ": index"),
    PLENA(
        "vertex Vertex vv (f4 a : positio) { Vertex o; o.locus = a; "
        "redde o; }", SENSUS_NON_LICET, ": positio"),
    PLENA(
        "pixelum f4 pp (Vertex v : positio) { redde v.locus; }",
        SENSUS_NON_LICET, ": positio"),
    PLENA("f4 r : 0;", RES_TYPUS, "f4"),
    PLENA("Vertex r : 1;", RES_TYPUS, "Vertex"),
    PLENA("textura2 r : 8;", RES_INDEX, "8"),
    PLENA(
        "captor r : 99999999999;", RES_INDEX, "99999999999"),
    PLENA("textura2 r : 0;", RES_INDEX_OCCUPATUS, "0"),
    PLENA("captor r : 0;", RES_INDEX_OCCUPATUS, "0"),

    PLENA("f32 dimidium () { redde 1.0; }", NOMEN_OCCUPATUM,
        "dimidium"),
    PLENA(
        "structura Quadrum { f4 a; }", NOMEN_OCCUPATUM, "Quadrum"),
    PLENA("textura2 cap : 1;", NOMEN_OCCUPATUM, "cap"),
    PLENA(
        "f4 quadrum () { redde f4(1); }", NOMEN_OCCUPATUM, "quadrum"),
    PLENA(
        "truncus Vertex : propria { f4 a; }", NOMEN_OCCUPATUM,
        "Vertex"),
    PLENA("structura f3 { f4 a; }", NOMEN_OCCUPATUM, "f3"),
    PLENA(
        "f32 satura (f32 a) { redde a; }", NOMEN_OCCUPATUM, "satura"),
    PLENA_BIS(
        "f4 materia (f4 a) { redde a; } truncus M : materia { f4 a; }",
        NOMEN_OCCUPATUM, "materia", I),
    PLENA(
        "f32 g (f32 a, f32 a) { redde a; }", NOMEN_OCCUPATUM, "a)"),
    PLENA(
        "f32 g (f32 g) { redde 1.0; }", NOMEN_OCCUPATUM, "g)"),
    PLENA(
        "f32 g (f32 tex) { redde 1.0; }", NOMEN_OCCUPATUM, "tex)"),
    PLENA(
        "textura2 g () { }", TYPUS_NON_LICET, "textura2 g"),
    PLENA(
        "f32 g (vacuum a) { redde 1.0; }", TYPUS_NON_LICET,
        "vacuum a"),
    PLENA(
        "f32 g (captor a) { redde 1.0; }", TYPUS_NON_LICET,
        "captor a"),
    PLENA("Ignotus g () { }", TYPUS_IGNOTUS, "Ignotus"),
    PLENA(
        "f32 g (Ignotus a) { redde 1.0; }", TYPUS_IGNOTUS, "Ignotus"),

    PLENA("vertex Vertex vv (Vertex a) { redde a; }",
        INGRESSUS_PARAMETRUM,
        "Vertex a"),
    PLENA(
        "vertex Vertex vv (b32 a) { Vertex o; "
        "o.locus = f4(1); redde o; }",
        INGRESSUS_PARAMETRUM, "b32 a"),
    PLENA(
        "vertex Vertex vv (m4 a) { Vertex o; "
        "o.locus = f4(1); redde o; }",
        INGRESSUS_PARAMETRUM, "m4 a"),
    PLENA("pixelum f4 pp (f2 a) { redde f4(a, a); }",
        INGRESSUS_PARAMETRUM,
        "pp"),
    PLENA(
        "pixelum f4 pp () { redde f4(1); }", INGRESSUS_PARAMETRUM,
        "pp"),
    PLENA(
        "pixelum f4 pp (Vertex a, Vertex c) { redde a.locus; }",
        INGRESSUS_PARAMETRUM, "pp"),
    PLENA("vertex f4 vv (f3 p) { redde f4(p, 1.0); }",
        INGRESSUS_FRUCTUS,
        "f4 vv"),
    PLENA(
        "structura S { f2 uv; } vertex S vv (f3 p) { S o; o.uv = p.xy; "
        "redde o; }", INGRESSUS_FRUCTUS, "S vv"),
    PLENA("vertex vacuum vv (f3 p) { }", INGRESSUS_FRUCTUS,
        "vacuum vv"),
    PLENA("pixelum f3 pp (Vertex v) { redde v.locus.xyz; }",
        INGRESSUS_FRUCTUS, "f3 pp"),
    PLENA("pixelum Vertex pp (Vertex v) { redde v; }",
        INGRESSUS_FRUCTUS,
        "Vertex pp"),
    PLENA(
        "vertex Vertex vv (f3 p) { Vertex o; o.locus = f4(p, 1.0); "
        "si (p.x < 0.0) { excide; } redde o; }", EXCIDE_IN_VERTICE,
        "excide"),
    PLENA(
        "vertex Vertex vv (f3 p) { Vertex o; "
        "o.locus = f4(abicit(p.x)); "
        "redde o; }", PIXELI_SOLIUS, "abicit(p"),
    PLENA("vertex Vertex vv (f3 p) { Vertex o; "
        "o.locus = lege(tex, cap, p.xy); redde o; }", PIXELI_SOLIUS,
        "lege("),
    PLENA("vertex Vertex vv (f3 p) { Vertex o; "
        "o.locus = f4(derivata_x(p), 1.0); redde o; }", PIXELI_SOLIUS,
        "derivata_x"),
    PLENA("f32 gg (f32 a) { redde abicit(a); } "
        "f32 hh (f32 a) { redde gg(a); } "
        "vertex Vertex vv (f3 p) { Vertex o; o.locus = f4(hh(p.x)); "
        "redde o; }", PIXELI_SOLIUS, "hh(p"),
    PLENA("f4 gg (f2 a) { redde lege(tex, cap, a); } "
        "vertex Vertex vv (f3 p) { Vertex o; o.locus = gg(p.xy); "
        "redde o; }", PIXELI_SOLIUS, "gg(p"),
    PLENA("pixelum f4 pp (Vertex v) { redde v.locus; } "
        "f4 g (Vertex v) { redde pp(v); }", VOCATIO_INGRESSUS, "pp(v)"),
    PLENA(
        "f32 g (f32 a) { redde g(a); }", RECURSIO, "g(a)"),
    PLENA(
        "f32 g (f32 a) { redde h(a); } f32 h (f32 a) { redde a; }",
        FUNCTIO_IGNOTA, "h(a)")
};

/* offset occurrentiae 'vices' acus in textu; -I si deest */
interior s32
_acum_quaerere (
    constans character* textus,
    constans character* acus,
                   i32  vices)
{
    constans character* p = textus;
                   i32  k;

    per (k = ZEPHYRUM; k <= vices; k++)
    {
        p = strstr(k == ZEPHYRUM ? p : p + I, acus);
        si (p == NIHIL)
        {
            redde -I;
        }
    }
    redde (s32)(p - textus);
}

interior vacuum
_pravam_probare (
     CredoContextus* c,
    constans Prava*  casus_datus)
{
           character fons[FONS_MAXIMUS];
    UmbratorIudicium* x;
       UmbratorCulpa* culpa = NIHIL;
      PiscinaNotatio  nota = piscina_notare(c->piscina);
                 i32  initium = _componere(fons, casus_datus->textus,
                     casus_datus->plenus);
                 s32  locus = _acum_quaerere(casus_datus->textus,
                     casus_datus->acus, casus_datus->vices);
                 b32  bene;

    CREDO_NECESSE(locus >= ZEPHYRUM);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    si (xar_numerus(x->culpae) > ZEPHYRUM)
    {
        culpa = (UmbratorCulpa*)xar_obtinere(x->culpae, ZEPHYRUM);
    }
    /* culpa UNA, codicis exspectati, ad octetum acus */
    bene = !x->sanum && xar_numerus(x->culpae) == I
        && culpa->codex == casus_datus->codex
        && culpa->offset == (s32)initium + locus
        && culpa->plagula == ZEPHYRUM;
    si (!bene)
    {
        imprimere("    '%s'\n      exspectata %s ad '%s' (offset %d)\n",
            casus_datus->textus,
            umbrator_culpa_titulus(casus_datus->codex),
            casus_datus->acus, (integer)((s32)initium + locus));
        si (culpa != NIHIL)
        {
            imprimere("      prima ad offset %d\n",
                (integer)culpa->offset);
        }
        _culpas_imprimere(x, fons);
    }
    CREDO_VERUM(bene);
    si (culpa != NIHIL)
    {
        /* linea et columna cum octeto congruunt */
        i32 linea    = I;
        i32 columna  = I;
        s32 k;

        per (k = ZEPHYRUM; k < culpa->offset; k++)
        {
            si (fons[k] == '\n')
            {
                linea++;
                columna = I;
            }
            alioquin
            {
                columna++;
            }
        }
        CREDO_AEQUALIS_I32(culpa->linea, linea);
        CREDO_AEQUALIS_I32(culpa->columna, columna);
        CREDO_MAIOR_I32(culpa->mensura, ZEPHYRUM);
    }
    piscina_reficere(c->piscina, nota);
}

interior vacuum
_pravas_probare (
    CredoContextus* c)
{
    b32 visi[UMBRATOR_CULPA_NUMERUS_CODICUM];
    i32 k;

    memset(visi, ZEPHYRUM, magnitudo(visi));
    per (k = ZEPHYRUM; k < NUMERUS(PRAVAE); k++)
    {
        _pravam_probare(c, &PRAVAE[k]);
        visi[PRAVAE[k].codex] = VERUM;
    }
    imprimere("  pravae %u\n", NUMERUS(PRAVAE));

    /* OMNIS codex culpae casum habet (plagularum in sectione sua) */
    per (k = (i32)UMBRATOR_CULPA_NOMEN_OCCUPATUM;
         k < (i32)UMBRATOR_CULPA_NUMERUS_CODICUM; k++)
    {
        si (!visi[k])
        {
            imprimere("    codex sine casu: %s\n",
                umbrator_culpa_titulus(k));
        }
        CREDO_VERUM(visi[k]);
    }
}


/* ==================================================
 * III. plagulae: inclusiones, syntaxis, loci
 * ================================================== */

interior UmbratorCulpa*
_culpa_sola (
        CredoContextus* c,
      UmbratorIudicium* x,
                   i32  codex)
{
    UmbratorCulpa* culpa;

    (vacuum)c;
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_FALSUM(x->sanum);
    si (xar_numerus(x->culpae) != I)
    {
        _culpas_imprimere(x, NIHIL);
    }
    CREDO_NECESSE(xar_numerus(x->culpae) == I);
    culpa = (UmbratorCulpa*)xar_obtinere(x->culpae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(culpa->codex, codex);
    redde culpa;
}

interior vacuum
_fontem_ponere (
          UmbratorFons* f,
    constans character* via,
    constans character* textus)
{
    f->via      = via;
    f->textus   = textus;
    f->mensura  = (s32)strlen(textus);
}

interior vacuum
_plagulas_probare (
    CredoContextus* c)
{
        UmbratorFons t[III];
    UmbratorIudicium* x;
       UmbratorCulpa* culpa;
     UmbratorPlagula* p;

    CREDO_GRADUS("argumenta NIHIL");
    CREDO_NIHIL(umbrator_iudicare(NIHIL, t, I, "a"));
    CREDO_NIHIL(umbrator_iudicare(c->piscina, NIHIL, I, "a"));
    CREDO_NIHIL(umbrator_iudicare(c->piscina, t, I, NIHIL));

    CREDO_GRADUS("plagula radicis ignota");
    _fontem_ponere(&t[0], "a", "f32 g () { redde 1.0; }");
    x      = umbrator_iudicare(c->piscina, t, I, "b");
    culpa  = _culpa_sola(c, x, (i32)UMBRATOR_CULPA_PLAGULA_IGNOTA);
    CREDO_AEQUALIS_S32(culpa->plagula, -I);
    CREDO_AEQUALIS_S32(culpa->offset, -I);
    x = umbrator_iudicare(c->piscina, t, ZEPHYRUM, "a");
    (vacuum)_culpa_sola(c, x, (i32)UMBRATOR_CULPA_PLAGULA_IGNOTA);

    CREDO_GRADUS("inclusio: declarationes plagulae inclusae notae");
    _fontem_ponere(&t[0], "a",
        "includere \"b\"\nf32 g () { redde h(); }");
    _fontem_ponere(&t[1], "b", "f32 h () { redde 1.0; }");
    x = umbrator_iudicare(c->piscina, t, II, "a");
    CREDO_NECESSE_NON_NIHIL(x);
    si (!x->sanum)
    {
        _culpas_imprimere(x, NIHIL);
    }
    CREDO_VERUM(x->sanum);
    CREDO_AEQUALIS_I32(xar_numerus(x->plagulae), II);
    CREDO_AEQUALIS_I32(xar_numerus(x->functiones), II);
    p = (UmbratorPlagula*)xar_obtinere(x->plagulae, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(p->via, "a"));
    /* ordo declarationis: inclusa PRIMA */
    CREDO_VERUM(chorda_aequalis_literis(((UmbratorFunctio*)xar_obtinere(
        x->functiones, ZEPHYRUM))->titulus, "h"));
    CREDO_AEQUALIS_S32(((UmbratorFunctio*)xar_obtinere(x->functiones,
        ZEPHYRUM))->plagula, I);
    CREDO_AEQUALIS_S32(((UmbratorFunctio*)xar_obtinere(x->functiones,
        I))->plagula, ZEPHYRUM);

    CREDO_GRADUS("inclusio ante usum: ordo fontis tenetur");
    _fontem_ponere(&t[0], "a",
        "f32 g () { redde h(); }\nincludere \"b\"");
    x      = umbrator_iudicare(c->piscina, t, II, "a");
    culpa  = _culpa_sola(c, x, (i32)UMBRATOR_CULPA_FUNCTIO_IGNOTA);
    CREDO_AEQUALIS_S32(culpa->plagula, ZEPHYRUM);

    CREDO_GRADUS("plagula bis inclusa semel declaratur");
    _fontem_ponere(&t[0], "a",
        "includere \"b\"\nincludere \"c\"\nincludere \"b\"\n"
        "f32 g () { redde h() + k(); }");
    _fontem_ponere(&t[1], "b", "f32 h () { redde 1.0; }");
    _fontem_ponere(&t[2], "c",
        "includere \"b\"\nf32 k () { redde h(); }");
    x = umbrator_iudicare(c->piscina, t, III, "a");
    CREDO_NECESSE_NON_NIHIL(x);
    si (!x->sanum)
    {
        _culpas_imprimere(x, NIHIL);
    }
    CREDO_VERUM(x->sanum);
    CREDO_AEQUALIS_I32(xar_numerus(x->plagulae), III);
    CREDO_AEQUALIS_I32(xar_numerus(x->functiones), III);

    CREDO_GRADUS("inclusio ignota: culpa ad viam");
    _fontem_ponere(&t[0], "a", "\n  includere \"abest\"\n");
    x      = umbrator_iudicare(c->piscina, t, I, "a");
    culpa  = _culpa_sola(c, x, (i32)UMBRATOR_CULPA_INCLUSIO_IGNOTA);
    CREDO_AEQUALIS_S32(culpa->plagula, ZEPHYRUM);
    CREDO_AEQUALIS_S32(culpa->offset, XIII);
    CREDO_AEQUALIS_I32(culpa->linea, II);
    CREDO_AEQUALIS_I32(culpa->columna, XIII);
    CREDO_AEQUALIS_I32(culpa->mensura, VII);

    CREDO_GRADUS("via exacta: 'B' non est 'b'");
    _fontem_ponere(&t[0], "a", "includere \"B\"");
    _fontem_ponere(&t[1], "b", "f32 h () { redde 1.0; }");
    x = umbrator_iudicare(c->piscina, t, II, "a");
    (vacuum)_culpa_sola(c, x, (i32)UMBRATOR_CULPA_INCLUSIO_IGNOTA);

    CREDO_GRADUS("inclusio circularis");
    _fontem_ponere(&t[0], "a", "includere \"b\"");
    _fontem_ponere(&t[1], "b", "includere \"a\"");
    x      = umbrator_iudicare(c->piscina, t, II, "a");
    culpa  = _culpa_sola(c, x, (i32)UMBRATOR_CULPA_INCLUSIO_CIRCULARIS);
    CREDO_AEQUALIS_S32(culpa->plagula, I);
    _fontem_ponere(&t[0], "a", "includere \"a\"");
    x      = umbrator_iudicare(c->piscina, t, I, "a");
    culpa  = _culpa_sola(c, x, (i32)UMBRATOR_CULPA_INCLUSIO_CIRCULARIS);
    CREDO_AEQUALIS_S32(culpa->plagula, ZEPHYRUM);

    CREDO_GRADUS("culpa in plagula inclusa plagulam suam nominat");
    _fontem_ponere(&t[0], "a",
        "includere \"b\"\nf32 g () { redde 1.0; }");
    _fontem_ponere(&t[1], "b", "f32 h () { redde abest; }");
    x      = umbrator_iudicare(c->piscina, t, II, "a");
    culpa  = _culpa_sola(c, x, (i32)UMBRATOR_CULPA_NOMEN_IGNOTUM);
    CREDO_AEQUALIS_S32(culpa->plagula, I);
    CREDO_AEQUALIS_S32(culpa->offset, XVII);

    CREDO_GRADUS("syntaxis prava: regulae linguae NON probantur");
    _fontem_ponere(&t[0], "a",
        "f32 g () { redde abest; }\nf32 h ( { }");
    x = umbrator_iudicare(c->piscina, t, I, "a");
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_FALSUM(x->sanum);
    CREDO_MAIOR_I32(xar_numerus(x->culpae), ZEPHYRUM);
    {
        i32 k;

        per (k = ZEPHYRUM; k < xar_numerus(x->culpae); k++)
        {
            culpa = (UmbratorCulpa*)xar_obtinere(x->culpae, k);
            CREDO_AEQUALIS_I32(culpa->codex,
                (i32)UMBRATOR_CULPA_SYNTAXIS);
            CREDO_AEQUALIS_I32(culpa->linea, II);
            CREDO_VERUM(culpa->offset >= XXVI);
        }
    }
    CREDO_AEQUALIS_I32(xar_numerus(x->functiones), ZEPHYRUM);

    CREDO_GRADUS("syntaxis prava in plagula inclusa");
    _fontem_ponere(&t[0], "a",
        "includere \"b\"\nf32 g () { redde q; }");
    _fontem_ponere(&t[1], "b", "f32 h ( { }");
    x = umbrator_iudicare(c->piscina, t, II, "a");
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_FALSUM(x->sanum);
    culpa = (UmbratorCulpa*)xar_obtinere(x->culpae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(culpa->codex, (i32)UMBRATOR_CULPA_SYNTAXIS);
    CREDO_AEQUALIS_S32(culpa->plagula, I);
    CREDO_AEQUALIS_I32(xar_numerus(x->functiones), ZEPHYRUM);

    CREDO_GRADUS("fons vacuus sanus est");
    _fontem_ponere(&t[0], "a", "");
    x = umbrator_iudicare(c->piscina, t, I, "a");
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_VERUM(x->sanum);
}


/* ==================================================
 * IV. culpae plures: erratum unum cascadam non facit
 * ================================================== */

interior vacuum
_culpas_plures_probare (
    CredoContextus* c)
{
           character fons[FONS_MAXIMUS];
    UmbratorIudicium* x;

    CREDO_GRADUS("nomen ignotum: una culpa, non tres");
    (vacuum)_componere(fons, "f3 a = (ignotum + 1.0) * v3;", FALSUM);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_AEQUALIS_I32(xar_numerus(x->culpae), I);

    CREDO_GRADUS("errata independentia OMNIA referuntur");
    (vacuum)_componere(fons,
        "f32 a = ignotum; f2 c = v3; x = n; abest(); si (x) { }",
        FALSUM);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    si (xar_numerus(x->culpae) != V)
    {
        _culpas_imprimere(x, fons);
    }
    CREDO_AEQUALIS_I32(xar_numerus(x->culpae), V);

    CREDO_GRADUS("functio cum errato nota manet: vocatio non culpatur");
    (vacuum)_componere(fons,
        "f32 g (f32 a) { redde ignotum; } f32 h () { redde g(1.0); }",
        VERUM);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    CREDO_AEQUALIS_I32(xar_numerus(x->culpae), I);

    CREDO_GRADUS("typus ignotus localis: usus eius tacet");
    (vacuum)_componere(fons, "Ignotus a; x = a; a = v3;", FALSUM);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    si (xar_numerus(x->culpae) != I)
    {
        _culpas_imprimere(x, fons);
    }
    CREDO_AEQUALIS_I32(xar_numerus(x->culpae), I);
}


/* ==================================================
 * V. declarationes coctae et typi notati
 * ================================================== */

interior UmbratorFunctio*
_functio (
      UmbratorIudicium* x,
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < xar_numerus(x->functiones); k++)
    {
        UmbratorFunctio* f = (UmbratorFunctio*)xar_obtinere(
            x->functiones, k);

        si (chorda_aequalis_literis(f->titulus, titulus))
        {
            redde f;
        }
    }
    redde NIHIL;
}

/* expressio primae sententiae 'redde' in corpore functionis */
interior constans MateriaNodus*
_expressio_reddita (
    constans MateriaNodus* functio)
{
    constans MateriaNodus* corpus =
        functio->loci[UMBRATOR_FUNCTIO_CORPUS].datum.nodus;
    constans MateriaValor* liberi;
                      i32  k;

    si (corpus == NIHIL)
    {
        redde NIHIL;
    }
    liberi = &corpus->loci[UMBRATOR_INCLUSA_LIBERI];
    per (k = ZEPHYRUM; k < liberi->datum.lista.mensura; k++)
    {
        MateriaValor* v = (MateriaValor*)xar_obtinere(
            liberi->datum.lista.xar, k);

        si (   v->genus              == MATERIA_VALOR_NODUS
            && v->datum.nodus->genus == (s32)UMBRATOR_GENUS_REDDE)
        {
            redde v->datum.nodus->loci[UMBRATOR_REDDE_VALOR]
                .datum.nodus;
        }
    }
    redde NIHIL;
}

interior vacuum
_cocta_probare (
    CredoContextus* c)
{
            character fons[FONS_MAXIMUS];
     UmbratorIudicium* x;
      UmbratorFunctio* f;
      UmbratorTruncus* truncus;
    UmbratorStructura* st;
          UmbratorRes* r;
      UmbratorMembrum* m;
    constans MateriaNodus* n;
    constans MateriaNodus* e;

    (vacuum)_componere(fons,
        "f32 g (f32 a) { redde a * 2; }\n"
        "i32 h (i32 a) { redde a * 2; }\n"
        "f4 k (f2 a) { redde lege_gradu(tex, cap, a, 0)"
        " * quadrum.pv; }\n"
        "f4 l (f2 a) { redde k(a) + onera(tex, i2(a)); }\n",
        VERUM);
    x = _iudicare(c->piscina, fons);
    CREDO_NECESSE_NON_NIHIL(x);
    si (!x->sanum)
    {
        _culpas_imprimere(x, fons);
    }
    CREDO_NECESSE(x->sanum);

    CREDO_GRADUS("truncus coctus");
    CREDO_AEQUALIS_I32(xar_numerus(x->trunci), I);
    truncus = (UmbratorTruncus*)xar_obtinere(x->trunci, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(truncus->titulus, "Quadrum"));
    CREDO_AEQUALIS_I32(truncus->sedes, ZEPHYRUM);
    CREDO_AEQUALIS_I32(xar_numerus(truncus->membra), IV);
    m = (UmbratorMembrum*)xar_obtinere(truncus->membra, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(m->titulus, "pm"));
    CREDO_AEQUALIS_I32(m->typus, (i32)UMBRATOR_TYPUS_M4);
    m = (UmbratorMembrum*)xar_obtinere(truncus->membra, I);
    CREDO_VERUM(chorda_aequalis_literis(m->titulus, "pv"));
    CREDO_AEQUALIS_I32(m->typus, (i32)UMBRATOR_TYPUS_F4);

    CREDO_GRADUS("structura cocta: positio");
    CREDO_AEQUALIS_I32(xar_numerus(x->structurae), I);
    st = (UmbratorStructura*)xar_obtinere(x->structurae, ZEPHYRUM);
    CREDO_VERUM(chorda_aequalis_literis(st->titulus, "Vertex"));
    CREDO_AEQUALIS_S32(st->positio, ZEPHYRUM);
    CREDO_AEQUALIS_I32(xar_numerus(st->membra), II);
    m = (UmbratorMembrum*)xar_obtinere(st->membra, ZEPHYRUM);
    CREDO_AEQUALIS_I32(m->sensus, (i32)UMBRATOR_SENSUS_POSITIO);
    m = (UmbratorMembrum*)xar_obtinere(st->membra, I);
    CREDO_AEQUALIS_I32(m->sensus, (i32)UMBRATOR_SENSUS_NULLUS);
    CREDO_AEQUALIS_I32(m->typus, (i32)UMBRATOR_TYPUS_F2);

    CREDO_GRADUS("res coctae");
    CREDO_AEQUALIS_I32(xar_numerus(x->res), II);
    r = (UmbratorRes*)xar_obtinere(x->res, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r->typus, (i32)UMBRATOR_TYPUS_TEXTURA2);
    CREDO_AEQUALIS_I32(r->index, ZEPHYRUM);
    r = (UmbratorRes*)xar_obtinere(x->res, I);
    CREDO_AEQUALIS_I32(r->typus, (i32)UMBRATOR_TYPUS_CAPTOR);

    CREDO_GRADUS("functiones: typus, parametra, usus rerum");
    f = _functio(x, "g");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->typus, (i32)UMBRATOR_TYPUS_F32);
    CREDO_AEQUALIS_I32(f->gradus, (i32)UMBRATOR_GRADUS_NULLUS);
    CREDO_AEQUALIS_I32(xar_numerus(f->parametra), I);
    CREDO_AEQUALIS_I32(f->trunci, ZEPHYRUM);
    CREDO_AEQUALIS_I32(f->texturae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(f->captores, ZEPHYRUM);
    CREDO_FALSUM(f->pixeli_solius);
    CREDO_FALSUM(f->excidit);

    CREDO_GRADUS("numerus scriptus typum vicini accipit");
    n = _expressio_reddita(f->nodus);
    CREDO_NECESSE_NON_NIHIL(n);
    CREDO_AEQUALIS_S32(n->genus, (s32)UMBRATOR_GENUS_BINARIUM);
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(x, n),
        (i32)UMBRATOR_TYPUS_F32);
    e = n->loci[UMBRATOR_BINARIUM_DEXTER].datum.nodus;
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(x, e),
        (i32)UMBRATOR_TYPUS_F32);
    e = n->loci[UMBRATOR_BINARIUM_SINISTER].datum.nodus;
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(x, e),
        (i32)UMBRATOR_TYPUS_F32);
    f = _functio(x, "h");
    CREDO_NECESSE_NON_NIHIL(f);
    n = _expressio_reddita(f->nodus);
    CREDO_NECESSE_NON_NIHIL(n);
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(x, n),
        (i32)UMBRATOR_TYPUS_I32);
    e = n->loci[UMBRATOR_BINARIUM_DEXTER].datum.nodus;
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(x, e),
        (i32)UMBRATOR_TYPUS_I32);
    /* nodus qui expressio non est: NULLUS */
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(x, f->nodus),
        (i32)UMBRATOR_TYPUS_NULLUS);
    CREDO_AEQUALIS_I32(umbrator_iudicium_typus(NIHIL, n),
        (i32)UMBRATOR_TYPUS_NULLUS);

    CREDO_GRADUS("usus rerum per vocationes clauditur");
    f = _functio(x, "k");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci, I);
    CREDO_AEQUALIS_I32(f->texturae, I);
    CREDO_AEQUALIS_I32(f->captores, I);
    f = _functio(x, "l");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci, I);       /* per k */
    CREDO_AEQUALIS_I32(f->texturae, I);
    CREDO_AEQUALIS_I32(f->captores, I);     /* per k solam */
    f = _functio(x, "abicit");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_VERUM(f->excidit);
    CREDO_VERUM(f->pixeli_solius);
    CREDO_AEQUALIS_I32(f->trunci, ZEPHYRUM);
}


/* ==================================================
 * VI. umbratores veri
 * ================================================== */

hic_manens constans character* constans UMBRATORES[] = {
    "communis", "planus", "umbrosus", "lucidus", "triangulum", "caelum",
    "nebula", "tonus"
};

hic_manens character VIAE[VIII][XXXII];

interior i32
_umbratores_legere (
    CredoContextus* c,
      UmbratorFons* tabula)
{
    character via[CXXVIII];
       chorda fons;
          i32 k;

    per (k = ZEPHYRUM; k < NUMERUS(UMBRATORES); k++)
    {
        sprintf(via, "umbrator/probationes/fixa/umbratores/%s.umbrator",
            UMBRATORES[k]);
        fons = filum_legere_totum(via, c->piscina);
        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        sprintf(VIAE[k], "%s.umbrator", UMBRATORES[k]);
        tabula[k].via      = VIAE[k];
        tabula[k].textus   = (constans character*)fons.datum;
        tabula[k].mensura  = (s32)fons.mensura;
    }
    redde NUMERUS(UMBRATORES);
}

interior UmbratorIudicium*
_radicem_iudicare (
        CredoContextus* c,
          UmbratorFons* tabula,
                   i32  numerus,
    constans character* via)
{
    UmbratorIudicium* x = umbrator_iudicare(c->piscina, tabula, numerus,
        via);
                 i32 k;

    CREDO_NECESSE_NON_NIHIL(x);
    si (!x->sanum)
    {
        imprimere("    %s RECUSATUS\n", via);
        per (k = ZEPHYRUM; k < xar_numerus(x->culpae); k++)
        {
            UmbratorCulpa* e = (UmbratorCulpa*)xar_obtinere(x->culpae,
                k);

            imprimere("      plagula %d %u:%u %s\n",
                (integer)e->plagula,
                e->linea, e->columna, umbrator_culpa_titulus(e->codex));
        }
    }
    CREDO_NECESSE(x->sanum);
    redde x;
}

interior vacuum
_umbratores_probare (
    CredoContextus* c)
{
        UmbratorFons tabula[VIII];
    UmbratorIudicium* x;
     UmbratorFunctio* f;
                 i32  numerus = _umbratores_legere(c, tabula);
                 i32  k;
                 i32  quadrum = I;          /* bitus sedis 0 */
                 i32  propria = VIII;       /* bitus sedis 3 */
              character via[XXXII];

    CREDO_GRADUS("omnis umbrator verus accipitur");
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        sprintf(via, "%s.umbrator", UMBRATORES[k]);
        x = _radicem_iudicare(c, tabula, numerus, via);
        CREDO_MAIOR_I32(xar_numerus(x->functiones), ZEPHYRUM);
    }

    CREDO_GRADUS("lucidus: usus rerum cuiusque functionis");
    x = _radicem_iudicare(c, tabula, numerus, "lucidus.umbrator");
    CREDO_AEQUALIS_I32(xar_numerus(x->plagulae), II);
    CREDO_AEQUALIS_I32(xar_numerus(x->trunci), II);
    CREDO_AEQUALIS_I32(xar_numerus(x->structurae), I);
    CREDO_AEQUALIS_I32(xar_numerus(x->res), III);
    CREDO_AEQUALIS_I32(xar_numerus(x->functiones), VI);

    f = _functio(x, "vertices");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->gradus, (i32)UMBRATOR_GRADUS_VERTEX);
    CREDO_AEQUALIS_I32(xar_numerus(f->parametra), VI);
    CREDO_AEQUALIS_I32(f->trunci, quadrum);
    CREDO_AEQUALIS_I32(f->texturae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(f->captores, ZEPHYRUM);
    CREDO_FALSUM(f->pixeli_solius);

    f = _functio(x, "involvere");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci | f->texturae | f->captores, ZEPHYRUM);

    f = _functio(x, "materia");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci, propria);
    CREDO_AEQUALIS_I32(f->texturae, I);
    CREDO_AEQUALIS_I32(f->captores, I);
    CREDO_VERUM(f->excidit);
    CREDO_VERUM(f->pixeli_solius);

    f = _functio(x, "in_lucem");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci | f->texturae | f->captores, ZEPHYRUM);
    CREDO_FALSUM(f->pixeli_solius);

    f = _functio(x, "sol_attingit");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci, quadrum);
    CREDO_AEQUALIS_I32(f->texturae, II);       /* tabula_umbrarum : 1 */
    CREDO_AEQUALIS_I32(f->captores, ZEPHYRUM);
    CREDO_FALSUM(f->excidit);

    f = _functio(x, "pixela");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->gradus, (i32)UMBRATOR_GRADUS_PIXELUM);
    CREDO_AEQUALIS_I32(f->typus, (i32)UMBRATOR_TYPUS_F4);
    CREDO_AEQUALIS_I32(f->trunci, quadrum | propria);
    CREDO_AEQUALIS_I32(f->texturae, III);
    CREDO_AEQUALIS_I32(f->captores, I);
    CREDO_VERUM(f->excidit);
    CREDO_VERUM(f->pixeli_solius);

    CREDO_GRADUS("umbrosus: pixelum vacuum per materia() excidit");
    x = _radicem_iudicare(c, tabula, numerus, "umbrosus.umbrator");
    f = _functio(x, "pixela");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->typus, (i32)UMBRATOR_TYPUS_VACUUM);
    CREDO_AEQUALIS_I32(f->trunci, propria);
    CREDO_AEQUALIS_I32(f->texturae, I);
    CREDO_VERUM(f->excidit);

    CREDO_GRADUS("tonus: truncus proprius suus, sedes eadem");
    x = _radicem_iudicare(c, tabula, numerus, "tonus.umbrator");
    CREDO_AEQUALIS_I32(xar_numerus(x->trunci), I);
    CREDO_VERUM(chorda_aequalis_literis(((UmbratorTruncus*)xar_obtinere(
        x->trunci, ZEPHYRUM))->titulus, "Tonus"));
    f = _functio(x, "pixela");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci, propria);
    CREDO_FALSUM(f->excidit);
    f = _functio(x, "vertices");
    CREDO_NECESSE_NON_NIHIL(f);
    CREDO_AEQUALIS_I32(f->trunci, ZEPHYRUM);
    CREDO_AEQUALIS_I32(((UmbratorMembrum*)xar_obtinere(f->parametra,
        ZEPHYRUM))->sensus, (i32)UMBRATOR_SENSUS_INDEX_VERTICIS);
}


/* ==================================================
 * VII. totalitas: umbratores mutati iudicem non rumpunt
 * ================================================== */

#define MUTATIONES MMM

interior i32
_sors (
    i32* semen,
    i32  modulus)
{
    *semen = *semen * 1103515245u + 12345u;
    redde (*semen >> XVI) % modulus;
}

interior vacuum
_mutatos_probare (
    CredoContextus* c)
{
    hic_manens constans character* constans SIGNA = "+-*/<>=!&|.,;(){}";
    hic_manens constans character* constans LITTERAE =
        "abcfimnoprstuvxyz0123456789_";
        UmbratorFons tabula[VIII];
    UmbratorIudicium* x;
                 i32  numerus = _umbratores_legere(c, tabula);
                 i32  semen = 18122026u;
                 i32  recusati = ZEPHYRUM;
                 i32  accepti = ZEPHYRUM;
                 i32  culpae = ZEPHYRUM;
                 i32  k;
                 i32  j;

    per (k = ZEPHYRUM; k < MUTATIONES; k++)
    {
            PiscinaNotatio  nota     = piscina_notare(c->piscina);
                       i32  quis     = _sors(&semen, numerus);
                       i32  mensura  = (i32)tabula[quis].mensura;
                 character* mutatus;
        constans character* pristinus  = tabula[quis].textus;
                       i32  vices      = I + _sors(&semen,
                           III);
                 character via[XXXII];

        mutatus = (character*)piscina_allocare(c->piscina,
            (memoriae_index)mensura + I);
        memcpy(mutatus, pristinus, (size_t)mensura);
        mutatus[mensura] = '\0';
        dum (vices > ZEPHYRUM)
        {
                  i32 situs  = _sors(&semen, mensura);
            character o      = mutatus[situs];

            /* signum pro signo, littera pro littera: fons saepe
             * SYNTACTICE sanus manet et iudex ipse laborat */
            si (strchr(SIGNA, o) != NIHIL && o != '\0')
            {
                mutatus[situs] = SIGNA[_sors(&semen,
                    (i32)strlen(SIGNA))];
            }
            alioquin si (strchr(LITTERAE, o) != NIHIL && o != '\0')
            {
                mutatus[situs] = LITTERAE[_sors(&semen,
                    (i32)strlen(LITTERAE))];
            }
            vices--;
        }
        tabula[quis].textus = mutatus;
        sprintf(via, "%s.umbrator", UMBRATORES[_sors(&semen, numerus)]);
        x = umbrator_iudicare(c->piscina, tabula, numerus, via);
        tabula[quis].textus = pristinus;
        CREDO_NECESSE_NON_NIHIL(x);
        si (x->sanum)
        {
            accepti++;
        }
        alioquin
        {
            recusati++;
        }
        CREDO_VERUM(x->sanum == (xar_numerus(x->culpae) == ZEPHYRUM));
        per (j = ZEPHYRUM; j < xar_numerus(x->culpae); j++)
        {
              UmbratorCulpa* e = (UmbratorCulpa*)xar_obtinere(x->culpae,
                  j);
            UmbratorPlagula* p;

            culpae++;
            CREDO_VERUM(e->codex > (i32)UMBRATOR_CULPA_NULLA
                && e->codex < (i32)UMBRATOR_CULPA_NUMERUS_CODICUM);
            /* omnis culpa locum intra plagulam suam habet */
            CREDO_NECESSE(e->plagula >= ZEPHYRUM
                && e->plagula < (s32)xar_numerus(x->plagulae));
            p = (UmbratorPlagula*)xar_obtinere_s(x->plagulae,
                e->plagula);
            CREDO_VERUM(e->offset >= ZEPHYRUM
                && e->offset <= p->mensura);
            CREDO_MAIOR_I32(e->linea, ZEPHYRUM);
        }
        piscina_reficere(c->piscina, nota);
    }
    imprimere("  mutati %u: recusati %u, accepti %u, culpae %u\n",
        (i32)MUTATIONES, recusati, accepti, culpae);
    /* utrumque genus adest: aliter mutatio nihil probat */
    CREDO_MAIOR_I32(recusati, D);
    CREDO_MAIOR_I32(accepti, C);
}


/* ==================================================
 * VIII. tabulae: nuntii et insitae
 * ================================================== */

interior vacuum
_tabulas_probare (
    CredoContextus* c)
{
    i32 k;
    i32 j;

    CREDO_GRADUS("omnis codex nomen et nuntium suum habet");
    per (k = ZEPHYRUM; k < (i32)UMBRATOR_CULPA_NUMERUS_CODICUM; k++)
    {
        CREDO_VERUM(strlen(umbrator_culpa_titulus(k)) > I);
        CREDO_VERUM(strlen(umbrator_culpa_nuntius(k)) > V);
        per (j = ZEPHYRUM; j < k; j++)
        {
            CREDO_VERUM(strcmp(umbrator_culpa_titulus(k),
                umbrator_culpa_titulus(j)) != ZEPHYRUM);
        }
    }
    CREDO_VERUM(strcmp(umbrator_culpa_titulus(
        (i32)UMBRATOR_CULPA_NUMERUS_CODICUM), "?") == ZEPHYRUM);
    CREDO_VERUM(strcmp(umbrator_culpa_titulus(
        (i32)UMBRATOR_CULPA_NIMIS_MULTA), "nimis-multa") == ZEPHYRUM);
    CREDO_VERUM(strcmp(umbrator_culpa_titulus(
        (i32)UMBRATOR_CULPA_NOMEN_RESERVATUM), "nomen-reservatum")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(umbrator_culpa_titulus(
        (i32)UMBRATOR_CULPA_REDDE_DEEST), "redde-deest") == ZEPHYRUM);

    CREDO_GRADUS("insitae: XXIII, quaeque cum scriptura utraque");
    CREDO_AEQUALIS_I32(UMBRATOR_INSITAE_NUMERUS, XXIII);
    per (k = ZEPHYRUM; k < UMBRATOR_INSITAE_NUMERUS; k++)
    {
        constans UmbratorInsita* f       = &UMBRATOR_INSITAE[k];
                            i32  formae  = ZEPHYRUM;

        CREDO_VERUM(f->parametra >= I
            && f->parametra <= (i32)UMBRATOR_INSITA_PARAMETRA);
        per (j = ZEPHYRUM; j < (i32)UMBRATOR_INSITA_PARAMETRA; j++)
        {
            si (f->formae[j] != (i8)UMBRATOR_FORMA_NULLA)
            {
                formae++;
                /* formae sine lacuna ab initio */
                CREDO_AEQUALIS_I32(formae, j + I);
            }
        }
        CREDO_AEQUALIS_I32(formae, f->parametra);
        CREDO_VERUM(strstr(f->hlsl, "%1") != NIHIL);
        CREDO_VERUM(strstr(f->metal, "%1") != NIHIL);
        CREDO_VERUM(umbrator_insita_quaerere(chorda_ex_literis(
            f->titulus, c->piscina)) == f);
    }
    CREDO_NIHIL(umbrator_insita_quaerere(chorda_ex_literis("abest",
        c->piscina)));

    CREDO_GRADUS("typi: nomen, basis, partes");
    per (k = (i32)UMBRATOR_TYPUS_VACUUM; k
        <= (i32)UMBRATOR_TYPUS_CAPTOR;
         k++)
    {
        CREDO_AEQUALIS_I32(umbrator_typus_ex_nomine(chorda_ex_literis(
            umbrator_typus_titulus(k), c->piscina)), k);
    }
    CREDO_AEQUALIS_I32(umbrator_typus_ex_nomine(chorda_ex_literis("f5",
        c->piscina)), (i32)UMBRATOR_TYPUS_NULLUS);
    CREDO_AEQUALIS_I32(umbrator_typus_partes((i32)UMBRATOR_TYPUS_F3),
        III);
    CREDO_AEQUALIS_I32(umbrator_typus_partes((i32)UMBRATOR_TYPUS_I32),
        I);
    CREDO_AEQUALIS_I32(umbrator_typus_partes((i32)UMBRATOR_TYPUS_M4),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(umbrator_typus_basis((i32)UMBRATOR_TYPUS_I4),
        (i32)UMBRATOR_TYPUS_I32);
    CREDO_AEQUALIS_I32(umbrator_typus_basis((i32)UMBRATOR_TYPUS_B32),
        (i32)UMBRATOR_TYPUS_NULLUS);
    CREDO_AEQUALIS_I32(umbrator_typus_componere((i32)UMBRATOR_TYPUS_F32,
        IV), (i32)UMBRATOR_TYPUS_F4);
    CREDO_AEQUALIS_I32(umbrator_typus_componere((i32)UMBRATOR_TYPUS_I32,
        II), (i32)UMBRATOR_TYPUS_I2);
    CREDO_AEQUALIS_S32(umbrator_sedes_ex_nomine(chorda_ex_literis(
        "propria", c->piscina)), III);
    CREDO_AEQUALIS_S32(umbrator_sedes_ex_nomine(chorda_ex_literis(
        "abest", c->piscina)), -I);
    CREDO_VERUM(strcmp(umbrator_sedes_titulus(II), "materia")
        == ZEPHYRUM);
}


/* ==================================================
 * Sectiones
 * ================================================== */

hic_manens constans CredoSectio SECTIONES[] = {
    { "sanae", _sanas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pravae", _pravas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "plagulae", _plagulas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cascadae", _culpas_plures_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "cocta", _cocta_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbratores", _umbratores_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mutati", _mutatos_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabulae", _tabulas_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_iudex", SECTIONES);
}
