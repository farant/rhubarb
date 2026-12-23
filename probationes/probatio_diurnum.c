/* probatio_diurnum.c - Dies et nox: ex hora lux scaenae.
 *
 * PROPRIETATES probat (colores ipsi cum imaginibus mutantur): meridies
 * est lux ordinaria; via solis; nihil subito mutatur; limites; hora
 * reducta. */

#include "latina.h"
#include "credo.h"
#include "diurnum.h"
#include <math.h>
#include <stdio.h>

interior b32
_prope (
    f32 a,
    f32 b,
    f32 tolerantia)
{
    redde fabs((f64)(a - b)) <= (f64)tolerantia;
}

interior b32
_tria_prope (
    constans f32* a,
    constans f32* b,
             f32  tolerantia)
{
    redde _prope(a[0], b[0], tolerantia)
        && _prope(a[I], b[I], tolerantia)
        && _prope(a[II], b[II], tolerantia);
}

interior f32
_longitudo (
    StereometriaVector v)
{
    redde (f32)sqrt((f64)(v.x * v.x + v.y * v.y + v.z * v.z));
}

interior f32
_summa (
    constans f32* a)
{
    redde a[0] + a[I] + a[II];
}

interior vacuum
_sectio_meridies (
    CredoContextus* c)
{
    StatuaPictrixLux o = statua_pictrix_lux_ordinaria();
       DiurnumStatus d = diurnum_status(12.0f);

    (vacuum)c;
    CREDO_GRADUS ("meridie lux ordinaria est");
    CREDO_VERUM (_tria_prope(d.lux.sol, o.sol, 0.0001f));
    CREDO_VERUM (_tria_prope(d.lux.caelum, o.caelum, 0.0001f));
    CREDO_VERUM (_tria_prope(d.lux.humus, o.humus, 0.0001f));
    CREDO_VERUM (_tria_prope(d.lux.zenith, o.zenith, 0.0001f));
    CREDO_VERUM (_tria_prope(d.lux.horizon, o.horizon, 0.0001f));
    CREDO_VERUM (_tria_prope(d.lux.nebula, o.nebula, 0.0001f));
    CREDO_VERUM (_prope(d.lux.expositio, o.expositio, 0.0001f));
    CREDO_VERUM (d.lux.emissio == o.emissio);
    CREDO_VERUM (d.lux.umbrarum_distantia == o.umbrarum_distantia);
    CREDO_VERUM (d.lux.nebulae_densitas == o.nebulae_densitas);
    CREDO_VERUM (d.lux.nebulae_casus == o.nebulae_casus);
    CREDO_VERUM (d.lux.stellae == 0.0f);
    CREDO_FALSUM (d.nox);

    CREDO_GRADUS ("sol meridie altus ad meridiem, non supra caput");
    CREDO_VERUM (_prope(d.elevatio, 0.819f, 0.002f));
    CREDO_VERUM (_prope(d.ad_solem.x, 0.0f, 0.001f));
    CREDO_VERUM (d.ad_solem.z > 0.5f);
    CREDO_VERUM (_prope(d.ad_lucem.x, d.ad_solem.x, 0.0001f)
        && _prope(d.ad_lucem.y, d.ad_solem.y, 0.0001f)
        && _prope(d.ad_lucem.z, d.ad_solem.z, 0.0001f));
    /* discus ubi sol, colore solis */
    CREDO_VERUM (_prope(d.lux.astrum[I], d.ad_solem.y, 0.0001f));
    CREDO_VERUM (_tria_prope(d.lux.discus, o.sol, 0.0001f));
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
    DiurnumStatus mane     = diurnum_status(6.0f);
    DiurnumStatus vesper   = diurnum_status(18.0f);
    DiurnumStatus nox      = diurnum_status(0.0f);
    DiurnumStatus dies     = diurnum_status(12.0f);
    DiurnumStatus humilis  = diurnum_status(6.4f);

    (vacuum)c;
    CREDO_GRADUS ("sol ad orientem oritur, ad occidentem occidit");
    CREDO_VERUM (_prope(mane.ad_solem.x, 1.0f, 0.001f));
    CREDO_VERUM (_prope(mane.elevatio, 0.0f, 0.001f));
    CREDO_VERUM (_prope(vesper.ad_solem.x, -1.0f, 0.001f));
    CREDO_VERUM (_prope(vesper.elevatio, 0.0f, 0.001f));
    CREDO_VERUM (diurnum_status(9.0f).ad_solem.x > 0.5f);
    CREDO_VERUM (diurnum_status(15.0f).ad_solem.x < -0.5f);
    CREDO_VERUM (diurnum_status(9.0f).elevatio > 0.5f);

    CREDO_GRADUS ("media nocte luna lucet, soli opposita");
    CREDO_VERUM (nox.nox);
    CREDO_VERUM (_prope(nox.elevatio, -0.819f, 0.002f));
    CREDO_VERUM (_prope(nox.ad_lucem.y, -nox.ad_solem.y, 0.0001f));
    CREDO_VERUM (_prope(nox.ad_lucem.z, -nox.ad_solem.z, 0.0001f));
    CREDO_VERUM (nox.lux.stellae == 1.0f);
    /* stellae cum sole gyrant: axis longitudinis I soli semper
     * perpendicularis; sol = oriens (+x) circa axem angulo gyri
     * versus (regula manus dextrae: k x oriens * sin + oriens * cos) */
    {
        f32 h;

        per (h = 0.0f; h < 24.0f; h += 1.5f)
        {
            DiurnumStatus d = diurnum_status(h);
                      f32 axis_y = d.lux.stellarum_axis[I];
                      f32 axis_z = d.lux.stellarum_axis[II];
                      f32 c = (f32)cos((f64)d.lux.stellarum_gyrus);
                      f32 s = (f32)sin((f64)d.lux.stellarum_gyrus);

            CREDO_VERUM (d.lux.stellarum_axis[0] == 0.0f);
            CREDO_VERUM (_prope(axis_y * axis_y + axis_z * axis_z, 1.0f,
                0.001f));
            CREDO_VERUM (_prope(axis_y * d.ad_solem.y
                + axis_z * d.ad_solem.z, 0.0f, 0.001f));
            CREDO_VERUM (_prope(d.ad_solem.x, c, 0.001f));
            CREDO_VERUM (_prope(d.ad_solem.y, s * axis_z, 0.001f));
            CREDO_VERUM (_prope(d.ad_solem.z, -s * axis_y, 0.001f));
        }
        /* axis idem per diem; angulus crescit */
        {
            DiurnumStatus mane    = diurnum_status(3.0f);
            DiurnumStatus vesper  = diurnum_status(20.0f);

            CREDO_VERUM (mane.lux.stellarum_axis[II]
                == vesper.lux.stellarum_axis[II]);
        }
        CREDO_VERUM (diurnum_status(10.0f).lux.stellarum_gyrus
            > diurnum_status(9.0f).lux.stellarum_gyrus + 0.2f);
    }
    /* lux lunae caerulea et multo debilior; expositio maior */
    CREDO_VERUM (nox.lux.sol[II] > nox.lux.sol[0]);
    CREDO_VERUM (_summa(nox.lux.sol) > 0.2f);
    CREDO_VERUM (_summa(nox.lux.sol) < _summa(dies.lux.sol) * 0.25f);
    CREDO_VERUM (_summa(nox.lux.zenith)
        < _summa(dies.lux.zenith) * 0.1f);
    CREDO_VERUM (nox.lux.expositio > dies.lux.expositio);
    CREDO_VERUM (nox.lux.discus[II] > 0.3f);

    CREDO_GRADUS ("sol humilis: lux calida et debilior, umbrae non"
        " sine fine");
    CREDO_FALSUM (humilis.nox);
    CREDO_VERUM (humilis.elevatio > 0.0f
        && humilis.elevatio < DIURNUM_LUCIS_INFIMA);
    CREDO_VERUM (humilis.lux.sol[0] > humilis.lux.sol[II] * 2.0f);
    CREDO_VERUM (_summa(humilis.lux.sol) > 0.5f);
    CREDO_VERUM (_summa(humilis.lux.sol) < _summa(dies.lux.sol));
    CREDO_VERUM (_prope(humilis.ad_lucem.y, DIURNUM_LUCIS_INFIMA,
        0.0001f));
    /* pars horizontalis servatur; discus locum verum tenet */
    CREDO_VERUM (humilis.ad_lucem.x > 0.9f);
    CREDO_VERUM (_prope(humilis.lux.astrum[I], humilis.elevatio,
        0.0001f));
    CREDO_VERUM (humilis.lux.discus[0] > humilis.lux.discus[II]
        * 2.0f);
    /* sol in horizonte adhuc terram tingit */
    CREDO_VERUM (_summa(mane.lux.sol) > 0.2f);
    CREDO_FALSUM (mane.nox);
}

