/* probatio_focus_electio.c - qui foci luceant et quomodo micent */
#include "latina.h"
#include "focus_electio.h"
#include "credo.h"
#include <math.h>
#include <stdio.h>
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
         StatuaPictrixFocus electi[STATUA_PICTRIX_FOCI_MAXIMI];
                        i32 indices[STATUA_PICTRIX_FOCI_MAXIMI];
                        i32 n;
                        i32 k;

    (vacuum)c;
    CREDO_GRADUS("pauci: omnes, fortissimus primus, lux integra");
    omnes[ZEPHYRUM] = _focus(5.0f, 1.0f);
    omnes[I] = _focus(1.0f, 1.0f);
    omnes[II] = _focus(1.0f, 0.0f);     /* exstinctus */
    omnes[III] = _focus(500.0f, 1.0f);   /* longinquus */
    n = focus_eligere(omnes, IV, ORIGO, VIII, electi, indices);
    CREDO_AEQUALIS_I32(n, II);
    CREDO_AEQUALIS_I32(indices[ZEPHYRUM], I);
    CREDO_AEQUALIS_I32(indices[I], ZEPHYRUM);
    CREDO_VERUM(memcmp(&electi[ZEPHYRUM], &omnes[I],
        magnitudo(omnes[I])) == ZEPHYRUM);

    CREDO_GRADUS("multi: proximi ordine");
    per (k = ZEPHYRUM; k < MULTI; k++)
    {
        omnes[k] = _focus((f32)(MULTI - k) * 0.3f, 1.0f);
    }
    n = focus_eligere(omnes, MULTI, ORIGO, 100u, electi, indices);
    CREDO_AEQUALIS_I32(n, STATUA_PICTRIX_FOCI_MAXIMI);
    per (k = ZEPHYRUM; k < n; k++)
    {
        CREDO_AEQUALIS_I32(indices[k], MULTI - I - k);
    }
    CREDO_VERUM(electi[ZEPHYRUM].lux[I] == 1.0f);

    CREDO_GRADUS("ultimus evanescit cum proximus eum assequitur");
    omnes[ZEPHYRUM] = _focus(1.0f, 1.0f);
    omnes[I] = _focus(-1.001f, 1.0f);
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
            summa += v;
            prior = v;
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

/* lucernae verae antri (hypogeum, semen VII, solum VI): xyz, radius */
hic_manens constans f32 ANTRUM[][IV] = {
        { -5.99f, 1.43f, -12.12f, 6.51f },
        { -10.92f, 0.32f, 3.34f, 9.10f },
        { -6.00f, 1.07f, 0.02f, 9.10f },
        { -1.07f, 0.35f, 8.67f, 9.10f },
        { 1.06f, 0.35f, 15.28f, 9.10f },
        { -0.62f, 1.06f, -14.90f, 6.34f },
        { -0.62f, 1.05f, -9.10f, 6.38f },
        { -0.62f, 1.06f, -2.90f, 6.34f },
        { -0.62f, 1.05f, 2.90f, 6.38f },
        { -12.62f, 1.06f, 8.60f, 6.34f },
        { -12.62f, 1.05f, 15.40f, 6.38f },
        { -0.62f, 1.06f, 8.60f, 6.34f },
        { -0.62f, 1.05f, 15.40f, 6.38f },
        { 11.38f, 1.06f, 8.60f, 6.34f },
        { 11.38f, 1.05f, 15.40f, 6.38f },
        { -14.60f, 1.05f, -5.38f, 6.38f },
        { -9.40f, 1.06f, -5.38f, 6.34f },
        { -2.60f, 1.05f, -5.38f, 6.38f },
        { -21.40f, 1.06f, 6.62f, 6.34f },
        { -14.60f, 1.05f, 6.62f, 6.38f },
        { 3.10f, 1.06f, 6.62f, 6.34f },
        { 8.90f, 1.05f, 6.62f, 6.38f },
        { -8.00f, 1.30f, -15.00f, 8.09f },
        { -4.00f, 1.30f, -9.00f, 8.09f },
        { -8.00f, 1.30f, 3.00f, 8.09f },
        { -4.00f, 1.30f, -3.00f, 8.09f },
        { -3.98f, 0.41f, -2.22f, 9.10f },
};

