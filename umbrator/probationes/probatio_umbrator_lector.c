/* probatio_umbrator_lector.c - Porta lectoris linguae umbratorum
 *
 * I.   lexicon: ratum fit; tituli ordine enumerationis; quodque
 *      lexema FIXUM ex orthographia sua in genus suum redit
 * II.  exempla: fons -> lexemata exspectata ut "TITULUS|octeti"
 * III. sedes (linea, columna) et situs repositus
 * IV.  umbratores veri (fixa/umbratores): omnis octetus tectus,
 *      nullum lexema pravum
 * V.   tegumentum: octeti fortuiti - concatenatio = fons, lector
 *      semper progreditur
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_lector.h"
#include "umbrator_lexicon.h"
#include "materia_lexicon.h"
#include "piscina.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define EXSPECTATA_MAXIMA XXXII


/* ==================================================
 * Auxilia
 * ================================================== */

/* fons in piscina (lexemata in eum monstrant) */
interior constans character*
_fons (
               Piscina* piscina,
    constans character* textus,
                   s32  mensura)
{
    character* f = (character*)piscina_allocare(piscina,
        (i64)(mensura + I));

    memcpy(f, textus, (size_t)mensura);
    f[mensura] = '\0';
    redde f;
}

/* "TITULUS|octeti" contra lexema */
interior b32
_congruit (
    constans MateriaLexiconRatum* ratum,
                    MateriaToken* t,
              constans character* exspectatum)
{
    constans character* virgula = strchr(exspectatum, '|');
    constans character* titulus;
                   i32  lt;
                   i32  lv;

    si (virgula == NIHIL || t == NIHIL)
    {
        redde FALSUM;
    }
    lt       = (i32)(virgula - exspectatum);
    lv       = (i32)strlen(virgula + I);
    titulus  = materia_lexicon_titulus(ratum, t->genus);
    si (   titulus == NIHIL || (i32)strlen(titulus) != lt
        || strncmp(titulus, exspectatum, (size_t)lt) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    redde t->valor.mensura == lv
        && memcmp(t->valor.datum, virgula + I, (size_t)lv) == ZEPHYRUM;
}

nomen structura {
    i32 lexemata;       /* sine FINIS */
    i32 prava;          /* IGNOTUM, NUMERUS_PRAVUS, aperta */
    b32 tectum;         /* concatenatio = fons, FINIS ultimum */
} Tegumentum;

interior b32
_pravum (
    s32 genus)
{
    redde genus == (s32)UMBRATOR_LEX_IGNOTUM
        || genus == (s32)UMBRATOR_LEX_NUMERUS_PRAVUS
        || genus == (s32)UMBRATOR_LEX_CHORDA_APERTA
        || genus == (s32)UMBRATOR_LEX_COMMENTUM_APERTUM;
}

/* fontem totum legit: quodque lexema ubi prius desiit incipit, in
 * fontem monstrat, non vacuum est; FINIS in mensura */
interior Tegumentum
_tegere (
               Piscina* piscina,
    constans character* fons,
                   s32  mensura)
{
    UmbratorLector l;
      MateriaToken* t;
        Tegumentum  r;
               s32  cursor = ZEPHYRUM;

    r.lexemata  = ZEPHYRUM;
    r.prava     = ZEPHYRUM;
    r.tectum    = FALSUM;
    si (!umbrator_lector_incipere(&l, piscina, fons, mensura))
    {
        redde r;
    }
    per (;;)
    {
        t = umbrator_lector_proximum(&l);
        si (t == NIHIL || t->byte_offset != cursor)
        {
            redde r;
        }
        si (t->genus == (s32)UMBRATOR_LEX_FINIS)
        {
            r.tectum = cursor == mensura
                && t->valor.mensura == ZEPHYRUM;
            redde r;
        }
        si (   t->valor.mensura                    == ZEPHYRUM
            || (constans character*)t->valor.datum != fons + cursor
            || cursor + (s32)t->valor.mensura > mensura)
        {
            redde r;
        }
        cursor += (s32)t->valor.mensura;
        r.lexemata++;
        si (_pravum(t->genus))
        {
            r.prava++;
        }
    }
}


/* ==================================================
 * I. lexicon
 * ================================================== */

hic_manens constans character* constans TITULI[] = {
    "FINIS",
    "IDENTIFICATOR", "NUMERUS_INTEGER", "NUMERUS_FLUITANS",
    "NUMERUS_PRAVUS", "CHORDA", "CHORDA_APERTA",
    "INCLUDERE", "TRUNCUS", "STRUCTURA", "VERTEX", "PIXELUM", "SI",
    "ALIOQUIN", "PER", "REDDE", "EXCIDE",
    "PARENTHESIS_APERTA", "PARENTHESIS_CLAUSA", "BRACCHIUM_APERTUM",
    "BRACCHIUM_CLAUSUM", "QUADRATUM_APERTUM", "QUADRATUM_CLAUSUM",
    "COMMA", "SEMICOLON", "COLON", "PUNCTUM", "INTERROGATIO",
    "ASSIGNATIO", "PLUS_ASSIGNATIO", "MINUS_ASSIGNATIO",
    "STELLA_ASSIGNATIO", "SOLIDUS_ASSIGNATIO", "INCREMENTUM",
    "DECREMENTUM",
    "PLUS", "MINUS", "STELLA", "SOLIDUS", "NEGATIO", "MINOR", "MAIOR",
    "MINOR_AEQUALIS", "MAIOR_AEQUALIS", "AEQUALIS", "INAEQUALIS",
    "ET_LOGICUM", "VEL_LOGICUM", "ET_BITORUM", "VEL_BITORUM",
    "MOTUS_SINISTER", "MOTUS_DEXTER",
    "SPATIUM", "LINEA", "COMMENTUM",
    "COMMENTUM_APERTUM", "IGNOTUM"
};

interior vacuum
_lexicon_probare (
    CredoContextus* c)
{
    MateriaLexiconRatum ratum;
     MateriaLexIudicium iudicium;
         UmbratorLector l;
           MateriaToken* t;
     constans character* orthographia;
                    i32  numerus = (i32)(magnitudo(TITULI)
                             / magnitudo(TITULI[0]));
                    i32  fixa = ZEPHYRUM;
                    i32  g;

    CREDO_NECESSE(materia_lexicon_ratum_facere(&ratum,
        &UMBRATOR_LEXICON, &iudicium));

    CREDO_GRADUS("tituli ordine enumerationis");
    CREDO_AEQUALIS_I32(numerus, (i32)UMBRATOR_LEX_NUMERUS_GENERUM);
    CREDO_AEQUALIS_I32(UMBRATOR_LEXICON.numerus_generum, numerus);
    per (g = ZEPHYRUM; g < numerus; g++)
    {
        CREDO_VERUM(strcmp(materia_lexicon_titulus(&ratum, (s32)g),
            TITULI[g]) == ZEPHYRUM);
    }
    CREDO_VERUM(strcmp(TITULI[UMBRATOR_LEX_EXCIDE], "EXCIDE")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(TITULI[UMBRATOR_LEX_MOTUS_DEXTER],
        "MOTUS_DEXTER") == ZEPHYRUM);
    CREDO_VERUM(strcmp(TITULI[UMBRATOR_LEX_IGNOTUM], "IGNOTUM")
        == ZEPHYRUM);

    CREDO_GRADUS("lexema fixum ex orthographia sua in genus suum");
    per (g = I; g < numerus; g++)
    {
        si (materia_lexicon_species(&ratum, (s32)g)
            != MATERIA_LEX_FIXUM)
        {
            perge;
        }
        orthographia = materia_lexicon_orthographia(&ratum, (s32)g);
        CREDO_NECESSE_NON_NIHIL(orthographia);
        CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina,
            orthographia, (s32)strlen(orthographia)));
        t = umbrator_lector_proximum(&l);
        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_AEQUALIS_S32(t->genus, (s32)g);
        CREDO_AEQUALIS_I32(t->valor.mensura,
            (i32)strlen(orthographia));
        t = umbrator_lector_proximum(&l);
        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_AEQUALIS_S32(t->genus, (s32)UMBRATOR_LEX_FINIS);
        fixa++;
    }
    CREDO_AEQUALIS_I32(fixa, XLV);

    CREDO_GRADUS("munera: trivia et substantiva");
    CREDO_VERUM(materia_lexicon_trivium_est(&ratum,
        (s32)UMBRATOR_LEX_SPATIUM));
    CREDO_VERUM(materia_lexicon_trivium_est(&ratum,
        (s32)UMBRATOR_LEX_LINEA));
    CREDO_VERUM(materia_lexicon_trivium_est(&ratum,
        (s32)UMBRATOR_LEX_COMMENTUM));
    CREDO_FALSUM(materia_lexicon_trivium_est(&ratum,
        (s32)UMBRATOR_LEX_COMMENTUM_APERTUM));
    CREDO_FALSUM(materia_lexicon_trivium_est(&ratum,
        (s32)UMBRATOR_LEX_IGNOTUM));
    CREDO_FALSUM(materia_lexicon_trivium_est(&ratum,
        (s32)UMBRATOR_LEX_IDENTIFICATOR));
}