/* differentia maxima inter duo status: colores et expositio */
interior f32
_differentia (
    constans DiurnumStatus* a,
    constans DiurnumStatus* b)
{
    constans f32* p       = (constans f32*)&a->lux;
    constans f32* q       = (constans f32*)&b->lux;
             f32  maxima  = 0.0f;
             i32  k;
             i32  n = (i32)(magnitudo(StatuaPictrixLux)
                 / magnitudo(f32));

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 d = (f32)fabs((f64)(p[k] - q[k]));

        /* astrum (directio disci) separatim iudicatur */
        si (   p + k >= a->lux.astrum
            && p + k < a->lux.astrum + III)
        {
            perge;
        }
        /* gyrus stellarum angulus est: per circulum plenum iudicatur
         * (hora VI angulus a fine circuli ad initium redit, pictura
         * eadem) */
        si (p + k == &a->lux.stellarum_gyrus)
        {
            d = (f32)fabs(sin((f64)(p[k] - q[k]) * 0.5)) * 2.0f;
        }
        si (d > maxima)
        {
            maxima = d;
        }
    }
    redde maxima;
}

interior vacuum
_sectio_continuitas (
    CredoContextus* c)
{
    DiurnumStatus prior = diurnum_status(0.0f);
              i32 k;
              i32 saltus         = ZEPHYRUM;
              i32 saltus_lucidi  = ZEPHYRUM;
              i32 mutationes     = ZEPHYRUM;
              f32 maxima         = 0.0f;

    (vacuum)c;
    /* passus 0.01 horae per diem totum et trans mediam noctem */
    per (k = I; k <= MMCD; k++)
    {
        DiurnumStatus d     = diurnum_status((f32)k * 0.01f);
                  f32 diff  = _differentia(&prior, &d);
                  f32 concordia = prior.ad_lucem.x * d.ad_lucem.x
                      + prior.ad_lucem.y * d.ad_lucem.y
                      + prior.ad_lucem.z * d.ad_lucem.z;

        si (diff > maxima)
        {
            maxima = diff;
        }
        /* discus solis sub horizonte celerrime mutatur (0.2 per
         * passum); saltus verus (discus subito lunae) III esset */
        si (diff > 0.25f)
        {
            saltus++;
        }
        /* directio lucis subito mutatur solum cum sol lunae cedit,
         * et tum lux directa nulla est */
        si (concordia < 0.99f)
        {
            mutationes++;
            si (   _summa(prior.lux.sol) > 0.01f
                || _summa(d.lux.sol) > 0.01f)
            {
                saltus_lucidi++;
            }
        }
        prior = d;
    }
    imprimere("    mutatio maxima per passum %.4f\n", (f64)maxima);
    CREDO_GRADUS ("nullus color subito mutatur");
    CREDO_AEQUALIS_I32 (saltus, ZEPHYRUM);
    CREDO_GRADUS ("directio lucis bis mutatur, in tenebris");
    CREDO_AEQUALIS_I32 (mutationes, II);
    CREDO_AEQUALIS_I32 (saltus_lucidi, ZEPHYRUM);
}

