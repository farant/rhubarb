/* focus_electio.c - vide focus_electio.h */

#include "focus_electio.h"
#include <math.h>
#include <string.h>

/* evanescit qui vix fortior est quam proximus non electus */
#define ORA            0.25f
#define PROPE_FOCUM    1.0f
#define ULTRA_RADIOS   4.0f

nomen structura {
    f32 vis;       /* vis lucis, tempori proportionalis */
    f32 altitudo;  /* tremor loci, unitates */
    f32 celeritas;
    f32 lapsus;    /* quantum flamma interdum subsidat */
} FlammaMores;

interior FlammaMores
_mores (
    s32 genus)
{
    hic_manens constans FlammaMores MORES[IV] = {
        { 0.0f, 0.0f, 1.0f, 0.0f },
        { 0.05f, 0.012f, 1.0f, 0.22f },
        { 0.13f, 0.03f, 1.9f, 0.18f },
        { 0.10f, 0.035f, 0.8f, 0.10f }
    };

    redde MORES[genus > FOCUS_IGNIS || genus < ZEPHYRUM
        ? FOCUS_QUIETUS : genus];
}

/* numerus fortuitus 0 .. I nodi temporis */
interior f32
_nodus (
    i32 semen,
    i32 n)
{
    i32 a = (semen * 0x9E3779B1u) ^ (n * 0x85EBCA77u);

    a ^= a >> XV;
    a *= 0x2C1B3C6Du;
    a ^= a >> XII;
    a *= 0x297A2D39u;
    a ^= a >> XV;
    redde (f32)(a & 0xFFFFu) / 65535.0f;
}

/* strepitus levis per tempus, -I .. I */
interior f32
_strepitus (
    i32 semen,
    f64 t)
{
    f64 basis  = floor(t);
    f32 f      = (f32)(t - basis);
    i32 n      = (i32)fmod(basis, 1048576.0);
    f32 a      = _nodus(semen, n);
    f32 b      = _nodus(semen, n + I);

    f = f * f * (3.0f - 2.0f * f);
    redde (a + (b - a) * f) * 2.0f - 1.0f;
}

interior f32
_quadratum_viae (
    constans StatuaPictrixFocus* focus,
                   constans f32* locus)
{
    f32 x = focus->locus[ZEPHYRUM] - locus[ZEPHYRUM];
    f32 y = focus->locus[I] - locus[I];
    f32 z = focus->locus[II] - locus[II];

    redde x * x + y * y + z * z;
}

interior f32
_pondus (
    constans StatuaPictrixFocus* focus,
                   constans f32* locus)
{
    f32 claritas = 0.3f * focus->lux[ZEPHYRUM] + 0.6f * focus->lux[I]
        + 0.1f * focus->lux[II];
    f32 d      = _quadratum_viae(focus, locus);
    f32 finis  = focus->radius * ULTRA_RADIOS;
    f32 q;

    si (   !(claritas > 0.0f) || !(focus->radius > 0.0f)
        || d >= finis * finis)
    {
        redde 0.0f;
    }
    /* ad finem leniter nihil fit: nemo subito apparet */
    q = 1.0f - d / (finis * finis);
    redde claritas * q * q / (PROPE_FOCUM + d);
}

i32
focus_eligere (
    constans StatuaPictrixFocus* omnes,
                            i32  numerus,
                   constans f32* locus,
                            i32  maximum,
             StatuaPictrixFocus* electi,
                            i32* indices)
{
    f32 pondera[STATUA_PICTRIX_FOCI_MAXIMI + I];
    i32 loci[STATUA_PICTRIX_FOCI_MAXIMI + I];
    f32 proximum;
    i32 n = ZEPHYRUM;
    i32 k;
    i32 j;
    i32 i;

    si (!omnes || !locus || !electi || maximum == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    maximum = maximum < STATUA_PICTRIX_FOCI_MAXIMI ? maximum
        : STATUA_PICTRIX_FOCI_MAXIMI;
    /* ordinatio per insertionem: unus ultra maximum tenetur */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 pondus = _pondus(&omnes[k], locus);

        si (!(pondus > 0.0f))
        {
            perge;
        }
        per (j = n; j > ZEPHYRUM && pondera[j - I] < pondus; j--)
        {
        }
        si (j > maximum)
        {
            perge;
        }
        n = n <= maximum ? n + I : n;
        per (i = n - I; i > j; i--)
        {
            pondera[i]  = pondera[i - I];
            loci[i]     = loci[i - I];
        }
        pondera[j]  = pondus;
        loci[j]     = k;
    }
    proximum  = n > maximum ? pondera[maximum] : 0.0f;
    n         = n > maximum ? maximum : n;
    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 quota = (pondera[k] - proximum) / (pondera[k] * ORA);

        electi[k]  = omnes[loci[k]];
        quota      = quota < 1.0f ? quota : 1.0f;
        per (j = ZEPHYRUM; j < III; j++)
        {
            electi[k].lux[j] *= quota;
        }
        si (indices)
        {
            indices[k] = loci[k];
        }
    }
    redde n;
}

f32
focus_vis (
    s32 genus,
    i32 semen,
    f64 tempus)
{
    FlammaMores m = _mores(genus);
            f64 t = tempus * (f64)m.celeritas;
            f32 lapsus;

    si (!(m.vis > 0.0f))
    {
        redde 1.0f;
    }
    /* lapsus: rarus et brevis */
    lapsus = _strepitus(semen + III, t * 1.7) - 0.62f;
    lapsus = lapsus > 0.0f ? lapsus * (1.0f / 0.38f) : 0.0f;
    redde 1.0f + m.vis * (0.60f * _strepitus(semen, t * 2.3)
        + 0.40f * _strepitus(semen + I, t * 7.9)
        + 0.25f * _strepitus(semen + II, t * 17.0))
        - m.lapsus * lapsus * lapsus;
}

vacuum
focus_micare (
    StatuaPictrixFocus* focus,
                   s32  genus,
                   i32  semen,
                   f64  tempus)
{
    FlammaMores m = _mores(genus);
            f64 t = tempus * (f64)m.celeritas;
            f32 vis;
            i32 k;

    si (!focus || !(m.vis > 0.0f))
    {
        redde;
    }
    vis = focus_vis(genus, semen, tempus);
    per (k = ZEPHYRUM; k < III; k++)
    {
        focus->lux[k]    *= vis;
        focus->locus[k]  += m.altitudo * (k == I ? 0.5f : 1.0f)
            * _strepitus(semen + XI + k, t * 3.1 + (f64)k * 0.37);
    }
}
