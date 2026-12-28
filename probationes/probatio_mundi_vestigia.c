/* probatio_mundi_vestigia.c - idem mundus in omni machina: friationes
 * partium mundi, quae in MSVC, gcc, clang eaedem inventae sunt.
 *
 * FRIATIO MUTATA: aut generator de industria mutatus est (tunc valor
 * novus ex 'bin/mundi_vestigia -sectio S' huc scribitur) aut machina
 * haec mundum alium gignit (tunc in alia machina eadem linea curratur
 * et per -valores comparetur). Illud in UNA machina non discernitur.
 *
 * CASTELLA et betula_in_saxo hic DESUNT: consilia eorum 2026-12-28
 * inter machinas differebant (lib/mundi_vestigia.worklog.md).
 * Addantur cum lib/castella.c et lib/genitor_betula.c convertuntur. */

#include "latina.h"
#include "credo.h"
#include "mundi_vestigia.h"
#include <string.h>

nomen structura {
    constans character* clavis;
                   i32  altum;
                   i32  imum;
} Aureum;

/* terra: ALTITUDINES solae; res et colores cum speciebus plantarum
 * saepe de industria mutantur */
hic_manens constans Aureum AUREA[] = {
    { "situs/pinetum/7/genera",
        0x38C29544UL, 0xF3597CC8UL },
    { "situs/pinetum/7/loca",
        0xE9350997UL, 0x4D5F3A05UL },
    { "situs/pinetum/8/genera",
        0x57CB6041UL, 0x04A6E318UL },
    { "situs/pinetum/8/loca",
        0x972D6DC4UL, 0x91C9BDCEUL },
    { "situs/palus/7/genera",
        0xBE80C4F0UL, 0x86B52174UL },
    { "situs/palus/7/loca",
        0xA47835F0UL, 0xFDB2E1F1UL },
    { "situs/palus/8/genera",
        0xF95C19F0UL, 0xDBC17CE8UL },
    { "situs/palus/8/loca",
        0xDB4ADF15UL, 0x591EDA04UL },
    { "terra/pinetum/7/altitudo",
        0x30277438UL, 0x9737035FUL },
    { "terra/pinetum/8/altitudo",
        0x12F6AE4BUL, 0xD7F56BE6UL },
    { "terra/pinetum/9/altitudo",
        0x641ECB83UL, 0xA1F2F23EUL },
    { "terra/palus/7/altitudo",
        0x6F4862D1UL, 0x07A79FA2UL },
    { "terra/palus/8/altitudo",
        0x573526C8UL, 0x8B589A73UL },
    { "terra/palus/9/altitudo",
        0xD0A9E01CUL, 0x90A98CF4UL }
};

#define AUREORUM  ((i32)(magnitudo(AUREA) / magnitudo(AUREA[0])))

nomen structura {
    i32 inventa;
    i32 omnia;
} Audita;

interior vacuum
_audire (
                     vacuum* datum,
    constans MundiVestigium* v)
{
    Audita* a = (Audita*)datum;
       i32  k;

    a->omnia++;
    per (k = ZEPHYRUM; k < AUREORUM; k++)
    {
        si (strcmp(AUREA[k].clavis, v->clavis) == ZEPHYRUM)
        {
            CREDO_GRADUS(AUREA[k].clavis);
            CREDO_AEQUALIS_I64(v->friatio,
                ((i64)AUREA[k].altum << XXXII) | (i64)AUREA[k].imum);
            a->inventa++;
        }
    }
}

interior vacuum
_sectio_aurea (
    CredoContextus* c)
{
    MundiVestigiorumAuditor auditor;
                     Audita audita;

    (vacuum)c;
    audita.inventa     = ZEPHYRUM;
    audita.omnia       = ZEPHYRUM;
    auditor.vestigium  = _audire;
    auditor.valor      = NIHIL;
    auditor.datum      = &audita;
    CREDO_VERUM(mundi_vestigia_computare("terra", &auditor));
    CREDO_VERUM(mundi_vestigia_computare("situs", &auditor));
    CREDO_GRADUS("omnis clavis aurea visa");
    CREDO_AEQUALIS_I32(audita.inventa, AUREORUM);
}

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
    MundiVestigiorumAuditor auditor;
                     Audita audita;
                        i32 k;

    (vacuum)c;
    audita.inventa     = ZEPHYRUM;
    audita.omnia       = ZEPHYRUM;
    auditor.vestigium  = NIHIL;
    auditor.valor      = NIHIL;
    auditor.datum      = &audita;
    CREDO_FALSUM(mundi_vestigia_computare("terra", NIHIL));
    CREDO_FALSUM(mundi_vestigia_computare("terra", &auditor));
    auditor.vestigium = _audire;
    CREDO_FALSUM(mundi_vestigia_computare("ignota", &auditor));
    CREDO_AEQUALIS_I32(audita.omnia, ZEPHYRUM);
    per (k = ZEPHYRUM; mundi_vestigiorum_sectio(k); k++)
    {
    }
    CREDO_AEQUALIS_I32(k, VII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "aurea", _sectio_aurea, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("mundi_vestigia", SECTIONES);
}
