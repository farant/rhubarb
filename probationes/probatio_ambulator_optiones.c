/* probatio_ambulator_optiones.c - tabulae optionum ambulatoris: sanae
 * sunt, fines earum constantes modulorum sequuntur, quod homo tacet et
 * quod ex pluribus partibus sequitur idem manet */
#include "latina.h"
#include "acies_visus.h"
#include "ambulator_lumina.h"
#include "ambulator_mundi.h"
#include "ambulator_optiones.h"
#include "aura.h"
#include "charta_insulae.h"
#include "chorda.h"
#include "credo.h"
#include "genitor.h"
#include "incola_vita.h"
#include "opifices.h"
#include "passus_fixus.h"
#include "pictrix.h"
#include "piscina.h"
#include "terrenum.h"
#include "terrenum_longinqua.h"
#include "terrenum_tesserae.h"
#include "terrenum_tofi_loca.h"
#include "viatores.h"
#include <stdio.h>
#include <string.h>

#define VERBORUM  XVI

/* linea mandati ex textu, spatiis divisa; argv in @verba manet */
interior b32
_legere (
    constans character* linea,
              Optiones* o,
         OptionesCausa* causa)
{
    hic_manens character  verba[D];
    hic_manens character* argv[VERBORUM];
               character* p;
                 integer  n = 0;

    strcpy(verba, linea);

    per (p = strtok(verba, " "); p; p = strtok(NIHIL, " "))
    {
        argv[n++] = p;
    }
    redde ambulator_optiones_legere(n, argv, o, causa);
}

/* optio @titulus valorem @finis accipit, sequentem recusat */
interior b32
_finis (
    constans character* titulus,
                   s64  finis)
{
         Optiones o;
    OptionesCausa causa;
        character linea[C];
              b32 intra;

    sprintf(linea, "a %s %ld", titulus, (longus)finis);
    intra = _legere(linea, &o, &causa);
    sprintf(linea, "a %s %ld", titulus, (longus)finis + 1);
    si (!intra || _legere(linea, &o, &causa))
    {
        imprimere("    %s: non %ld\n", titulus, (longus)finis);
        redde FALSUM;
    }
    redde VERUM;
}

interior vacuum
_sectio_praestituta (
    CredoContextus* c)
{
         Optiones o;
    OptionesCausa causa;

    (vacuum)c;
    CREDO_VERUM(_legere("a", &o, &causa));
    CREDO_VERUM(ambulator_optiones_homo(&o));
    CREDO_FALSUM(ambulator_optiones_mundus_dictus(&o));
    CREDO_AEQUALIS_S64(o.terrenum.semen, -1);
    CREDO_AEQUALIS_S64(o.terrenum.insula, AMBULATOR_INSULA_TACITA);
    CREDO_AEQUALIS_S64(o.terrenum.longinqua,
        TERRENUM_LONGINQUA_RADIUS_MAXIMUS);
    CREDO_AEQUALIS_I32(o.terrenum.plaga, TERRENUM_PLAGA_PINETUM);
    CREDO_AEQUALIS_I32(o.terrenum.locus_tofi, TERRENUM_TOFI_LOCORUM);
    CREDO_AEQUALIS_S64(o.pictura.acies, ACIES_EXEMPLAR);
    CREDO_AEQUALIS_S64(o.fenestra.altitudo, 540);
    CREDO_AEQUALIS_S64(o.oculus.inclinatio, AMBULATOR_INCLINATIO_NULLA);
    CREDO_AEQUALIS_S64(o.pugna.pugna, -1);
    CREDO_FALSUM(o.cursus.passus.activus);
}

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_VERUM(_finis("-viatores", (s64)VIATORES_MAXIMI));
    CREDO_VERUM(_finis("-mappa", CHARTA_GRADUS_MAXIMUS));
    CREDO_VERUM(_finis("-operarii", OPIFICES_OPERARII_MAXIMI));
    CREDO_VERUM(_finis("-radius", TERRENUM_TESSERAE_RADIUS_MAXIMUS));
    CREDO_VERUM(_finis("-longinqua",
        TERRENUM_LONGINQUA_RADIUS_MAXIMUS));
    CREDO_VERUM(_finis("-vicani", INCOLA_VITA_MAXIMI));
    CREDO_VERUM(_finis("-lumina-foris",
        (s64)AMBULATOR_LUMINA_RESULTANTIA));
    CREDO_VERUM(_finis("-passus", PASSUS_FIXUS_MAXIMUS));
    CREDO_VERUM(_finis("-quadra", PASSUS_FIXUS_QUADRUM_MAXIMUM));
    CREDO_VERUM(_finis("-semen", GENITOR_SEMEN_MAXIMUM));
    CREDO_VERUM(_finis("-acies", ACIES_MODI - 1));
    CREDO_VERUM(_finis("-acies-vis",
        (s64)(ACIES_VIS_MAXIMA * 100.0f)));
    CREDO_VERUM(_finis("-aura", AURA_GENERA - 1));
}

