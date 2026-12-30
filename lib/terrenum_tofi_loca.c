/* terrenum_tofi_loca.c - vide terrenum_tofi_loca.h */
#include "terrenum_tofi_loca.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define RIVUS_CURSUS    811u
#define RIVUS_LATI      821u
#define RIVUS_PLANITIEI 823u
#define RIVUS_GRADUS    827u
#define RIVUS_IMI       829u

#define PLANITIES       31.0f    /* supra aquam */
#define IMUM            1.3f
#define SEMILATA        11.0f    /* vallis dimidia in imo */
#define PARIES          1.4f     /* latitudo parietis in solo */
/* lingua: cacumen ad z = 0, ad septentrionem -z */
#define LINGUA_VENTER   46.0f    /* semidistantia vallium ad ventrem */
#define LINGUA_CERVIX   19.0f

interior f32
_minor (
    f32 a,
    f32 b)
{
    redde a < b ? a : b;
}

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

interior f32
_gradatio (
    f32 a,
    f32 b,
    f32 v)
{
    f32 t = _maior(0.0f, _minor(1.0f, (v - a) / (b - a)));

    redde t * t * (3.0f - 2.0f * t);
}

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

/* strepitus valoris lenis, -1 .. 1 */
interior f32
_strepitus (
    f32 x,
    f32 z,
    i32 rivus,
    i32 semen)
{
    s32 i  = (s32)floor((f64)x);
    s32 k  = (s32)floor((f64)z);
    f32 u  = x - (f32)i;
    f32 v  = z - (f32)k;
    f32 a  = _fortuna(i, k, rivus, semen);
    f32 b  = _fortuna(i + I, k, rivus, semen);
    f32 d  = _fortuna(i, k + I, rivus, semen);
    f32 e  = _fortuna(i + I, k + I, rivus, semen);

    u  = u * u * (3.0f - 2.0f * u);
    v  = v * v * (3.0f - 2.0f * v);
    a += (b - a) * u;
    d += (e - d) * u;
    redde 2.0f * (a + (d - a) * v) - 1.0f;
}

/* linea media vallis: x ad z datum. @latus: -1 occidens, 1 oriens */
interior f32
_cursus (
    constans TerrenumTofiLocus* l,
                           f32  z,
                           f32  latus)
{
    f32 x = 24.0f * _strepitus(z / 95.0f, 0.5f, RIVUS_CURSUS, l->semen)
        + 7.0f * _strepitus(z / 33.0f, 7.5f, RIVUS_CURSUS, l->semen);
    f32 t = -z;

    si (l->genus == TERRENUM_TOFI_LINGUA && t > 0.0f)
    {
        /* divergunt, ad cervicem redeunt, iterum recedunt */
        f32 semi = LINGUA_VENTER * _gradatio(0.0f, 90.0f, t)
            - (LINGUA_VENTER - LINGUA_CERVIX)
                * _gradatio(110.0f, 185.0f, t)
            + 50.0f * _gradatio(200.0f, 300.0f, t);

        /* vallis utraque suum flexum habet, extra cervicem */
        x  = x * (1.0f - _gradatio(0.0f, 90.0f, t)) + latus * (semi
            + 5.0f * _gradatio(20.0f, 60.0f, t)
                * (1.0f - _gradatio(120.0f, 170.0f, t)
                    + _gradatio(210.0f, 250.0f, t))
                * _strepitus(z / 30.0f, latus * 3.0f + 20.5f,
                    RIVUS_CURSUS, l->semen));
    }
    redde x;
}

/* distantia fere a linea media vallis; signum: ad orientem supra 0 */
interior f32
_a_cursu (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z,
                           f32  latus)
{
    f32 medium  = _cursus(l, z, latus);
    f32 clivus  = 0.5f * (_cursus(l, z + 1.0f, latus)
        - _cursus(l, z - 1.0f, latus));

    redde (x - medium) / (f32)sqrt((f64)(1.0f + clivus * clivus));
}

/* vallis proxima: distantia signata */
interior f32
_proxima (
    constans TerrenumTofiLocus* l,
                           f32  x,
                           f32  z)
{
    f32 a = _a_cursu(l, x, z, -1.0f);
    f32 b;

    si (l->genus != TERRENUM_TOFI_LINGUA || z >= 0.0f)
    {
        redde a;
    }
    b = _a_cursu(l, x, z, 1.0f);
    redde (a < 0.0f ? -a : a) < (b < 0.0f ? -b : b) ? a : b;
}

