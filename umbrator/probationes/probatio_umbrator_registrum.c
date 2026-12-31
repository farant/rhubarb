/* probatio_umbrator_registrum.c - Registrum generum linguae umbratorum
 *
 * DUAE CUSTODIAE (exemplar probatio_toml_registrum; ordo lexici in
 * probatio_umbrator_lector asseritur):
 *
 *  1. RANCOR tabularum coctarum: umbrator_registrum_coctum.{h,c} ex
 *     umbrator.registrum.stml GENERATAE - redditio in memoria contra
 *     plagulas commissas OCTETIM (materia_registrum_recens).
 *  2. ORDO GENERUM per titulos, OFFSETS LOCORUM CONTIGUI, et LOCI
 *     NOMINATI (enumerationes umbrator_registrum.h, manu scriptae)
 *     contra titulos tabulae generatae. Genera quae enumerationem
 *     communem habent hic SEORSUM enumerantur.
 * Et diagnostica declarata: una per absentiam et una pro 'malum'.
 */

#include "latina.h"
#include "credo.h"
#include "umbrator_registrum.h"
#include "materia_arbor.h"
#include "materia_coctor.h"
#include "piscina.h"
#include "lectiones.h"
#include <stdio.h>
#include <string.h>

nomen structura {
                    s32  genus;
                    i32  locus;
     constans character* titulus;
} LocusNominatus;

/* Tituli generum nodorum, ordine declarationis */
hic_manens constans character* constans GENERA_EXSPECTATA[] = {
    "documentum",
    "inclusio",
    "truncus",
    "structura",
    "membrum",
    "series",
    "sensus",
    "res",
    "functio",
    "parametra",
    "parametrum",
    "comma",
    "clausus",
    "declaratio",
    "initium",
    "sententia",
    "si",
    "alioquin",
    "per",
    "redde",
    "excide",
    "assignatio",
    "ternarium",
    "binarium",
    "unarium",
    "postfixum",
    "vocatio",
    "argumenta",
    "accessus",
    "indicatio",
    "grex",
    "titulus",
    "numerus",
    "malum"
};

/* Omnis locus omnis generis: enumeratio umbrator_registrum.h contra
 * titulum tabulae generatae */