/* ==================================================
 * II. exempla
 * ================================================== */

nomen structura {
    constans character* titulus;
    constans character* fons;
    constans character* exspectata[EXSPECTATA_MAXIMA];
} Exemplum;

hic_manens constans Exemplum EXEMPLA[] = {
    { "vacuum", "", { "FINIS|", NIHIL } },

    /* nomina et verba reservata */
    { "identificator", "lux_solis", { "IDENTIFICATOR|lux_solis",
        "FINIS|", NIHIL } },
    { "identificator-digiti", "c0 f32 _x", { "IDENTIFICATOR|c0",
        "SPATIUM| ", "IDENTIFICATOR|f32", "SPATIUM| ",
        "IDENTIFICATOR|_x", "FINIS|", NIHIL } },
    { "verbum-reservatum", "si", { "SI|si", "FINIS|", NIHIL } },
    { "verbum-praefixum", "sistere sic si_ redder",
        { "IDENTIFICATOR|sistere", "SPATIUM| ", "IDENTIFICATOR|sic",
          "SPATIUM| ", "IDENTIFICATOR|si_", "SPATIUM| ",
          "IDENTIFICATOR|redder", "FINIS|", NIHIL } },
    { "verba-omnia",
        "includere truncus structura vertex pixelum alioquin per "
        "redde excide",
        { "INCLUDERE|includere", "SPATIUM| ", "TRUNCUS|truncus",
          "SPATIUM| ", "STRUCTURA|structura", "SPATIUM| ",
          "VERTEX|vertex", "SPATIUM| ", "PIXELUM|pixelum", "SPATIUM| ",
          "ALIOQUIN|alioquin", "SPATIUM| ", "PER|per", "SPATIUM| ",
          "REDDE|redde", "SPATIUM| ", "EXCIDE|excide", "FINIS|",
          NIHIL } },
    { "verbum-maiusculum", "Si REDDE", { "IDENTIFICATOR|Si",
        "SPATIUM| ", "IDENTIFICATOR|REDDE", "FINIS|", NIHIL } },

    /* numeri */
    { "integer", "0 42 3000", { "NUMERUS_INTEGER|0", "SPATIUM| ",
        "NUMERUS_INTEGER|42", "SPATIUM| ", "NUMERUS_INTEGER|3000",
        "FINIS|", NIHIL } },
    { "fluitans", "1.0 0.0001 12.92", { "NUMERUS_FLUITANS|1.0",
        "SPATIUM| ", "NUMERUS_FLUITANS|0.0001", "SPATIUM| ",
        "NUMERUS_FLUITANS|12.92", "FINIS|", NIHIL } },
    { "exponens", "1e5 2.5e-3 6E+2 1e05", { "NUMERUS_FLUITANS|1e5",
        "SPATIUM| ", "NUMERUS_FLUITANS|2.5e-3", "SPATIUM| ",
        "NUMERUS_FLUITANS|6E+2", "SPATIUM| ", "NUMERUS_FLUITANS|1e05",
        "FINIS|", NIHIL } },
    { "signum-seorsum", "-1 +2.0", { "MINUS|-", "NUMERUS_INTEGER|1",
        "SPATIUM| ", "PLUS|+", "NUMERUS_FLUITANS|2.0", "FINIS|",
        NIHIL } },
    { "subtractio-sine-spatio", "1.0-f.x", { "NUMERUS_FLUITANS|1.0",
        "MINUS|-", "IDENTIFICATOR|f", "PUNCTUM|.", "IDENTIFICATOR|x",
        "FINIS|", NIHIL } },
    { "subtractio-post-e", "2e-x", { "NUMERUS_PRAVUS|2e", "MINUS|-",
        "IDENTIFICATOR|x", "FINIS|", NIHIL } },
    { "pravus-suffixum", "1.0f", { "NUMERUS_PRAVUS|1.0f", "FINIS|",
        NIHIL } },
    { "pravus-hex", "0x1F", { "NUMERUS_PRAVUS|0x1F", "FINIS|",
        NIHIL } },
    { "pravus-punctum", "1. 1..2 1.2.3", { "NUMERUS_PRAVUS|1.",
        "SPATIUM| ", "NUMERUS_PRAVUS|1..2", "SPATIUM| ",
        "NUMERUS_PRAVUS|1.2.3", "FINIS|", NIHIL } },
    { "pravus-exponens", "1e 1e+ 1.5e2e3", { "NUMERUS_PRAVUS|1e",
        "SPATIUM| ", "NUMERUS_PRAVUS|1e", "PLUS|+", "SPATIUM| ",
        "NUMERUS_PRAVUS|1.5e2e3", "FINIS|", NIHIL } },
    { "hex-e-signum", "0x1e+2", { "NUMERUS_PRAVUS|0x1e", "PLUS|+",
        "NUMERUS_INTEGER|2", "FINIS|", NIHIL } },
    { "pravus-nomen", "2abc", { "NUMERUS_PRAVUS|2abc", "FINIS|",
        NIHIL } },
    { "punctum-ante-digitum", ".5", { "PUNCTUM|.",
        "NUMERUS_INTEGER|5", "FINIS|", NIHIL } },
    { "membrum-post-parenthesim", "f2(1,2).x",
        { "IDENTIFICATOR|f2", "PARENTHESIS_APERTA|(",
          "NUMERUS_INTEGER|1", "COMMA|,", "NUMERUS_INTEGER|2",
          "PARENTHESIS_CLAUSA|)", "PUNCTUM|.", "IDENTIFICATOR|x",
          "FINIS|", NIHIL } },

    /* chordae */
    { "chorda", "includere \"communis.umbrator\"",
        { "INCLUDERE|includere", "SPATIUM| ",
          "CHORDA|\"communis.umbrator\"", "FINIS|", NIHIL } },
    { "chorda-vacua", "\"\"", { "CHORDA|\"\"", "FINIS|", NIHIL } },
    { "chorda-sine-effugio", "\"a\\\"b\"", { "CHORDA|\"a\\\"",
        "IDENTIFICATOR|b", "CHORDA_APERTA|\"", "FINIS|", NIHIL } },
    { "chorda-aperta-linea", "\"abc\nx", { "CHORDA_APERTA|\"abc",
        "LINEA|\n", "IDENTIFICATOR|x", "FINIS|", NIHIL } },
    { "chorda-aperta-crlf", "\"abc\r\nx", { "CHORDA_APERTA|\"abc",
        "LINEA|\r\n", "IDENTIFICATOR|x", "FINIS|", NIHIL } },
    { "chorda-aperta-finis", "\"abc", { "CHORDA_APERTA|\"abc",
        "FINIS|", NIHIL } },

    /* commenta */
    { "commentum", "a /* b */ c", { "IDENTIFICATOR|a", "SPATIUM| ",
        "COMMENTUM|/* b */", "SPATIUM| ", "IDENTIFICATOR|c", "FINIS|",
        NIHIL } },
    { "commentum-lineae", "/* a\n * b */x", { "COMMENTUM|/* a\n * b */",
        "IDENTIFICATOR|x", "FINIS|", NIHIL } },
    { "commentum-non-nidificatur", "/* a /* b */ c */",
        { "COMMENTUM|/* a /* b */", "SPATIUM| ", "IDENTIFICATOR|c",
          "SPATIUM| ", "STELLA|*", "SOLIDUS|/", "FINIS|", NIHIL } },
    { "commentum-brevissimum", "/**/", { "COMMENTUM|/**/", "FINIS|",
        NIHIL } },
    { "commentum-non-clausum-stella", "/*/", {
        "COMMENTUM_APERTUM|/*/", "FINIS|", NIHIL } },
    { "commentum-apertum", "x /* y\nz", { "IDENTIFICATOR|x",
        "SPATIUM| ", "COMMENTUM_APERTUM|/* y\nz", "FINIS|", NIHIL } },
    { "commentum-duplex-solidus", "// x", { "SOLIDUS|/", "SOLIDUS|/",
        "SPATIUM| ", "IDENTIFICATOR|x", "FINIS|", NIHIL } },
    { "chorda-in-commento", "/* \" */", { "COMMENTUM|/* \" */",
        "FINIS|", NIHIL } },
    { "commentum-in-chorda", "\"/* x\"", { "CHORDA|\"/* x\"", "FINIS|",
        NIHIL } },

    /* spatia et lineae */
    { "spatia", " \t  x", { "SPATIUM| \t  ", "IDENTIFICATOR|x",
        "FINIS|", NIHIL } },
    { "tabula-prima", "\tx", { "SPATIUM|\t", "IDENTIFICATOR|x",
        "FINIS|", NIHIL } },
    { "lineae", "a\n\nb\r\nc", { "IDENTIFICATOR|a", "LINEA|\n",
        "LINEA|\n", "IDENTIFICATOR|b", "LINEA|\r\n", "IDENTIFICATOR|c",
        "FINIS|", NIHIL } },
    { "cr-solus", "a\rb", { "IDENTIFICATOR|a", "IGNOTUM|\r",
        "IDENTIFICATOR|b", "FINIS|", NIHIL } },

    /* interpunctio et operatores */
    { "interpunctio", "(){},;:.?", { "PARENTHESIS_APERTA|(",
        "PARENTHESIS_CLAUSA|)", "BRACCHIUM_APERTUM|{",
        "BRACCHIUM_CLAUSUM|}", "COMMA|,", "SEMICOLON|;", "COLON|:",
        "PUNCTUM|.", "INTERROGATIO|?", "FINIS|", NIHIL } },
    { "quadrata", "a[1]", { "IDENTIFICATOR|a", "QUADRATUM_APERTUM|[",
        "NUMERUS_INTEGER|1", "QUADRATUM_CLAUSUM|]", "FINIS|",
        NIHIL } },
    { "assignationes", "= += -= *= /=", { "ASSIGNATIO|=", "SPATIUM| ",
        "PLUS_ASSIGNATIO|+=", "SPATIUM| ", "MINUS_ASSIGNATIO|-=",
        "SPATIUM| ", "STELLA_ASSIGNATIO|*=", "SPATIUM| ",
        "SOLIDUS_ASSIGNATIO|/=", "FINIS|", NIHIL } },
    { "comparationes", "< > <= >= == !=", { "MINOR|<", "SPATIUM| ",
        "MAIOR|>", "SPATIUM| ", "MINOR_AEQUALIS|<=", "SPATIUM| ",
        "MAIOR_AEQUALIS|>=", "SPATIUM| ", "AEQUALIS|==", "SPATIUM| ",
        "INAEQUALIS|!=", "FINIS|", NIHIL } },
    { "logica-et-bita", "&& || & | ! << >>", { "ET_LOGICUM|&&",
        "SPATIUM| ", "VEL_LOGICUM|||", "SPATIUM| ", "ET_BITORUM|&",
        "SPATIUM| ", "VEL_BITORUM||", "SPATIUM| ", "NEGATIO|!",
        "SPATIUM| ", "MOTUS_SINISTER|<<", "SPATIUM| ",
        "MOTUS_DEXTER|>>", "FINIS|", NIHIL } },
    { "longissimus", "<<= >>= === !== &&& |||", { "MOTUS_SINISTER|<<",
        "ASSIGNATIO|=", "SPATIUM| ", "MOTUS_DEXTER|>>", "ASSIGNATIO|=",
        "SPATIUM| ", "AEQUALIS|==", "ASSIGNATIO|=", "SPATIUM| ",
        "INAEQUALIS|!=", "ASSIGNATIO|=", "SPATIUM| ", "ET_LOGICUM|&&",
        "ET_BITORUM|&", "SPATIUM| ", "VEL_LOGICUM|||", "VEL_BITORUM||",
        "FINIS|", NIHIL } },
    { "incrementa", "i++ j-- a+++b", { "IDENTIFICATOR|i",
        "INCREMENTUM|++", "SPATIUM| ", "IDENTIFICATOR|j",
        "DECREMENTUM|--", "SPATIUM| ", "IDENTIFICATOR|a",
        "INCREMENTUM|++", "PLUS|+", "IDENTIFICATOR|b", "FINIS|",
        NIHIL } },
    { "arithmetica", "a*b/c+d-e", { "IDENTIFICATOR|a", "STELLA|*",
        "IDENTIFICATOR|b", "SOLIDUS|/", "IDENTIFICATOR|c", "PLUS|+",
        "IDENTIFICATOR|d", "MINUS|-", "IDENTIFICATOR|e", "FINIS|",
        NIHIL } },

    /* ignota */
    { "ignota-ascii", "a % b ^ ~ # @ $ [ ] ' \\ `",
        { "IDENTIFICATOR|a", "SPATIUM| ", "IGNOTUM|%", "SPATIUM| ",
          "IDENTIFICATOR|b", "SPATIUM| ", "IGNOTUM|^", "SPATIUM| ",
          "IGNOTUM|~", "SPATIUM| ", "IGNOTUM|#", "SPATIUM| ",
          "IGNOTUM|@", "SPATIUM| ", "IGNOTUM|$", "SPATIUM| ",
          "QUADRATUM_APERTUM|[", "SPATIUM| ", "QUADRATUM_CLAUSUM|]",
              "SPATIUM| ",
          "IGNOTUM|'", "SPATIUM| ", "IGNOTUM|\\", "SPATIUM| ",
          "IGNOTUM|`", "FINIS|", NIHIL } },
    { "ignotum-utf8", "a\xC3\xA9" "b", { "IDENTIFICATOR|a",
        "IGNOTUM|\xC3\xA9", "IDENTIFICATOR|b", "FINIS|", NIHIL } },
    { "ignotum-utf8-pravum", "a\xC3" "b\xFF", { "IDENTIFICATOR|a",
        "IGNOTUM|\xC3", "IDENTIFICATOR|b", "IGNOTUM|\xFF", "FINIS|",
        NIHIL } },

    /* sententiae verae */
    { "truncus", "truncus Tonus : propria {",
        { "TRUNCUS|truncus", "SPATIUM| ", "IDENTIFICATOR|Tonus",
          "SPATIUM| ", "COLON|:", "SPATIUM| ", "IDENTIFICATOR|propria",
          "SPATIUM| ", "BRACCHIUM_APERTUM|{", "FINIS|", NIHIL } },
    { "per", "per (j = -1; j <= 2; j++)",
        { "PER|per", "SPATIUM| ", "PARENTHESIS_APERTA|(",
          "IDENTIFICATOR|j", "SPATIUM| ", "ASSIGNATIO|=", "SPATIUM| ",
          "MINUS|-", "NUMERUS_INTEGER|1", "SEMICOLON|;", "SPATIUM| ",
          "IDENTIFICATOR|j", "SPATIUM| ", "MINOR_AEQUALIS|<=",
          "SPATIUM| ", "NUMERUS_INTEGER|2", "SEMICOLON|;", "SPATIUM| ",
          "IDENTIFICATOR|j", "INCREMENTUM|++", "PARENTHESIS_CLAUSA|)",
          "FINIS|", NIHIL } },
    { "ternarius", "i<0?1.0-f.x:f.x",
        { "IDENTIFICATOR|i", "MINOR|<", "NUMERUS_INTEGER|0",
          "INTERROGATIO|?", "NUMERUS_FLUITANS|1.0", "MINUS|-",
          "IDENTIFICATOR|f", "PUNCTUM|.", "IDENTIFICATOR|x", "COLON|:",
          "IDENTIFICATOR|f", "PUNCTUM|.", "IDENTIFICATOR|x", "FINIS|",
          NIHIL } }
};

