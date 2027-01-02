/* terrenum_petra.c - vide terrenum_petra.h */
#include "terrenum_petra.h"
#include "fixus.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define GRADUS_IN_RADIANTES  0.01745329252

#define RIVUS_AREAE    601u
#define RIVUS_FLEXUS   607u
#define RIVUS_VENAE    613u
#define RIVUS_SITUS    617u

/* spatia iuncturarum schisti in unitatibus: per directionem, secundum
 * lapsum, crassitudo fasciculi (iunctura fasciculo longe latior sit,
 * aliter petra granitum videtur, 3.4.2) */
#define SPATIUM_DIRECTIONIS  4.6f
#define SPATIUM_LAPSUS       3.2f
#define SPATIUM_FASCICULI    1.1f
#define SPATIUM_VENARUM      7.0f
#define VENA_NULLA           1000.0f
#define VENA_MINIMA          0.06f
/* ubi petra aliena propior fit, venae intra hoc spatium tenuantur */
#define SPATIUM_ALIENAE      4.0f

interior f32
_fortuna (
    s32 a,
    s32 b,
    i32 rivus,
    i32 semen)
{
    redde (f32)fixus_fortuitum(fixus_dispersio((i32)a, (i32)b, 0u),
        rivus, semen) / (f32)FIXUS_UNUM;
}

/* strepitus valoris lenis, 0 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 ix   = (s32)floor((f64)x);
    s32 i_z  = (s32)floor((f64)z);
    f32 u    = x - (f32)ix;
    f32 v    = z - (f32)i_z;
    f32 a    = _fortuna(ix, i_z, rivus, semen);
    f32 b    = _fortuna(ix + I, i_z, rivus, semen);
    f32 d    = _fortuna(ix, i_z + I, rivus, semen);
    f32 e    = _fortuna(ix + I, i_z + I, rivus, semen);

    u = u * u * (3.0f - 2.0f * u);
    v = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde a + (d - a) * v;
}

/* axes schisti: n normalis laminarum, a ascensus, d directio */
interior vacuum
_axes (
    constans TerrenumPetrae* p,
         StereometriaVector* n,
         StereometriaVector* a,
         StereometriaVector* d)
{
    f64 si_i;
    f64 co_i;
    f64 si_d;
    f64 co_d;

    mathematica_sinus_cosinus((f64)p->inclinatio * GRADUS_IN_RADIANTES,
        &si_i, &co_i);
    mathematica_sinus_cosinus((f64)p->directio * GRADUS_IN_RADIANTES,
        &si_d, &co_d);
    *n = stereometria_vector((f32)(co_d * si_i), (f32)co_i,
        (f32)(si_d * si_i));
    *a = stereometria_vector((f32)(-co_d * co_i), (f32)si_i,
        (f32)(-si_d * co_i));
    *d = stereometria_vector((f32)-si_d, 0.0f, (f32)co_d);
}

TerrenumPetrae
terrenum_petrae_ordinariae (
    i32 semen)
{
    TerrenumPetrae p;

    p.semen       = semen;
    p.inclinatio  = 35.0f + 20.0f * _fortuna(I, ZEPHYRUM, RIVUS_SITUS,
        semen);
    p.directio = 360.0f * _fortuna(II, ZEPHYRUM, RIVUS_SITUS, semen);
    p.schistus = 0.5f;
    p.unda = 160.0f;
    p.venae = 0.6f;
    p.zona = 22.0f;
    p.tabula = NIHIL;
    p.tabulae_datum = NIHIL;
    p.aliena = NIHIL;
    p.alienae_datum = NIHIL;
    p.fontes_obscuri = FALSUM;
    p.rupes_lenes = FALSUM;
    redde p;
}

f32
terrenum_petrae_confinium (
    constans TerrenumPetrae* petrae,
         StereometriaVector  punctum)
{
    f32 unda = petrae->unda > 1.0f ? petrae->unda : 1.0f;
    f32 v;

    si (petrae->tabula)
    {
        redde petrae->tabula(petrae->tabulae_datum, punctum.x,
            punctum.z);
    }
    si (!(petrae->schistus > 0.0f))
    {
        redde -unda;
    }
    si (petrae->schistus >= 1.0f)
    {
        redde unda;
    }
    v = _strepitus(punctum.x / unda, punctum.z / unda, RIVUS_AREAE,
        petrae->semen);
    /* strepitus mediam 0.5 habet et raro extrema attingit; clivus
     * eius unus per undam fere est. Confinium non erectum: paulum
     * inclinatur et flectitur */
    redde (v - 0.5f + (petrae->schistus - 0.5f) * 0.8f) * unda * 0.8f
        + 2.4f * (_strepitus(punctum.x / 9.0f, punctum.z / 9.0f
            + punctum.y / 7.0f, RIVUS_FLEXUS, petrae->semen) - 0.5f)
        + 0.25f * punctum.y;
}

