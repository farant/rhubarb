/* diurnum.c - Dies et nox: ex hora diei lux scaenae.
 * Vide include/diurnum.h. */

#include "diurnum.h"
#include <math.h>

/* inclinatio viae solis a vertice, gradus: meridie sol non supra
 * caput sed ad meridiem stat */
#define INCLINATIO_VIAE 35.0

/* claves colorum secundum sinum altitudinis solis */
#define CLAVES V

nomen structura {
    f32 elevatio;
    f32 caelum[III];
    f32 humus[III];
    f32 zenith[III];
    f32 horizon[III];
    f32 nebula[III];
    f32 expositio;
    f32 stellae;
} Clavis;

/* clavis ultima (dies) ex luce ordinaria impletur */
hic_manens constans Clavis TABULA[CLAVES] = {
    /* nox alta */
    { -0.30f,
      { 0.030f, 0.045f, 0.090f }, { 0.012f, 0.014f, 0.020f },
      { 0.004f, 0.008f, 0.024f }, { 0.012f, 0.020f, 0.045f },
      { 0.012f, 0.020f, 0.045f }, 0.95f, 1.0f },
    /* crepusculum */
    { -0.10f,
      { 0.070f, 0.090f, 0.170f }, { 0.030f, 0.030f, 0.040f },
      { 0.020f, 0.040f, 0.140f }, { 0.200f, 0.160f, 0.220f },
      { 0.090f, 0.090f, 0.150f }, 0.80f, 0.5f },
    /* sol in horizonte */
    { 0.0f,
      { 0.160f, 0.180f, 0.300f }, { 0.080f, 0.060f, 0.050f },
      { 0.060f, 0.120f, 0.360f }, { 0.850f, 0.450f, 0.250f },
      { 0.340f, 0.280f, 0.300f }, 0.60f, 0.0f },
    /* hora aurea */
    { 0.15f,
      { 0.260f, 0.320f, 0.500f }, { 0.150f, 0.120f, 0.080f },
      { 0.100f, 0.220f, 0.600f }, { 0.800f, 0.620f, 0.550f },
      { 0.600f, 0.580f, 0.620f }, 0.47f, 0.0f },
    /* dies: valores ex luce ordinaria */
    { 0.45f,
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, { 0.0f, 0.0f, 0.0f },
      { 0.0f, 0.0f, 0.0f }, 0.0f, 0.0f }
};

/* sinus altitudinis solis sub quo luna lucem suscipit: sol paulo
 * sub horizonte adhuc terram tingit */
#define MUTATIO_LUCIS (-0.06f)

/* lux solis humilis, lux lunae et disci eorum */
hic_manens constans f32 SOL_HUMILIS[III]   = { 2.60f, 1.30f, 0.50f };
hic_manens constans f32 DISCUS_HUMILIS[III] = { 3.00f, 1.40f, 0.50f };
hic_manens constans f32 LUNA[III]          = { 0.16f, 0.22f, 0.40f };
hic_manens constans f32 DISCUS_LUNAE[III]  = { 0.50f, 0.55f, 0.65f };

interior f32
_horam_reducere (
    f32 hora)
{
    f64 h = fmod((f64)hora, 24.0);

    si (h < 0.0)
    {
        h += 24.0;
    }
    /* rotundatio: 24 - minimum in f32 fit 24 */
    si (h >= 24.0 || (f32)h >= 24.0f)
    {
        h = 0.0;
    }
    redde (f32)h;
}

/* 0 infra a, I supra b, lenis inter */
interior f32
_gradus_lenis (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = (v - a) / (b - a);

    si (t <= 0.0f)
    {
        redde 0.0f;
    }
    si (t >= 1.0f)
    {
        redde 1.0f;
    }
    redde t * t * (3.0f - 2.0f * t);
}

interior vacuum
_tria_miscere (
             f32* scopus,
    constans f32* a,
    constans f32* b,
             f32  t)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        scopus[k] = a[k] + (b[k] - a[k]) * t;
    }
}

interior vacuum
_tria_scalare (
             f32* scopus,
    constans f32* a,
             f32  s)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        scopus[k] = a[k] * s;
    }
}

/* clavis diei: tabula cum valoribus lucis ordinariae */
interior Clavis
_clavis (
                          i32  index,
    constans StatuaPictrixLux* ordinaria)
{
    Clavis c = TABULA[index];

    si (index == CLAVES - I)
    {
        _tria_scalare(c.caelum, ordinaria->caelum, 1.0f);
        _tria_scalare(c.humus, ordinaria->humus, 1.0f);
        _tria_scalare(c.zenith, ordinaria->zenith, 1.0f);
        _tria_scalare(c.horizon, ordinaria->horizon, 1.0f);
        _tria_scalare(c.nebula, ordinaria->nebula, 1.0f);
        c.expositio  = ordinaria->expositio;
        c.stellae    = 0.0f;
    }
    redde c;
}