f32
terrenum_tofi_loci_ripa (
    constans TerrenumTofiLocus* locus,
                           f32  x,
                           f32  z)
{
    f32 d = _proxima(locus, x, z);

    redde (d < 0.0f ? -d : d) - SEMILATA - 2.5f * _strepitus(x / 23.0f,
        z / 23.0f, RIVUS_LATI, locus->semen);
}

f32
terrenum_tofi_loci_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans TerrenumTofiLocus* l = (constans TerrenumTofiLocus*)datum;
                           f32  ripa = terrenum_tofi_loci_ripa(l, x, z);
                           f32  d    = _proxima(l, x, z);
                           f32  planities;
                           f32  imum;
                           f32  rivus;
                           f32  scamnum;
                           f32  pars;

    planities = PLANITIES + 2.5f * _strepitus(x / 80.0f, z / 80.0f,
        RIVUS_PLANITIEI, l->semen) + 0.5f * _strepitus(x / 19.0f,
            z / 19.0f, RIVUS_PLANITIEI + I, l->semen);
    si (ripa > 12.0f)
    {
        redde l->aqua + planities;
    }
    /* imum: ad parietes ascendit; rivus in eo errat */
    pars   = _gradatio(-6.0f, 0.0f, ripa);
    rivus  = d - 3.0f * _strepitus(z / 14.0f, 3.5f, RIVUS_IMI,
        l->semen);
    rivus  = rivus < 0.0f ? -rivus : rivus;
    imum   = IMUM + 2.4f * pars + 0.5f * _strepitus(x / 7.0f, z / 7.0f,
        RIVUS_IMI + I, l->semen);
    imum   = imum * _gradatio(1.0f, 6.8f, rivus) - 0.8f * (1.0f
        - _gradatio(0.6f, 5.2f, rivus));
    /* scamnum medio pariete, alibi latum, alibi nullum */
    scamnum = 9.0f * _maior(0.0f, _strepitus(x / 37.0f, z / 37.0f,
        RIVUS_GRADUS, l->semen) - 0.15f);
    pars = 0.52f * _gradatio(0.0f, PARIES, ripa)
        + 0.48f * _gradatio(scamnum, scamnum + PARIES, ripa);
    redde l->aqua + imum + (planities - imum) * pars;
}

/* libra lenis altissima: formulae altitudinem fundamenti non mutant
 * (terrenum_altitudo_nuda), ergo terra propinqua et longinqua eadem
 * est et locus sine fine patet */
interior f32
_libra_altissima (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 1.0e6f;
}

/* pratum in planitie; silva (formula principalis) in imo et ad oram */
interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    pondera[ZEPHYRUM] = _gradatio(3.0f, 8.0f, terrenum_tofi_loci_ripa(
        (constans TerrenumTofiLocus*)datum, x, z));
}

i32
terrenum_tofi_locus_ex_titulo (
    constans character* titulus)
{
    hic_manens constans character* constans
        TITULI[TERRENUM_TOFI_LOCORUM] = { "vallis", "lingua" };
    i32 k;

    per (k = ZEPHYRUM; titulus && k < TERRENUM_TOFI_LOCORUM; k++)
    {
        si (strcmp(titulus, TITULI[k]) == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde TERRENUM_TOFI_LOCORUM;
}

b32
terrenum_tofi_locum_ponere (
                      i32  genus,
            TerrenumRegio* regio,
        TerrenumTofiLocus* exitus)
{
    si (!regio || !exitus || genus >= TERRENUM_TOFI_LOCORUM)
    {
        redde FALSUM;
    }
    exitus->genus           = genus;
    exitus->semen           = regio->semen;
    exitus->aqua            = regio->aqua;
    regio->minorum_numerus  = ZEPHYRUM;
    /* leges formularum (color, arbores) terram ad libram humilem
     * legunt: aliter planities ut iugum nudum pingitur */
    regio->fundamentum.altitudo  = terrenum_tofi_loci_altitudo;
    regio->fundamentum.datum     = exitus;
    regio->fundamentum.libra     = regio->aqua;
    regio->fundamentum.libra_lenis = _libra_altissima;
    regio->loca.pondera     = _loca;
    regio->loca.datum       = exitus;
    regio->loca.flexus      = 1.5f;
    redde terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PRATUM,
        ZEPHYRUM);
}