interior vacuum
_sectio_limites (
    CredoContextus* c)
{
    i32 k;
    i32 mala             = ZEPHYRUM;
    i32 stellae_diurnae  = ZEPHYRUM;
    i32 humiles          = ZEPHYRUM;

    (vacuum)c;
    per (k = ZEPHYRUM; k < CCXL; k++)
    {
        DiurnumStatus d = diurnum_status((f32)k * 0.1f);
                  i32 j;

        per (j = ZEPHYRUM; j < III; j++)
        {
            si (   d.lux.sol[j] < 0.0f || d.lux.caelum[j] <= 0.0f
                || d.lux.humus[j] <= 0.0f || d.lux.zenith[j] < 0.0f
                || d.lux.horizon[j] < 0.0f || d.lux.nebula[j] < 0.0f
                || d.lux.discus[j] < 0.0f)
            {
                mala++;
            }
        }
        si (   d.lux.expositio <= 0.0f || d.lux.stellae < 0.0f
            || d.lux.stellae > 1.0f
            || !_prope(_longitudo(d.ad_lucem), 1.0f, 0.001f)
            || !_prope(_longitudo(d.ad_solem), 1.0f, 0.001f)
            /* numquam nigrum: lux caeli semper aliquid dat */
            || d.lux.caelum[II] < 0.05f)
        {
            mala++;
        }
        si (d.ad_lucem.y < DIURNUM_LUCIS_INFIMA - 0.0001f)
        {
            humiles++;
        }
        si (d.elevatio > 0.0f && d.lux.stellae > 0.0f)
        {
            stellae_diurnae++;
        }
    }
    CREDO_GRADUS ("valores intra limites per diem totum");
    CREDO_AEQUALIS_I32 (mala, ZEPHYRUM);
    CREDO_GRADUS ("lux numquam humilior quam limes");
    CREDO_AEQUALIS_I32 (humiles, ZEPHYRUM);
    CREDO_GRADUS ("stellae sole supra horizontem nullae");
    CREDO_AEQUALIS_I32 (stellae_diurnae, ZEPHYRUM);
}