DiurnumStatus
diurnum_status (
    f32 hora)
{
       DiurnumStatus d;
    StatuaPictrixLux ordinaria = statua_pictrix_lux_ordinaria();
              Clavis infra;
              Clavis supra;
                 f64 angulus;
                 f64 via = INCLINATIO_VIAE * STEREOMETRIA_PI / 180.0;
                 f32 e;
                 f32 t;
                 f32 altum;
                 f32 vis;
                 f32 y;
                 f32 planum;
                 i32 k;

    hora     = _horam_reducere(hora);
    angulus  = ((f64)hora - 6.0) / 24.0 * 2.0 * STEREOMETRIA_PI;
    d.ad_solem = stereometria_vector((f32)cos(angulus),
        (f32)(sin(angulus) * cos(via)),
        (f32)(sin(angulus) * sin(via)));
    e           = d.ad_solem.y;
    d.elevatio  = e;
    d.nox       = e < MUTATIO_LUCIS;
    d.lux       = ordinaria;

    /* caelum, lux ambiens, expositio, stellae: inter claves */
    k = ZEPHYRUM;
    dum (k < CLAVES - II && e > TABULA[k + I].elevatio)
    {
        k++;
    }
    infra  = _clavis(k, &ordinaria);
    supra  = _clavis(k + I, &ordinaria);
    t      = _gradus_lenis(infra.elevatio, supra.elevatio, e);
    _tria_miscere(d.lux.caelum, infra.caelum, supra.caelum, t);
    _tria_miscere(d.lux.humus, infra.humus, supra.humus, t);
    _tria_miscere(d.lux.zenith, infra.zenith, supra.zenith, t);
    _tria_miscere(d.lux.horizon, infra.horizon, supra.horizon, t);
    _tria_miscere(d.lux.nebula, infra.nebula, supra.nebula, t);
    d.lux.expositio = infra.expositio
        + (supra.expositio - infra.expositio) * t;
    d.lux.stellae   = infra.stellae
        + (supra.stellae - infra.stellae) * t;
    /* via lactea semper adest; vis stellarum eam die exstinguit */
    d.lux.via_lactea = 1.0f;
    /* stellae cum sole gyrant: axis viae solis (oriens x viam), et
     * angulus idem */
    d.lux.stellarum_axis[0]   = 0.0f;
    d.lux.stellarum_axis[I]   = -(f32)sin(via);
    d.lux.stellarum_axis[II]  = (f32)cos(via);
    d.lux.stellarum_gyrus     = (f32)angulus;

    /* lux directa et discus: sol usque paulo sub horizontem, deinde
     * luna; in mutatione ipsa neuter lucet, ergo non videtur */
    si (d.nox)
    {
        vis = _gradus_lenis(-MUTATIO_LUCIS, 0.25f, -e);
        _tria_scalare(d.lux.sol, LUNA, vis);
        _tria_scalare(d.lux.discus, DISCUS_LUNAE,
            _gradus_lenis(-MUTATIO_LUCIS, 0.12f, -e));
        d.ad_lucem = stereometria_vector(-d.ad_solem.x,
            -d.ad_solem.y, -d.ad_solem.z);
    }
    alioquin
    {
        altum  = _gradus_lenis(0.0f, TABULA[CLAVES - I].elevatio, e);
        vis    = _gradus_lenis(MUTATIO_LUCIS, 0.10f, e);
        _tria_miscere(d.lux.sol, SOL_HUMILIS, ordinaria.sol, altum);
        _tria_scalare(d.lux.sol, d.lux.sol, vis);
        _tria_miscere(d.lux.discus, DISCUS_HUMILIS, ordinaria.sol,
            altum);
        /* discus sub horizonte exstinguitur ante quam luna venit */
        _tria_scalare(d.lux.discus, d.lux.discus,
            _gradus_lenis(MUTATIO_LUCIS, MUTATIO_LUCIS * 0.2f, e));
        d.ad_lucem = d.ad_solem;
    }
    d.lux.astrum[0]   = d.ad_lucem.x;
    d.lux.astrum[I]   = d.ad_lucem.y;
    d.lux.astrum[II]  = d.ad_lucem.z;

    /* directio lucis numquam humilior quam DIURNUM_LUCIS_INFIMA:
     * pars horizontalis servatur, altitudo tollitur */
    si (d.ad_lucem.y < DIURNUM_LUCIS_INFIMA)
    {
        y       = DIURNUM_LUCIS_INFIMA;
        planum  = (f32)sqrt((f64)(d.ad_lucem.x * d.ad_lucem.x
            + d.ad_lucem.z * d.ad_lucem.z));
        si (planum > 0.0001f)
        {
            f32 s = (f32)sqrt((f64)(1.0f - y * y)) / planum;

            d.ad_lucem = stereometria_vector(d.ad_lucem.x * s, y,
                d.ad_lucem.z * s);
        }
    }
    redde d;
}

f32
diurnum_promovere (
    f32 hora,
    f32 secundae,
    f32 dies_secundae)
{
    si (dies_secundae > 0.0f)
    {
        hora += secundae * 24.0f / dies_secundae;
    }
    redde _horam_reducere(hora);
}