interior vacuum
_exempla_probare (
    CredoContextus* c)
{
    MateriaLexiconRatum ratum;
     MateriaLexIudicium iudicium;
         UmbratorLector l;
           MateriaToken* t;
             Tegumentum  tegumentum;
     constans character* fons;
                    i32  numerus = (i32)(magnitudo(EXEMPLA)
                             / magnitudo(EXEMPLA[0]));
                    i32  e;
                    i32  k;
                    s32  mensura;

    CREDO_NECESSE(materia_lexicon_ratum_facere(&ratum,
        &UMBRATOR_LEXICON, &iudicium));
    imprimere("  exempla %u\n", numerus);
    CREDO_VERUM(numerus >= L);

    per (e = ZEPHYRUM; e < numerus; e++)
    {
        constans Exemplum* x = &EXEMPLA[e];

        mensura  = (s32)strlen(x->fons);
        fons     = _fons(c->piscina, x->fons, mensura);
        CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina, fons,
            mensura));
        per (k = ZEPHYRUM; x->exspectata[k] != NIHIL; k++)
        {
            t = umbrator_lector_proximum(&l);
            si (!_congruit(&ratum, t, x->exspectata[k]))
            {
                imprimere("  exemplum '%s' lexema %u: exspectatum "
                    "'%s', lectum %s|%.*s\n", x->titulus, k,
                    x->exspectata[k], t ? materia_lexicon_titulus(
                        &ratum, t->genus) : "NIHIL",
                    t ? (integer)t->valor.mensura : ZEPHYRUM,
                    t ? (constans character*)t->valor.datum : "");
            }
            CREDO_VERUM(_congruit(&ratum, t, x->exspectata[k]));
        }
        tegumentum = _tegere(c->piscina, fons, mensura);
        CREDO_VERUM(tegumentum.tectum);
    }
}


