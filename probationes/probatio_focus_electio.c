/* probatio_focus_electio.c - qui foci luceant et quomodo micent */
#include "latina.h"
#include "focus_electio.h"
#include "credo.h"
#include <string.h>

#define MULTI  LX

interior StatuaPictrixFocus
_focus (
    f32 x,
    f32 claritas)
{
    StatuaPictrixFocus f;

    memset(&f, ZEPHYRUM, magnitudo(f));
    f.locus[ZEPHYRUM]  = x;
    f.radius           = 6.0f;
    f.lux[ZEPHYRUM]    = claritas;
    f.lux[I]           = claritas;
    f.lux[II]          = claritas;
    f.semidiametrum    = 0.05f;
    redde f;
}

interior vacuum
_sectio_electio (
    CredoContextus* c)
{
    hic_manens constans f32 ORIGO[III] = { 0.0f, 0.0f, 0.0f };
    StatuaPictrixFocus omnes[MULTI];
    StatuaPictrixFocus electi[STATUA_PICTRIX_FOCI];
                   i32 indices[STATUA_PICTRIX_FOCI];
                   i32 n;
                   i32 k;

    (vacuum)c;
    CREDO_GRADUS("pauci: omnes, fortissimus primus, lux integra");
    omnes[ZEPHYRUM]  = _focus(5.0f, 1.0f);
    omnes[I]         = _focus(1.0f, 1.0f);
    omnes[II]        = _focus(1.0f, 0.0f);     /* exstinctus */
    omnes[III]       = _focus(500.0f, 1.0f);   /* longinquus */
    n = focus_eligere(omnes, IV, ORIGO, VIII, electi, indices);
    CREDO_AEQUALIS_I32(n, II);
    CREDO_AEQUALIS_I32(indices[ZEPHYRUM], I);
    CREDO_AEQUALIS_I32(indices[I], ZEPHYRUM);
    CREDO_VERUM(memcmp(&electi[ZEPHYRUM], &omnes[I],
        magnitudo(omnes[I])) == ZEPHYRUM);

    CREDO_GRADUS("multi: octo proximi ordine");
    per (k = ZEPHYRUM; k < MULTI; k++)
    {
        omnes[k] = _focus((f32)(MULTI - k) * 0.3f, 1.0f);
    }
    n = focus_eligere(omnes, MULTI, ORIGO, 100u, electi, indices);
    CREDO_AEQUALIS_I32(n, STATUA_PICTRIX_FOCI);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_AEQUALIS_I32(indices[k], MULTI - I - k);
    }
    CREDO_VERUM(electi[ZEPHYRUM].lux[I] == 1.0f);

    CREDO_GRADUS("ultimus evanescit cum proximus eum assequitur");
    omnes[ZEPHYRUM]  = _focus(1.0f, 1.0f);
    omnes[I]         = _focus(-1.001f, 1.0f);
    n = focus_eligere(omnes, II, ORIGO, I, electi, indices);
    CREDO_AEQUALIS_I32(n, I);
    CREDO_AEQUALIS_I32(indices[ZEPHYRUM], ZEPHYRUM);
    CREDO_VERUM(electi[ZEPHYRUM].lux[I] < 0.02f);

    CREDO_GRADUS("prava");
    CREDO_AEQUALIS_I32(focus_eligere(NIHIL, I, ORIGO, I, electi, NIHIL),
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(focus_eligere(omnes, II, ORIGO, ZEPHYRUM, electi,
        NIHIL), ZEPHYRUM);
}

interior vacuum
_sectio_flamma (
    CredoContextus* c)
{
    StatuaPictrixFocus f = _focus(0.0f, 1.0f);
    s32 genus;
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("quietus non mutatur");
    focus_micare(&f, FOCUS_QUIETUS, III, 7.3);
    CREDO_VERUM(f.lux[ZEPHYRUM] == 1.0f && f.locus[ZEPHYRUM] == 0.0f);

    CREDO_GRADUS("flamma intra fines, sine saltu, media fere I");
    per (genus = FOCUS_CANDELA; genus <= FOCUS_IGNIS; genus++)
    {
        f32 prior  = focus_vis(genus, V, 0.0);
        f32 summa  = 0.0f;
        b32 bene   = VERUM;

        per (k = ZEPHYRUM; k < 6000u; k++)
        {
            f32 v = focus_vis(genus, V, (f64)k / 60.0);

            bene   = bene && v > 0.5f && v < 1.3f
                && v - prior < 0.15f && prior - v < 0.15f;
            summa  += v;
            prior  = v;
        }
        CREDO_VERUM(bene);
        summa /= 6000.0f;
        CREDO_VERUM(summa > 0.93f && summa < 1.05f);
    }

    CREDO_GRADUS("idem tempus idem; semina diversa diversa");
    CREDO_VERUM(focus_vis(FOCUS_TAEDA, I, 3.3)
        == focus_vis(FOCUS_TAEDA, I, 3.3));
    CREDO_VERUM(focus_vis(FOCUS_TAEDA, I, 3.3)
        != focus_vis(FOCUS_TAEDA, 77u, 3.3));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "electio", _sectio_electio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "flamma", _sectio_flamma, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("focus_electio", SECTIONES);
}