f32
terrenum_petrae_venae (
    constans TerrenumPetrae* petrae,
         StereometriaVector  punctum)
{
                   f32 s = terrenum_petrae_confinium(petrae, punctum);
    StereometriaVector n;
    StereometriaVector a;
    StereometriaVector d;
                   f32 pars;
                   f32 locus;
                   s32 k;
                   s32 i;

    si (!(s < petrae->zona) || !(petrae->venae > 0.0f))
    {
        redde VENA_NULLA;
    }
    pars  = s > 0.0f ? 1.0f - s / petrae->zona : 1.0f;
    si (petrae->aliena)
    {
        /* tabula min(granitum, aliena) est: ubi eadem distantia est,
         * confinium proximum alienae est */
        f32 t = (-petrae->aliena(petrae->alienae_datum, punctum.x,
            punctum.z) - s) / SPATIUM_ALIENAE;

        si (!(t > 0.0f))
        {
            redde VENA_NULLA;
        }
        pars *= t < 1.0f ? t : 1.0f;
    }
    s     = VENA_NULLA;
    _axes(petrae, &n, &a, &d);
    /* venae laminas TRANSEUNT, directione earum fere recta sed paulum
     * undante */
    locus = stereometria_productum(punctum, a) * 0.86f
        + stereometria_productum(punctum, d) * 0.51f
        + 1.6f * (_strepitus(punctum.x / 6.0f + punctum.y / 5.0f,
            punctum.z / 6.0f, RIVUS_FLEXUS + I, petrae->semen) - 0.5f);
    i = (s32)floor((f64)(locus / SPATIUM_VENARUM));
    per (k = i - I; k <= i + I; k++)
    {
        f32 medium;
        f32 dimidia;
        f32 distantia;

        si (_fortuna(k, ZEPHYRUM, RIVUS_VENAE, petrae->semen)
            >= petrae->venae)
        {
            perge;
        }
        medium = ((f32)k + 0.2f + 0.6f * _fortuna(k, I, RIVUS_VENAE,
            petrae->semen)) * SPATIUM_VENARUM;
        dimidia = (0.12f + 0.24f * _fortuna(k, II, RIVUS_VENAE,
            petrae->semen)) * pars;
        /* vena desinit, non in punctum infinitum tenuatur */
        si (dimidia < VENA_MINIMA)
        {
            perge;
        }
        distantia  = locus > medium ? locus - medium : medium - locus;
        distantia  -= dimidia;
        s          = distantia < s ? distantia : s;
    }
    redde s;
}

vacuum
terrenum_petrae_iuncturae (
    constans TerrenumPetrae* petrae,
          GranitumIuncturae* exitus)
{
    _axes(petrae, &exitus->normales[II], &exitus->normales[I],
        &exitus->normales[ZEPHYRUM]);
    exitus->spatia[ZEPHYRUM]  = SPATIUM_DIRECTIONIS;
    exitus->spatia[I]         = SPATIUM_LAPSUS;
    exitus->spatia[II]        = SPATIUM_FASCICULI;
    exitus->variatio          = 0.7f;
    exitus->semen             = petrae->semen + 7151u;
}

vacuum
terrenum_petrae_coordinatas (
        constans TerrenumPetrae* petrae,
                             i8  facies,
    constans StereometriaVector* anguli,
                            f32  coordinatae[VI])
{
    StereometriaVector n;
    StereometriaVector a;
    StereometriaVector d;
    StereometriaVector s;
    StereometriaVector t;
                   i32 k;

    _axes(petrae, &n, &a, &d);
    s = d;
    t = a;
    si (facies != TERRENUM_PETRAE_LAMINA)
    {
        StereometriaVector normalis = stereometria_crux(
            stereometria_subtrahere(anguli[I], anguli[ZEPHYRUM]),
            stereometria_subtrahere(anguli[II], anguli[ZEPHYRUM]));
        f32 fd = stereometria_productum(normalis, d);
        f32 fa = stereometria_productum(normalis, a);

        /* axis petrae in facie iacens: ille cui facies minus
         * adversa est (tabulae duos margines habent) */
        s  = fd * fd > fa * fa ? a : d;
        t  = facies == TERRENUM_PETRAE_DELAPSA
            ? stereometria_vector(0.0f, 1.0f, 0.0f) : n;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        coordinatae[k * II]      = stereometria_productum(anguli[k], s);
        coordinatae[k * II + I]  = stereometria_productum(anguli[k], t);
    }
}

f32
terrenum_petrae_quota (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z)
{
    f32 s = terrenum_petrae_confinium((constans TerrenumPetrae*)datum,
        stereometria_vector(x, y, z));
    f32 t = 0.5f + 0.5f * s / TERRENUM_PETRAE_SOLUM;

    t = t < 0.0f ? 0.0f : (t > 1.0f ? 1.0f : t);
    redde t * t * (3.0f - 2.0f * t);
}

/* silva in schisto: solum pingue arbores MAIORES alit, ergo paulo
 * pauciores (truncis laxatis filices locum habent) */
#define SILVA_COPIA  -0.25f
#define SILVA_AETAS   0.15f

vacuum
terrenum_petrae_regioni_dare (
    constans TerrenumPetrae* petrae,
              TerrenumRegio* regio)
{
    memset(&regio->petra, ZEPHYRUM, magnitudo(regio->petra));
    si (petrae)
    {
        regio->petra.quota = terrenum_petrae_quota;
        regio->petra.datum = petrae;
        regio->petra.copia = SILVA_COPIA;
        regio->petra.aetas = SILVA_AETAS;
    }
}