/* ==================================================
 * III. sedes et situs
 * ================================================== */

interior vacuum
_sedes_probare (
    CredoContextus* c)
{
    /* lexemata: f4 SP x ; LF | SP SP y SP = SP 1.0 ; CRLF | z FINIS */
         constans character* textus = "f4 x;\n  y = 1.0;\r\nz";
    hic_manens constans i32  SEDES[][II] = {
        { I, I }, { I, III }, { I, IV }, { I, V }, { I, VI },
        { II, I }, { II, III }, { II, IV }, { II, V }, { II, VI },
        { II, VII }, { II, X }, { II, XI },
        { III, I }, { III, II }
    };
     constans character* fons = _fons(c->piscina, textus,
                             (s32)strlen(textus));
         UmbratorLector l;
          UmbratorSitus s;
           MateriaToken* t;
           MateriaToken* u;
                    i32  k;

    CREDO_GRADUS("linea et columna cuiusque lexematis");
    CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina, fons,
        (s32)strlen(textus)));
    per (k = ZEPHYRUM; k < (i32)(magnitudo(SEDES)
        / magnitudo(SEDES[0]));
         k++)
    {
        t = umbrator_lector_proximum(&l);
        CREDO_NECESSE_NON_NIHIL(t);
        CREDO_AEQUALIS_I32(t->linea, SEDES[k][ZEPHYRUM]);
        CREDO_AEQUALIS_I32(t->columna, SEDES[k][I]);
    }
    CREDO_AEQUALIS_S32(t->genus, (s32)UMBRATOR_LEX_FINIS);

    CREDO_GRADUS("FINIS iterum et iterum");
    t = umbrator_lector_proximum(&l);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_S32(t->genus, (s32)UMBRATOR_LEX_FINIS);
    CREDO_AEQUALIS_I32(t->linea, III);
    CREDO_AEQUALIS_I32(t->columna, II);

    CREDO_GRADUS("commentum per lineas: sedes post id recta");
    textus  = "/* a\n b */ x";
    fons    = _fons(c->piscina, textus, (s32)strlen(textus));
    CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina, fons,
        (s32)strlen(textus)));
    (vacuum)umbrator_lector_proximum(&l);
    (vacuum)umbrator_lector_proximum(&l);
    t = umbrator_lector_proximum(&l);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_S32(t->genus, (s32)UMBRATOR_LEX_IDENTIFICATOR);
    CREDO_AEQUALIS_I32(t->linea, II);
    CREDO_AEQUALIS_I32(t->columna, VII);
    CREDO_AEQUALIS_S32(t->byte_offset, (s32)XI);

    CREDO_GRADUS("situs repositus: idem lexema iterum");
    textus  = "a\nbb ccc";
    fons    = _fons(c->piscina, textus, (s32)strlen(textus));
    CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina, fons,
        (s32)strlen(textus)));
    (vacuum)umbrator_lector_proximum(&l);
    (vacuum)umbrator_lector_proximum(&l);
    s = umbrator_lector_situs(&l);
    t = umbrator_lector_proximum(&l);
    (vacuum)umbrator_lector_proximum(&l);
    (vacuum)umbrator_lector_proximum(&l);
    umbrator_lector_situm_reponere(&l, s);
    u = umbrator_lector_proximum(&l);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_NECESSE_NON_NIHIL(u);
    CREDO_AEQUALIS_S32(u->byte_offset, t->byte_offset);
    CREDO_AEQUALIS_S32(u->byte_offset, (s32)II);
    CREDO_AEQUALIS_S32(u->genus, t->genus);
    CREDO_AEQUALIS_I32(u->linea, II);
    CREDO_AEQUALIS_I32(u->columna, I);
    CREDO_AEQUALIS_I32(u->valor.mensura, II);

    CREDO_GRADUS("mensura fontem terminat, non octetus nullus");
    {
        hic_manens constans character* constans TRUNCATA[][II] = {
            { "a<<", "<" }, { "abc", "ab" }, { "123", "12" },
            { "1.5", "1." }, { "x \t", " " }, { "\"a\"", "\"a" },
            { "si", "s" }, { "/**/", "/**" }
        };
        hic_manens constans s32 GENERA[] = {
            (s32)UMBRATOR_LEX_MINOR, (s32)UMBRATOR_LEX_IDENTIFICATOR,
            (s32)UMBRATOR_LEX_NUMERUS_INTEGER,
            (s32)UMBRATOR_LEX_NUMERUS_PRAVUS, (s32)UMBRATOR_LEX_SPATIUM,
            (s32)UMBRATOR_LEX_CHORDA_APERTA,
            (s32)UMBRATOR_LEX_IDENTIFICATOR,
            (s32)UMBRATOR_LEX_COMMENTUM_APERTUM
        };

        per (k = ZEPHYRUM;
             k < (i32)(magnitudo(GENERA) / magnitudo(GENERA[0])); k++)
        {
            /* mensura uno octeto brevior quam textus: lexema ultimum
             * octetum extra mensuram NON videt */
            textus  = TRUNCATA[k][ZEPHYRUM];
            fons    = _fons(c->piscina, textus, (s32)strlen(textus));
            CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina, fons,
                (s32)strlen(textus) - (s32)I));
            t = NIHIL;
            per (;;)
            {
                u = umbrator_lector_proximum(&l);
                CREDO_NECESSE_NON_NIHIL(u);
                si (u->genus == (s32)UMBRATOR_LEX_FINIS)
                {
                    frange;
                }
                t = u;
            }
            CREDO_NECESSE_NON_NIHIL(t);
            CREDO_AEQUALIS_S32(t->genus, GENERA[k]);
            CREDO_AEQUALIS_I32(t->valor.mensura,
                (i32)strlen(TRUNCATA[k][I]));
            CREDO_AEQUALIS_S32(u->byte_offset,
                (s32)strlen(textus) - (s32)I);
        }
    }

    CREDO_GRADUS("argumenta prava recusantur; fons NIHIL vacuus licet");
    CREDO_FALSUM(umbrator_lector_incipere(NIHIL, c->piscina, "a", I));
    CREDO_FALSUM(umbrator_lector_incipere(&l, NIHIL, "a", I));
    CREDO_FALSUM(umbrator_lector_incipere(&l, c->piscina, NIHIL, I));
    CREDO_FALSUM(umbrator_lector_incipere(&l, c->piscina, "a",
        (s32)-I));
    CREDO_NECESSE(umbrator_lector_incipere(&l, c->piscina, NIHIL,
        ZEPHYRUM));
    t = umbrator_lector_proximum(&l);
    CREDO_NECESSE_NON_NIHIL(t);
    CREDO_AEQUALIS_S32(t->genus, (s32)UMBRATOR_LEX_FINIS);
}