#define ANTRI_FOCI    (i32)(magnitudo(ANTRUM) / magnitudo(ANTRUM[0]))
#define PASSUS        2400u
#define CONSPECTUS    13.0f     /* quod oculus hypogei a persona videt */

/* persona per antrum ambulat. Redde: quotiens lucerna in conspectu
 * accensa exstincta sit aut contra; @obscuratae: quotiens non integra
 * luxerit */
interior i32
_ambulare (
     i32  maximum,
    i32* obscuratae)
{
    StatuaPictrixFocus omnes[MULTI];
    StatuaPictrixFocus electi[STATUA_PICTRIX_FOCI_MAXIMI];
                   i32 indices[STATUA_PICTRIX_FOCI_MAXIMI];
                   b32 prior[MULTI];
                   i32 mutationes = ZEPHYRUM;
                   i32 passus;
                   i32 k;

    per (k = ZEPHYRUM; k < ANTRI_FOCI; k++)
    {
        omnes[k] = _focus(ANTRUM[k][ZEPHYRUM], 3.0f);
        memcpy(omnes[k].locus, ANTRUM[k], III * magnitudo(f32));
        omnes[k].radius  = ANTRUM[k][III];
        prior[k]         = FALSUM;
    }
    *obscuratae = ZEPHYRUM;
    per (passus = ZEPHYRUM; passus < PASSUS; passus++)
    {
        f64 t = (f64)passus * 0.01;
        f32 locus[III];
        b32 nunc[MULTI];
        i32 n;

        locus[ZEPHYRUM]  = -4.0f + 7.0f * (f32)sin(t);
        locus[I]         = 1.0f;
        locus[II]        = 2.0f + 9.0f * (f32)sin(t * 0.7 + 1.0);
        n = focus_eligere(omnes, ANTRI_FOCI, locus, maximum, electi,
            indices);
        memset(nunc, ZEPHYRUM, magnitudo(nunc));
        per (k = ZEPHYRUM; k < n; k++)
        {
            nunc[indices[k]] = electi[k].lux[I]
                >= omnes[indices[k]].lux[I];
        }
        per (k = ZEPHYRUM; k < ANTRI_FOCI; k++)
        {
            f32 x = omnes[k].locus[ZEPHYRUM] - locus[ZEPHYRUM];
            f32 z = omnes[k].locus[II] - locus[II];

            si (x * x + z * z < CONSPECTUS * CONSPECTUS)
            {
                mutationes   += passus > ZEPHYRUM && nunc[k] != prior[k]
                    ? I : ZEPHYRUM;
                *obscuratae  += nunc[k] ? ZEPHYRUM : I;
            }
            prior[k] = nunc[k];
        }
    }
    redde mutationes;
}

/* CUSTOS: olim VIII lucebant et IV umbram iaciebant; qui ambulabat
 * umbras salire videbat */
interior vacuum
_sectio_ambulatio (
    CredoContextus* c)
{
    i32 obscuratae;
    i32 mutationes;

    (vacuum)c;
    CREDO_GRADUS("pauci: umbrae saliunt (vitium antiquum)");
    mutationes = _ambulare(IV, &obscuratae);
    imprimere("    IV: mutationes %u\n", mutationes);
    CREDO_MAIOR_I32(mutationes, XX);

    CREDO_GRADUS("omnes in conspectu lucent, nullus mutatur");
    mutationes = _ambulare(STATUA_PICTRIX_FOCI_MAXIMI, &obscuratae);
    CREDO_AEQUALIS_I32(mutationes, ZEPHYRUM);
    CREDO_AEQUALIS_I32(obscuratae, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ambulatio", _sectio_ambulatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "electio", _sectio_electio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "flamma", _sectio_flamma, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("focus_electio", SECTIONES);
}