hic_manens constans LocusNominatus LOCI_NOMINATI[] = {
    { (s32)UMBRATOR_GENUS_DOCUMENTUM,
        (i32)UMBRATOR_DOCUMENTUM_LIBERI, "liberi" },
    { (s32)UMBRATOR_GENUS_DOCUMENTUM,
        (i32)UMBRATOR_DOCUMENTUM_CAUDA, "cauda" },
    { (s32)UMBRATOR_GENUS_INCLUSIO,
        (i32)UMBRATOR_INCLUSIO_TOK_INCLUDERE, "tok_includere" },
    { (s32)UMBRATOR_GENUS_INCLUSIO,
        (i32)UMBRATOR_INCLUSIO_TOK_VIA, "tok_via" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_TOK_TRUNCUS, "tok_truncus" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_TOK_COLON, "tok_colon" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_TOK_SEDES, "tok_sedes" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_MEMBRA, "membra" },
    { (s32)UMBRATOR_GENUS_TRUNCUS,
        (i32)UMBRATOR_TRUNCUS_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_STRUCTURA,
        (i32)UMBRATOR_STRUCTURA_TOK_STRUCTURA, "tok_structura" },
    { (s32)UMBRATOR_GENUS_STRUCTURA,
        (i32)UMBRATOR_STRUCTURA_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_STRUCTURA,
        (i32)UMBRATOR_STRUCTURA_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_STRUCTURA,
        (i32)UMBRATOR_STRUCTURA_MEMBRA, "membra" },
    { (s32)UMBRATOR_GENUS_STRUCTURA,
        (i32)UMBRATOR_STRUCTURA_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_MEMBRUM,
        (i32)UMBRATOR_MEMBRUM_TOK_TYPUS, "tok_typus" },
    { (s32)UMBRATOR_GENUS_MEMBRUM,
        (i32)UMBRATOR_MEMBRUM_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_MEMBRUM,
        (i32)UMBRATOR_MEMBRUM_SERIES, "series" },
    { (s32)UMBRATOR_GENUS_MEMBRUM,
        (i32)UMBRATOR_MEMBRUM_SENSUS, "sensus" },
    { (s32)UMBRATOR_GENUS_MEMBRUM,
        (i32)UMBRATOR_MEMBRUM_TOK_FINIS, "tok_finis" },
    { (s32)UMBRATOR_GENUS_SERIES,
        (i32)UMBRATOR_SERIES_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_SERIES,
        (i32)UMBRATOR_SERIES_TOK_NUMERUS, "tok_numerus" },
    { (s32)UMBRATOR_GENUS_SERIES,
        (i32)UMBRATOR_SERIES_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_SENSUS,
        (i32)UMBRATOR_SENSUS_TOK_COLON, "tok_colon" },
    { (s32)UMBRATOR_GENUS_SENSUS,
        (i32)UMBRATOR_SENSUS_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_RES,
        (i32)UMBRATOR_RES_TOK_TYPUS, "tok_typus" },
    { (s32)UMBRATOR_GENUS_RES,
        (i32)UMBRATOR_RES_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_RES,
        (i32)UMBRATOR_RES_TOK_COLON, "tok_colon" },
    { (s32)UMBRATOR_GENUS_RES,
        (i32)UMBRATOR_RES_TOK_INDEX, "tok_index" },
    { (s32)UMBRATOR_GENUS_RES,
        (i32)UMBRATOR_RES_TOK_FINIS, "tok_finis" },
    { (s32)UMBRATOR_GENUS_FUNCTIO,
        (i32)UMBRATOR_FUNCTIO_TOK_GRADUS, "tok_gradus" },
    { (s32)UMBRATOR_GENUS_FUNCTIO,
        (i32)UMBRATOR_FUNCTIO_TOK_TYPUS, "tok_typus" },
    { (s32)UMBRATOR_GENUS_FUNCTIO,
        (i32)UMBRATOR_FUNCTIO_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_FUNCTIO,
        (i32)UMBRATOR_FUNCTIO_PARAMETRA, "parametra" },
    { (s32)UMBRATOR_GENUS_FUNCTIO,
        (i32)UMBRATOR_FUNCTIO_CORPUS, "corpus" },
    { (s32)UMBRATOR_GENUS_PARAMETRA,
        (i32)UMBRATOR_INCLUSA_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_PARAMETRA,
        (i32)UMBRATOR_INCLUSA_LIBERI, "liberi" },
    { (s32)UMBRATOR_GENUS_PARAMETRA,
        (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_PARAMETRUM,
        (i32)UMBRATOR_PARAMETRUM_TOK_TYPUS, "tok_typus" },
    { (s32)UMBRATOR_GENUS_PARAMETRUM,
        (i32)UMBRATOR_PARAMETRUM_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_PARAMETRUM,
        (i32)UMBRATOR_PARAMETRUM_SENSUS, "sensus" },
    { (s32)UMBRATOR_GENUS_COMMA,
        (i32)UMBRATOR_LEXEMA_TOK, "tok" },
    { (s32)UMBRATOR_GENUS_CLAUSUS,
        (i32)UMBRATOR_INCLUSA_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_CLAUSUS,
        (i32)UMBRATOR_INCLUSA_LIBERI, "liberi" },
    { (s32)UMBRATOR_GENUS_CLAUSUS,
        (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_DECLARATIO,
        (i32)UMBRATOR_DECLARATIO_TOK_TYPUS, "tok_typus" },
    { (s32)UMBRATOR_GENUS_DECLARATIO,
        (i32)UMBRATOR_DECLARATIO_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_DECLARATIO,
        (i32)UMBRATOR_DECLARATIO_INITIUM, "initium" },
    { (s32)UMBRATOR_GENUS_DECLARATIO,
        (i32)UMBRATOR_DECLARATIO_TOK_FINIS, "tok_finis" },
    { (s32)UMBRATOR_GENUS_INITIUM,
        (i32)UMBRATOR_INITIUM_TOK_SIGNUM, "tok_signum" },
    { (s32)UMBRATOR_GENUS_INITIUM,
        (i32)UMBRATOR_INITIUM_VALOR, "valor" },
    { (s32)UMBRATOR_GENUS_SENTENTIA,
        (i32)UMBRATOR_SENTENTIA_EXPRESSIO, "expressio" },
    { (s32)UMBRATOR_GENUS_SENTENTIA,
        (i32)UMBRATOR_SENTENTIA_TOK_FINIS, "tok_finis" },
    { (s32)UMBRATOR_GENUS_SI,
        (i32)UMBRATOR_SI_TOK_SI, "tok_si" },
    { (s32)UMBRATOR_GENUS_SI,
        (i32)UMBRATOR_SI_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_SI,
        (i32)UMBRATOR_SI_CONDITIO, "conditio" },
    { (s32)UMBRATOR_GENUS_SI,
        (i32)UMBRATOR_SI_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_SI,
        (i32)UMBRATOR_SI_CORPUS, "corpus" },
    { (s32)UMBRATOR_GENUS_SI,
        (i32)UMBRATOR_SI_ALIOQUIN, "alioquin" },
    { (s32)UMBRATOR_GENUS_ALIOQUIN,
        (i32)UMBRATOR_ALIOQUIN_TOK_ALIOQUIN, "tok_alioquin" },
    { (s32)UMBRATOR_GENUS_ALIOQUIN,
        (i32)UMBRATOR_ALIOQUIN_CORPUS, "corpus" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_TOK_PER, "tok_per" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_INITIUM, "initium" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_TOK_FINIS_PRIMUS, "tok_finis_primus" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_CONDITIO, "conditio" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_TOK_FINIS_ALTER, "tok_finis_alter" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_GRADUS, "gradus" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_PER,
        (i32)UMBRATOR_PER_CORPUS, "corpus" },
    { (s32)UMBRATOR_GENUS_REDDE,
        (i32)UMBRATOR_REDDE_TOK_REDDE, "tok_redde" },
    { (s32)UMBRATOR_GENUS_REDDE,
        (i32)UMBRATOR_REDDE_VALOR, "valor" },
    { (s32)UMBRATOR_GENUS_REDDE,
        (i32)UMBRATOR_REDDE_TOK_FINIS, "tok_finis" },
    { (s32)UMBRATOR_GENUS_EXCIDE,
        (i32)UMBRATOR_EXCIDE_TOK_EXCIDE, "tok_excide" },
    { (s32)UMBRATOR_GENUS_EXCIDE,
        (i32)UMBRATOR_EXCIDE_TOK_FINIS, "tok_finis" },
    { (s32)UMBRATOR_GENUS_ASSIGNATIO,
        (i32)UMBRATOR_BINARIUM_SINISTER, "sinister" },
    { (s32)UMBRATOR_GENUS_ASSIGNATIO,
        (i32)UMBRATOR_BINARIUM_TOK_OPERATOR, "tok_operator" },
    { (s32)UMBRATOR_GENUS_ASSIGNATIO,
        (i32)UMBRATOR_BINARIUM_DEXTER, "dexter" },
    { (s32)UMBRATOR_GENUS_TERNARIUM,
        (i32)UMBRATOR_TERNARIUM_CONDITIO, "conditio" },
    { (s32)UMBRATOR_GENUS_TERNARIUM,
        (i32)UMBRATOR_TERNARIUM_TOK_INTERROGATIO, "tok_interrogatio" },
    { (s32)UMBRATOR_GENUS_TERNARIUM,
        (i32)UMBRATOR_TERNARIUM_VERUM, "verum" },
    { (s32)UMBRATOR_GENUS_TERNARIUM,
        (i32)UMBRATOR_TERNARIUM_TOK_COLON, "tok_colon" },
    { (s32)UMBRATOR_GENUS_TERNARIUM,
        (i32)UMBRATOR_TERNARIUM_FALSUM, "falsum" },
    { (s32)UMBRATOR_GENUS_BINARIUM,
        (i32)UMBRATOR_BINARIUM_SINISTER, "sinister" },
    { (s32)UMBRATOR_GENUS_BINARIUM,
        (i32)UMBRATOR_BINARIUM_TOK_OPERATOR, "tok_operator" },
    { (s32)UMBRATOR_GENUS_BINARIUM,
        (i32)UMBRATOR_BINARIUM_DEXTER, "dexter" },
    { (s32)UMBRATOR_GENUS_UNARIUM,
        (i32)UMBRATOR_UNARIUM_TOK_OPERATOR, "tok_operator" },
    { (s32)UMBRATOR_GENUS_UNARIUM,
        (i32)UMBRATOR_UNARIUM_OPERANDUS, "operandus" },
    { (s32)UMBRATOR_GENUS_POSTFIXUM,
        (i32)UMBRATOR_POSTFIXUM_OPERANDUS, "operandus" },
    { (s32)UMBRATOR_GENUS_POSTFIXUM,
        (i32)UMBRATOR_POSTFIXUM_TOK_OPERATOR, "tok_operator" },
    { (s32)UMBRATOR_GENUS_VOCATIO,
        (i32)UMBRATOR_VOCATIO_FUNCTIO, "functio" },
    { (s32)UMBRATOR_GENUS_VOCATIO,
        (i32)UMBRATOR_VOCATIO_ARGUMENTA, "argumenta" },
    { (s32)UMBRATOR_GENUS_ARGUMENTA,
        (i32)UMBRATOR_INCLUSA_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_ARGUMENTA,
        (i32)UMBRATOR_INCLUSA_LIBERI, "liberi" },
    { (s32)UMBRATOR_GENUS_ARGUMENTA,
        (i32)UMBRATOR_INCLUSA_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_ACCESSUS,
        (i32)UMBRATOR_ACCESSUS_OPERANDUS, "operandus" },
    { (s32)UMBRATOR_GENUS_ACCESSUS,
        (i32)UMBRATOR_ACCESSUS_TOK_PUNCTUM, "tok_punctum" },
    { (s32)UMBRATOR_GENUS_ACCESSUS,
        (i32)UMBRATOR_ACCESSUS_TOK_TITULUS, "tok_titulus" },
    { (s32)UMBRATOR_GENUS_INDICATIO,
        (i32)UMBRATOR_INDICATIO_OPERANDUS, "operandus" },
    { (s32)UMBRATOR_GENUS_INDICATIO,
        (i32)UMBRATOR_INDICATIO_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_INDICATIO,
        (i32)UMBRATOR_INDICATIO_INDEX, "index" },
    { (s32)UMBRATOR_GENUS_INDICATIO,
        (i32)UMBRATOR_INDICATIO_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_GREX,
        (i32)UMBRATOR_GREX_TOK_APERTURA, "tok_apertura" },
    { (s32)UMBRATOR_GENUS_GREX,
        (i32)UMBRATOR_GREX_EXPRESSIO, "expressio" },
    { (s32)UMBRATOR_GENUS_GREX,
        (i32)UMBRATOR_GREX_TOK_CLAUSURA, "tok_clausura" },
    { (s32)UMBRATOR_GENUS_TITULUS,
        (i32)UMBRATOR_LEXEMA_TOK, "tok" },
    { (s32)UMBRATOR_GENUS_NUMERUS,
        (i32)UMBRATOR_LEXEMA_TOK, "tok" },
    { (s32)UMBRATOR_GENUS_MALUM,
        (i32)UMBRATOR_MALUM_TOKENS, "tokens" }
};

interior vacuum
_tabulas_coctas_probare (
    CredoContextus* c)
{
    constans character* radix = lectiones_ambitus("RHUBARB_RADIX");
         MateriaRancor  rancor;

    si (!materia_registrum_recens(c->piscina, radix != NIHIL ? radix
        : ".", "umbrator/grammatica/umbrator.registrum.stml", &rancor))
    {
        imprimere("    recusatio: %.*s\n",
            (integer)rancor.causa.mensura,
            (constans character*)rancor.causa.datum);
        CREDO_CULPA("declaratio absens aut recusata");
        redde;
    }
    si (!rancor.recens)
    {
        imprimere("    RANCIDUM: %.*s:%u\n",
            (integer)rancor.via.mensura,
            (constans character*)rancor.via.datum, rancor.linea);
    }
    CREDO_VERUM(rancor.recens);
    CREDO_AEQUALIS_I32(rancor.coctio.numerus_locorum,
        UMBRATOR_REGISTRUM.numerus_locorum);
    CREDO_AEQUALIS_I32(rancor.coctio.numerus_generum,
        UMBRATOR_REGISTRUM.numerus_generum);
}

interior vacuum
_registrum_probare (
    CredoContextus* c)
{
    i32 i;
    i32 exspectatus_offset = ZEPHYRUM;
    i32 numerus_nominatorum = (i32)(magnitudo(LOCI_NOMINATI)
            / magnitudo(LOCI_NOMINATI[0]));

    (vacuum)c;
    CREDO_GRADUS("genera ordine declarationis");
    CREDO_AEQUALIS_I32(UMBRATOR_REGISTRUM.numerus_generum,
        (i32)UMBRATOR_GENUS_NUMERUS_GENERUM);
    CREDO_AEQUALIS_I32((i32)UMBRATOR_GENUS_NUMERUS_GENERUM, XXXIV);
    CREDO_AEQUALIS_I32(UMBRATOR_REGISTRUM.numerus_locorum, 109u);
    CREDO_AEQUALIS_I32((i32)(magnitudo(GENERA_EXSPECTATA)
        / magnitudo(GENERA_EXSPECTATA[0])),
        (i32)UMBRATOR_GENUS_NUMERUS_GENERUM);
    per (i = ZEPHYRUM; i < (i32)UMBRATOR_GENUS_NUMERUS_GENERUM; i++)
    {
        CREDO_NECESSE_NON_NIHIL(UMBRATOR_REGISTRUM.genera[i].titulus);
        CREDO_VERUM(strcmp(UMBRATOR_REGISTRUM.genera[i].titulus,
            GENERA_EXSPECTATA[i]) == ZEPHYRUM);
        CREDO_AEQUALIS_S32(materia_arbor_genus_index(
            &UMBRATOR_REGISTRUM, GENERA_EXSPECTATA[i],
            (i32)strlen(GENERA_EXSPECTATA[i])), (s32)i);
    }
    CREDO_VERUM(strcmp(GENERA_EXSPECTATA[UMBRATOR_GENUS_MALUM], "malum")
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(GENERA_EXSPECTATA[UMBRATOR_GENUS_BINARIUM],
        "binarium") == ZEPHYRUM);

    CREDO_GRADUS("offsets locorum contigui");
    per (i = ZEPHYRUM; i < (i32)UMBRATOR_GENUS_NUMERUS_GENERUM; i++)
    {
        CREDO_AEQUALIS_I32(UMBRATOR_REGISTRUM.genera[i].loci_offset,
            exspectatus_offset);
        CREDO_MAIOR_I32(UMBRATOR_REGISTRUM.genera[i].loci_numerus,
            ZEPHYRUM);
        exspectatus_offset += UMBRATOR_REGISTRUM.genera[i].loci_numerus;
    }
    CREDO_AEQUALIS_I32(exspectatus_offset,
        UMBRATOR_REGISTRUM.numerus_locorum);

    CREDO_GRADUS("loci nominati contra titulos tabulae");
    CREDO_AEQUALIS_I32(numerus_nominatorum,
        UMBRATOR_REGISTRUM.numerus_locorum);
    per (i = ZEPHYRUM; i < numerus_nominatorum; i++)
    {
        constans LocusNominatus* n = &LOCI_NOMINATI[i];
                            i32  absolutus;

        CREDO_MINOR_I32(n->locus,
            UMBRATOR_REGISTRUM.genera[n->genus].loci_numerus);
        absolutus = UMBRATOR_REGISTRUM.genera[n->genus].loci_offset
            + n->locus;
        si (strcmp(UMBRATOR_REGISTRUM.loci[absolutus].titulus,
            n->titulus) != ZEPHYRUM)
        {
            imprimere("    locus %u: '%s' contra '%s'\n", i,
                UMBRATOR_REGISTRUM.loci[absolutus].titulus, n->titulus);
        }
        CREDO_VERUM(strcmp(UMBRATOR_REGISTRUM.loci[absolutus].titulus,
            n->titulus) == ZEPHYRUM);
    }

    CREDO_GRADUS("diagnostica declarata: LIV absentiae et malum");
    CREDO_AEQUALIS_I32(UMBRATOR_DIAGNOSTICA.numerus, LV);
    CREDO_AEQUALIS_I32(UMBRATOR_DIAGNOSTICA.numerus_inanium, II);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tabulae coctae recentes", _tabulas_coctas_probare, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "registrum: ordo, contiguitas, loci nominati", _registrum_probare,
        NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("umbrator_registrum", SECTIONES);
}
