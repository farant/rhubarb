/* umbrator_lexicon.c - Descriptor lexicalis linguae umbratorum
 *
 * Vide umbrator_lexicon.h. Ordo ordinem UmbratorLexGenus sequitur;
 * probatio_umbrator_lector id asserit per titulos.
 */

#include "umbrator_lexicon.h"

#define VERBATIM(titulus) \
    { titulus, NIHIL, MATERIA_LEX_VERBATIM, MATERIA_MUNUS_SUBSTANTIVUM }
#define FIXUM(titulus, orthographia) \
    { titulus, orthographia, MATERIA_LEX_FIXUM, \
        MATERIA_MUNUS_SUBSTANTIVUM }

hic_manens constans MateriaLexGenus GENERA_UMBRATORIS[] = {
    { "FINIS", "", MATERIA_LEX_FIXUM, MATERIA_MUNUS_FINIS },

    /* nomina et valores */
    VERBATIM("IDENTIFICATOR"),
    VERBATIM("NUMERUS_INTEGER"),
    VERBATIM("NUMERUS_FLUITANS"),
    VERBATIM("NUMERUS_PRAVUS"),
    VERBATIM("CHORDA"),
    VERBATIM("CHORDA_APERTA"),

    /* verba reservata */
    FIXUM("INCLUDERE",  "includere"),
    FIXUM("TRUNCUS",    "truncus"),
    FIXUM("STRUCTURA",  "structura"),
    FIXUM("VERTEX",     "vertex"),
    FIXUM("PIXELUM",    "pixelum"),
    FIXUM("SI",         "si"),
    FIXUM("ALIOQUIN",   "alioquin"),
    FIXUM("PER",        "per"),
    FIXUM("REDDE",      "redde"),
    FIXUM("EXCIDE",     "excide"),

    /* interpunctio */
    FIXUM("PARENTHESIS_APERTA", "("),
    FIXUM("PARENTHESIS_CLAUSA", ")"),
    FIXUM("BRACCHIUM_APERTUM",  "{"),
    FIXUM("BRACCHIUM_CLAUSUM",  "}"),
    FIXUM("QUADRATUM_APERTUM",  "["),
    FIXUM("QUADRATUM_CLAUSUM",  "]"),
    FIXUM("COMMA",              ","),
    FIXUM("SEMICOLON",          ";"),
    FIXUM("COLON",              ":"),
    FIXUM("PUNCTUM",            "."),
    FIXUM("INTERROGATIO",       "?"),

    /* assignationes */
    FIXUM("ASSIGNATIO",         "="),
    FIXUM("PLUS_ASSIGNATIO",    "+="),
    FIXUM("MINUS_ASSIGNATIO",   "-="),
    FIXUM("STELLA_ASSIGNATIO",  "*="),
    FIXUM("SOLIDUS_ASSIGNATIO", "/="),
    FIXUM("INCREMENTUM",        "++"),
    FIXUM("DECREMENTUM",        "--"),

    /* operatores */
    FIXUM("PLUS",           "+"),
    FIXUM("MINUS",          "-"),
    FIXUM("STELLA",         "*"),
    FIXUM("SOLIDUS",        "/"),
    FIXUM("NEGATIO",        "!"),
    FIXUM("MINOR",          "<"),
    FIXUM("MAIOR",          ">"),
    FIXUM("MINOR_AEQUALIS", "<="),
    FIXUM("MAIOR_AEQUALIS", ">="),
    FIXUM("AEQUALIS",       "=="),
    FIXUM("INAEQUALIS",     "!="),
    FIXUM("ET_LOGICUM",     "&&"),
    FIXUM("VEL_LOGICUM",    "||"),
    FIXUM("ET_BITORUM",     "&"),
    FIXUM("VEL_BITORUM",    "|"),
    FIXUM("MOTUS_SINISTER", "<<"),
    FIXUM("MOTUS_DEXTER",   ">>"),

    /* trivia */
    { "SPATIUM", NIHIL, MATERIA_LEX_VERBATIM, MATERIA_MUNUS_SPATIUM },
    { "LINEA", "\n", MATERIA_LEX_TERMINATOR, MATERIA_MUNUS_LINEA },
    { "COMMENTUM", NIHIL, MATERIA_LEX_VERBATIM,
        MATERIA_MUNUS_COMMENTUM },

    /* quae grammatica ponere non potest */
    VERBATIM("COMMENTUM_APERTUM"),
    VERBATIM("IGNOTUM")
};

constans MateriaLexiconCoctum UMBRATOR_LEXICON = {
    GENERA_UMBRATORIS,
    (i32)(magnitudo(GENERA_UMBRATORIS)
        / magnitudo(GENERA_UMBRATORIS[0])),
    "umbrator-",
    (s32)-I   /* SPATIUM VERBATIM: compressio nulla (exemplar toml) */
};