/* ==================================================
 * IV. umbratores veri
 * ================================================== */

hic_manens constans character* constans UMBRATORES[] = {
    "communis", "planus", "umbrosus", "lucidus", "triangulum",
    "caelum", "nebula", "tonus"
};

interior vacuum
_umbratores_probare (
    CredoContextus* c)
{
     character via[CXXVIII];
        chorda fons;
    Tegumentum tegumentum;
           i32 k;
           i32 summa = ZEPHYRUM;

    per (k = ZEPHYRUM;
         k < (i32)(magnitudo(UMBRATORES) / magnitudo(UMBRATORES[0]));
         k++)
    {
        sprintf(via, "umbrator/probationes/fixa/umbratores/%s.umbrator",
            UMBRATORES[k]);
        fons = filum_legere_totum(via, c->piscina);
        si (fons.mensura == ZEPHYRUM)
        {
            imprimere("  non lectum: %s\n", via);
        }
        CREDO_NECESSE(fons.mensura > ZEPHYRUM);
        tegumentum = _tegere(c->piscina,
            (constans character*)fons.datum, (s32)fons.mensura);
        si (!tegumentum.tectum || tegumentum.prava != ZEPHYRUM)
        {
            imprimere("  %s: tectum %u, prava %u\n", via,
                (i32)tegumentum.tectum, tegumentum.prava);
        }
        CREDO_VERUM(tegumentum.tectum);
        CREDO_AEQUALIS_I32(tegumentum.prava, ZEPHYRUM);
        CREDO_MAIOR_I32(tegumentum.lexemata, XX);
        summa += tegumentum.lexemata;
    }
    imprimere("  umbratores %u, lexemata %u\n", k, summa);
    CREDO_MAIOR_I32(summa, M);
}