/* quod optio una in parte alia mutat */
interior vacuum
_sectio_coniuncta (
    CredoContextus* c)
{
         Optiones o;
    OptionesCausa causa;

    (vacuum)c;
    CREDO_VERUM(_legere("a -occulta 1728x1080", &o, &causa));
    CREDO_VERUM(o.fenestra.in_fenestra && o.pictura.machina);
    CREDO_AEQUALIS_I32(o.fenestra.occulta[ZEPHYRUM], 1728);
    CREDO_AEQUALIS_I32(o.fenestra.occulta[I], 1080);
    CREDO_FALSUM(ambulator_optiones_homo(&o));
    CREDO_VERUM(_legere("a -occulta 8192x64", &o, &causa));
    CREDO_FALSUM(_legere("a -occulta 8193x64", &o, &causa));
    CREDO_AEQUALIS_I32(PICTRIX_META_FIXA_MAXIMA, 8192);
    CREDO_VERUM(_legere("a -fenestra -schirmus", &o, &causa));
    CREDO_FALSUM(o.fenestra.in_fenestra);
    CREDO_VERUM(_legere("a -castella 0 -ad-castellum", &o, &causa));
    CREDO_AEQUALIS_S64(o.castella.castella, 1);
    CREDO_VERUM(_legere("a -passus 0", &o, &causa));
    CREDO_VERUM(o.cursus.passus.activus);
    CREDO_AEQUALIS_S64(o.cursus.passus.passus, PASSUS_FIXUS_ORDINARIUS);
    CREDO_VERUM(ambulator_optiones_passum(&o));
    CREDO_AEQUALIS_S64(o.pugna.pugna, 0);
    CREDO_VERUM(_legere("a -plaga palus -locus-tofi coni", &o, &causa));
    CREDO_AEQUALIS_I32(o.terrenum.plaga, TERRENUM_PLAGA_PALUS);
    CREDO_AEQUALIS_I32(o.terrenum.locus_tofi, TERRENUM_TOFI_CONI);
    CREDO_VERUM(_legere("a -additamentum x -additamentum y", &o,
        &causa));
    CREDO_AEQUALIS_I32(o.constitutio.additamenta.numerus, II);
}

interior vacuum
_sectio_recusata (
    CredoContextus* c)
{
         Optiones o;
    OptionesCausa causa;

    (vacuum)c;
    CREDO_FALSUM(_legere("a -hora 24", &o, &causa));
    CREDO_VERUM(strstr(causa.textus, "-hora") != NIHIL);
    CREDO_FALSUM(_legere("a -ignota", &o, &causa));
    CREDO_FALSUM(_legere("a -plaga silva", &o, &causa));
    CREDO_VERUM(strstr(causa.textus, "-plaga") != NIHIL);
    CREDO_FALSUM(_legere("a -locus-tofi silva", &o, &causa));
    CREDO_FALSUM(_legere("a -persona nemo", &o, &causa));
    CREDO_FALSUM(_legere("a -tuber x", &o, &causa));
    CREDO_FALSUM(_legere("a -qualitas x=", &o, &causa));
    CREDO_FALSUM(causa.usus);
    CREDO_FALSUM(_legere("a -usus", &o, &causa));
    CREDO_VERUM(causa.usus);
}

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
    character* textus = chorda_ut_cstr(
        ambulator_optiones_usus(c->piscina), c->piscina);

    CREDO_VERUM(strstr(textus, "\nRoads:\n") != NIHIL);
    CREDO_VERUM(strstr(textus, "  -viatores N ") != NIHIL);
    CREDO_VERUM(strstr(textus, "\nTest runs:\n") != NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "praestituta", _sectio_praestituta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "coniuncta", _sectio_coniuncta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusata", _sectio_recusata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_optiones", SECTIONES);
}