interior vacuum
_sectio_hora (
    CredoContextus* c)
{
    DiurnumStatus a = diurnum_status(-6.0f);
    DiurnumStatus b = diurnum_status(18.0f);
    DiurnumStatus d = diurnum_status(36.0f);
    DiurnumStatus e = diurnum_status(12.0f);

    (vacuum)c;
    CREDO_GRADUS ("hora extra diem reducitur");
    CREDO_VERUM (_prope(a.ad_solem.x, b.ad_solem.x, 0.0001f)
        && _prope(a.elevatio, b.elevatio, 0.0001f));
    CREDO_VERUM (_prope(d.elevatio, e.elevatio, 0.0001f));
    CREDO_VERUM (_prope(diurnum_status(24.0f).elevatio,
        diurnum_status(0.0f).elevatio, 0.0001f));

    CREDO_GRADUS ("horologium promovetur et circumit");
    /* dies MCDXL secundarum: LX secundae hora una */
    CREDO_VERUM (_prope(diurnum_promovere(10.0f, 60.0f, 1440.0f),
        11.0f, 0.0001f));
    CREDO_VERUM (_prope(diurnum_promovere(23.5f, 60.0f, 1440.0f),
        0.5f, 0.0001f));
    CREDO_VERUM (_prope(diurnum_promovere(10.0f, 30.0f, 720.0f),
        11.0f, 0.0001f));
    /* dies sine duratione: horologium stat, hora reducitur */
    CREDO_VERUM (_prope(diurnum_promovere(5.0f, 100.0f, 0.0f), 5.0f,
        0.0001f));
    CREDO_VERUM (_prope(diurnum_promovere(-1.0f, 0.0f, 0.0f), 23.0f,
        0.0001f));
    CREDO_VERUM (_prope(diurnum_promovere(25.0f, 0.0f, -4.0f), 1.0f,
        0.0001f));
    CREDO_VERUM (diurnum_promovere(24.0f, 0.0f, 0.0f) == 0.0f);
    CREDO_VERUM (diurnum_promovere(23.99999f, 0.001f, 1.0f) < 24.0f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "meridies", _sectio_meridies, NIHIL, NIHIL, NIHIL, NIHIL },
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { "continuitas", _sectio_continuitas, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "limites", _sectio_limites, NIHIL, NIHIL, NIHIL, NIHIL },
    { "hora", _sectio_hora, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("diurnum", SECTIONES);
}