/* ==================================================
 * V. tegumentum: octeti fortuiti
 * ================================================== */

interior vacuum
_fortuita_probare (
    CredoContextus* c)
{
    /* octeti qui regulas tangunt, saepius quam fortuiti puri */
    hic_manens constans character ALPHABETUM[] =
        "abesix_019..  \n\r\t\"/*+-=<>!&|(){},;:?%\\\xC3\xA9\xFF";
     character textus[LXIV + I];
    Tegumentum tegumentum;
           i32 semen = 12345u;
           i32 casus_numerus;
           i32 n;
           i32 k;
           i32 prava = ZEPHYRUM;

    per (casus_numerus = ZEPHYRUM; casus_numerus < MM; casus_numerus++)
    {
        semen  = semen * 1103515245u + 12345u;
        n      = (semen >> XVI) % LXIV;
        per (k = ZEPHYRUM; k < n; k++)
        {
            semen     = semen * 1103515245u + 12345u;
            textus[k] = (semen >> XX) % V == ZEPHYRUM
                ? (character)((semen >> VIII) & 0xFFu)
                : ALPHABETUM[(semen >> XVI)
                    % (magnitudo(ALPHABETUM) - I)];
        }
        textus[n] = '\0';
        tegumentum = _tegere(c->piscina, _fons(c->piscina, textus,
            (s32)n), (s32)n);
        si (!tegumentum.tectum)
        {
            imprimere("  casus %u non tectus (mensura %u)\n",
                casus_numerus, n);
        }
        CREDO_NECESSE(tegumentum.tectum);
        CREDO_VERUM(tegumentum.lexemata <= n);
        prava += tegumentum.prava;
    }
    imprimere("  casus %u, lexemata prava %u\n", casus_numerus, prava);
    CREDO_MAIOR_I32(prava, C);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lexicon", _lexicon_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "exempla", _exempla_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sedes", _sedes_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "umbratores", _umbratores_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fortuita", _fortuita_probare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_lector", SECTIONES);
}
